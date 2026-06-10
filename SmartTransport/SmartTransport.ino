// ====================================================================
//  ESP32 SMART CAR  —  WebSocket Edition  (v8 — Calibrated Accident)
//  Features: mDNS · Wake Lock · WS Ping Badge · Gas Trend · Gas Beep
//            Session Stats · CSV Export · Smooth Accel · Crash Detect
//            Tilt-to-Steer · PWA Install · Haptic Feedback · ThingSpeak
//            IR Obstacle Sensor (Front only) · Buzzer · Accident Detect
//
//  PIN MAP:
//    IR_FRONT  → GPIO 32  (Front IR sensor, LOW = obstacle detected)
//    BUZZER    → GPIO 13  (Passive buzzer — driven via LEDC)
//
//  FIX LOG (v8 — this version):
//    • MPU6050 startup calibration: records the car's natural resting
//      pitch/roll as a baseline during boot (calibrateMPU()).
//      Accident fires only when angle CHANGES 60+ degrees from that
//      baseline — immune to how the module is physically mounted.
//    • Threshold = 60 degree DELTA from baseline (was 45 absolute).
//      Only a real physical rollover triggers the alarm.
//    • Live deltaPitch/deltaRoll printed in Serial every 2 s.
//
//  FIX LOG (v6/v7):
//    • Removed IR_BACK, fixed buzzer (LEDC), fast MPU poll (100 ms)
//    • Removed impact spike detection (motor vibration false positives)
//    • 500 ms sustained-tilt debounce
//
//  Dependencies (Arduino Library Manager):
//    • WebSockets by Markus Sattler (Links2004)
//    • MPU6050 by Electronic Cats (or jrowberg)
//    • DHT sensor library by Adafruit
// ====================================================================
#include <HTTPClient.h>
#include "secrets.h"
#include <Wire.h>
#include <MPU6050.h>
#include <WiFi.h>
#include <WebServer.h>
#include "webpage.h"

#include <WebSocketsServer.h>
#include <ESPmDNS.h>
#include <DHT.h>

// -------- WIFI CREDENTIALS --------
const char* ssid     = WIFI_SSID;
const char* password = WIFI_PASS;

// -------- AUTH --------
#define AUTH_USER SECRET_AUTH_USER
#define AUTH_PASS SECRET_AUTH_PASS

// -------- THINGSPEAK --------
#define TS_HOST        "http://api.thingspeak.com/update"
#define TS_WRITE_KEY   SECRET_TS_WRITE_KEY
#define TS_CHANNEL_ID  SECRET_TS_CHANNEL_ID
#define TS_INTERVAL_MS 20000
unsigned long lastThingSpeakSend = 0;

// -------- MOTOR PINS --------
#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

// -------- DHT --------
#define DHTPIN  4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// -------- MQ5 GAS SENSOR --------
#define MQ5PIN 34

// ====================================================================
//  IR OBSTACLE SENSOR — FRONT ONLY
//  IR module: LOW when obstacle detected, HIGH when clear
// ====================================================================
#define IR_FRONT 32
bool irFrontBlocked = false;

// ====================================================================
//  BUZZER — LEDC driven (passive buzzer on GPIO 13)
//  Using LEDC directly instead of tone() to avoid conflicts with
//  motor LEDC channels already set up on IN1-IN4.
// ====================================================================
#define BUZZER 13

// ====================================================================
//  ACCIDENT DETECTION — CALIBRATED TILT DELTA
//
//  WHY CALIBRATION?
//  The MPU6050 sits on a breadboard beside the DHT sensor. Depending
//  on how the module pins seat into the holes and cable tension, the
//  chip can rest at 20-40 degrees off horizontal even when the car is
//  flat on a table. A fixed threshold therefore fires at boot.
//
//  HOW IT WORKS:
//  1. calibrateMPU() runs at startup — reads 30 samples over 3 s and
//     stores the average pitch/roll as basePitch / baseRoll.
//     This is the car's "normal flat" position, whatever angle it is.
//  2. Every 100 ms, readMPU6050() computes:
//       deltaPitch = |pitchAngle - basePitch|
//       deltaRoll  = |rollAngle  - baseRoll|
//  3. If EITHER delta stays above TILT_DELTA_THRESH (60 deg) for
//     TILT_CONFIRM_MS (600 ms) without dropping -> ACCIDENT declared.
//
//  WHAT TRIGGERS vs WHAT DOES NOT:
//    Normal driving    -> deltas stay under ~15 degrees -> no alarm
//    Small bump/turn   -> delta spike, drops back fast  -> no alarm
//    Car on its side   -> delta 70-90 degrees, sustained -> ALARM
//    Car upside-down   -> delta ~150-180 degrees         -> ALARM
// ====================================================================
#define TILT_DELTA_THRESH  60.0f   // degrees CHANGE from baseline
#define TILT_CONFIRM_MS     600    // ms delta must be sustained
#define ACCIDENT_RESET_MS  30000   // auto-clear after 30 s

float basePitch        = 0.0f;    // captured at boot by calibrateMPU()
float baseRoll         = 0.0f;
bool  baselineCaptured = false;

bool  accidentDetected = false;
unsigned long accidentTime  = 0;
unsigned long tiltStartTime = 0;
bool          tiltOngoing   = false;

// ====================================================================
//  FAST MPU POLL TIMER — separate from 2-second sensor cycle
//  Impact spikes last milliseconds; 100 ms poll catches them reliably
// ====================================================================
unsigned long lastMPUCheck = 0;
#define MPU_POLL_INTERVAL_MS 100

// -------- CURRENT DIRECTION (for IR watchdog) --------
enum CarDir { DIR_STOP, DIR_FORWARD, DIR_BACK, DIR_LEFT, DIR_RIGHT };
CarDir currentCarDir = DIR_STOP;

// -------- SAFETY TIMEOUT --------
#define SAFETY_TIMEOUT_MS 3000
unsigned long lastCmdTime  = 0;
bool          motorRunning = false;

// -------- MPU6050 --------
MPU6050 mpu;
bool  mpuOK      = false;
float accelX = 0, accelY = 0, accelZ = 0;
float gyroX  = 0, gyroY  = 0, gyroZ  = 0;
float pitchAngle = 0, rollAngle = 0;

// -------- SERVERS --------
WebServer        server(80);
WebSocketsServer webSocket(81);

// -------- SENSOR VARS --------
float temp = 0, hum = 0;
int   gas  = 0;
unsigned long lastSensorRead  = 0;
unsigned long lastWsBroadcast = 0;
unsigned long lastIRCheck     = 0;

// -------- WIFI RECONNECT --------
unsigned long lastReconnectAttempt = 0;
#define RECONNECT_INTERVAL 10000

// ====================================================================
//  BUZZER HELPERS — LEDC-based, ESP32-safe
//  Uses ledcAttach() to set frequency then drives at 50% duty cycle.
//  This avoids the tone() / motor-LEDC channel conflict on ESP32.
// ====================================================================
void beepBuzzer(int freqHz, int durMs) {
  ledcAttach(BUZZER, freqHz, 8); // configure LEDC at desired freq
  ledcWrite(BUZZER, 128);         // 50% duty cycle → audible tone
  delay(durMs);
  ledcWrite(BUZZER, 0);           // silence
  delay(10);
}

// Two short beeps — front IR obstacle warning
void beepObstacle() {
  beepBuzzer(1400, 100);
  delay(60);
  beepBuzzer(1400, 100);
}

// Rapid pulsing alarm — accident / impact detected
void beepAccident() {
  for (int i = 0; i < 6; i++) {
    beepBuzzer(700, 150);
    delay(80);
  }
}

// ====================================================================
//  SMOOTH ACCELERATION
// ====================================================================
int currentRampSpd = 0;

void stopCar() {
  ledcWrite(IN1, 0); ledcWrite(IN2, 0);
  ledcWrite(IN3, 0); ledcWrite(IN4, 0);
  motorRunning   = false;
  currentRampSpd = 0;
  currentCarDir  = DIR_STOP;
}

void rampMotors(int ch1, int ch2, int ch3, int ch4, int targetSpd) {
  const int step   = 15;
  const int rampMs = 8;
  currentRampSpd = 0;
  ledcWrite(ch3, 0); ledcWrite(ch4, 0);
  while (currentRampSpd < targetSpd) {
    currentRampSpd = min(currentRampSpd + step, targetSpd);
    ledcWrite(ch1, currentRampSpd);
    ledcWrite(ch2, currentRampSpd);
    delay(rampMs);
  }
  motorRunning = true;
  lastCmdTime  = millis();
}

// ====================================================================
//  IR SENSOR READ — front only
// ====================================================================
void readIRSensors() {
  irFrontBlocked = (digitalRead(IR_FRONT) == HIGH);
}

// ====================================================================
//  MOTOR COMMANDS — IR obstacle guard on forward only
// ====================================================================
void forward(int s = 200) {
  readIRSensors();
  if (irFrontBlocked) {
    Serial.println("[IR] Front obstacle — forward blocked!");
    stopCar();
    beepObstacle();
    webSocket.broadcastTXT("{\"alert\":\"IR_FRONT\",\"msg\":\"Front obstacle — stopped!\"}");
    return;
  }
  currentCarDir = DIR_FORWARD;
  rampMotors(IN1, IN3, IN2, IN4, s);
}

void back(int s = 200) {
  // No rear IR — drive backward freely
  currentCarDir = DIR_BACK;
  rampMotors(IN2, IN4, IN1, IN3, s);
}

void left(int s = 180) {
  currentCarDir = DIR_LEFT;
  rampMotors(IN2, IN3, IN1, IN4, s);
}

void right(int s = 180) {
  currentCarDir = DIR_RIGHT;
  rampMotors(IN1, IN4, IN2, IN3, s);
}

// ====================================================================
//  IR WATCHDOG — emergency stop while driving forward
// ====================================================================
void checkIRWatchdog() {
  if (!motorRunning) return;
  if (millis() - lastIRCheck < 80) return;   // check every 80 ms
  lastIRCheck = millis();

  readIRSensors();

  if (currentCarDir == DIR_FORWARD && irFrontBlocked) {
    Serial.println("[IR WATCHDOG] Front obstacle — emergency stop!");
    stopCar();
    beepObstacle();
    webSocket.broadcastTXT("{\"alert\":\"IR_FRONT\",\"msg\":\"Front obstacle — emergency stop!\"}");
  }
}

// ====================================================================
//  MQ5 READ
// ====================================================================
int readMQ5() {
  int sum = 0;
  for (int i = 0; i < 5; i++) sum += analogRead(MQ5PIN);
  return sum / 5;
}

// ====================================================================
//  MPU6050 STARTUP CALIBRATION
//  Call once in setup() after mpu.initialize().
//  Averages 30 readings (3 seconds) with car sitting still and flat.
//  The result becomes the zero-reference for accident detection.
//  Whatever angle the module is physically mounted at is irrelevant.
// ====================================================================
void calibrateMPU() {
  if (!mpuOK) return;
  Serial.println("MPU CAL : Keep car still — calibrating 3 s...");
  float sumP = 0.0f, sumR = 0.0f;
  const int samples = 30;
  for (int i = 0; i < samples; i++) {
    int16_t ax16, ay16, az16, gx16, gy16, gz16;
    mpu.getMotion6(&ax16, &ay16, &az16, &gx16, &gy16, &gz16);
    float ax = ax16 / 8192.0f * 9.81f;
    float ay = ay16 / 8192.0f * 9.81f;
    float az = az16 / 8192.0f * 9.81f;
    sumP += atan2(-ax, sqrt(ay*ay + az*az)) * 180.0f / PI;
    sumR += atan2(ay, az)                   * 180.0f / PI;
    delay(100);
  }
  basePitch        = sumP / samples;
  baseRoll         = sumR / samples;
  baselineCaptured = true;
  Serial.printf("MPU CAL : DONE  basePitch=%.1f deg  baseRoll=%.1f deg\n",
                basePitch, baseRoll);
  Serial.println("MPU CAL : Accident fires only if car rotates 60+ deg from this.");
}

// ====================================================================
//  MPU6050 FAST POLL — called every 100 ms from loop()
//
//  Uses DELTA from calibrated baseline so the alarm threshold is
//  independent of the module's physical mounting angle.
//
//  deltaPitch / deltaRoll are printed in readSensors() (every 2 s)
//  so you can monitor live values in Serial Monitor while driving
//  and confirm they stay low during normal operation.
// ====================================================================
void readMPU6050() {
  if (!mpuOK || !baselineCaptured) return;
  int16_t ax16, ay16, az16, gx16, gy16, gz16;
  mpu.getMotion6(&ax16, &ay16, &az16, &gx16, &gy16, &gz16);

  accelX = ax16 / 8192.0f * 9.81f;
  accelY = ay16 / 8192.0f * 9.81f;
  accelZ = az16 / 8192.0f * 9.81f;
  gyroX  = gx16 / 65.5f;
  gyroY  = gy16 / 65.5f;
  gyroZ  = gz16 / 65.5f;
  pitchAngle = atan2(-accelX, sqrt(accelY*accelY + accelZ*accelZ)) * 180.0f / PI;
  rollAngle  = atan2(accelY, accelZ)                               * 180.0f / PI;

  // Delta from the calibrated baseline (0 = same as power-on position)
  float deltaPitch = abs(pitchAngle - basePitch);
  float deltaRoll  = abs(rollAngle  - baseRoll);

  // Clamp deltas: atan2 wraps at +-180, so a 170 deg flip might show
  // as 350 deg if we subtract naively. Keep delta <= 180.
  if (deltaPitch > 180.0f) deltaPitch = 360.0f - deltaPitch;
  if (deltaRoll  > 180.0f) deltaRoll  = 360.0f - deltaRoll;

  // ── Extreme tilt check (delta from baseline) ──────────────────────
  bool currentlyTilted = (deltaPitch > TILT_DELTA_THRESH ||
                          deltaRoll  > TILT_DELTA_THRESH);

  if (!accidentDetected) {
    if (currentlyTilted) {
      if (!tiltOngoing) {
        tiltOngoing   = true;
        tiltStartTime = millis();
        Serial.printf("[TILT START] dPitch=%.1f dRoll=%.1f — waiting %d ms...\n",
                      deltaPitch, deltaRoll, TILT_CONFIRM_MS);
      } else if (millis() - tiltStartTime >= TILT_CONFIRM_MS) {
        // Sustained extreme tilt confirmed — real accident
        accidentDetected = true;
        accidentTime     = millis();
        tiltOngoing      = false;
        Serial.printf("[ACCIDENT] Confirmed! dPitch=%.1f dRoll=%.1f  "
                      "Pitch=%.1f Roll=%.1f\n",
                      deltaPitch, deltaRoll, pitchAngle, rollAngle);
        stopCar();
        beepAccident();
        String alert = "{\"alert\":\"ACCIDENT\",\"type\":\"ORIENTATION\","
                       "\"pitch\":"  + String(pitchAngle,  1) +
                       ",\"roll\":"  + String(rollAngle,   1) +
                       ",\"dPitch\":" + String(deltaPitch, 1) +
                       ",\"dRoll\":"  + String(deltaRoll,  1) + "}";
        webSocket.broadcastTXT(alert);
      }
    } else {
      // Delta dropped back below threshold — was just a transient
      if (tiltOngoing) {
        Serial.println("[TILT END] Dropped below threshold — not an accident.");
      }
      tiltOngoing = false;
    }
  }

  // Auto-clear after 30 s
  if (accidentDetected && (millis() - accidentTime > ACCIDENT_RESET_MS)) {
    accidentDetected = false;
    tiltOngoing      = false;
    Serial.println("[ACCIDENT] Auto-cleared after 30 s.");
    webSocket.broadcastTXT("{\"alert\":\"ACCIDENT_CLEAR\"}");
  }
}

// ====================================================================
//  ALL SENSORS — DHT + MQ5 + IR (2-second cycle)
//  MPU6050 is excluded here — it runs on its own 100 ms timer
// ====================================================================
void readSensors() {
  if (millis() - lastSensorRead > 2000) {
    lastSensorRead = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) { temp = t; hum = h; }
    gas = readMQ5();
    readIRSensors();  // keep IR in sync with display data too

    Serial.println("================================");
    Serial.printf("  Temp    : %.1f C\n",  temp);
    Serial.printf("  Hum     : %.1f %%\n", hum);
    Serial.printf("  Gas     : %d ADC\n",  gas);
    Serial.printf("  IR Front: %s\n", irFrontBlocked ? "BLOCKED" : "CLEAR");
    if (mpuOK) {
      float dP = abs(pitchAngle - basePitch);
      float dR = abs(rollAngle  - baseRoll);
      if (dP > 180.0f) dP = 360.0f - dP;
      if (dR > 180.0f) dR = 360.0f - dR;
      Serial.printf("  Accel   : X=%.2f Y=%.2f Z=%.2f m/s2\n", accelX, accelY, accelZ);
      Serial.printf("  Pitch   : %.1f deg  Roll : %.1f deg\n", pitchAngle, rollAngle);
      Serial.printf("  dPitch  : %.1f deg  dRoll: %.1f deg  (threshold=%.0f)\n",
                    dP, dR, TILT_DELTA_THRESH);
      Serial.printf("  Accident: %s\n", accidentDetected ? "YES!" : "No");
    } else {
      Serial.println("  MPU6050 : NOT FOUND");
    }
    Serial.println("================================");
  }
}

// ====================================================================
//  BUILD SENSOR JSON
// ====================================================================
String buildSensorJson() {
  bool safetyOk = !motorRunning || (millis() - lastCmdTime < SAFETY_TIMEOUT_MS);
  return
    "{\"temp\":"     + String(temp, 1)              +
    ",\"hum\":"      + String(hum,  1)              +
    ",\"gas\":"      + String(gas)                  +
    ",\"mpu\":"      + (mpuOK ? "true" : "false")   +
    ",\"ax\":"       + String(accelX, 2)            +
    ",\"ay\":"       + String(accelY, 2)            +
    ",\"az\":"       + String(accelZ, 2)            +
    ",\"gx\":"       + String(gyroX,  1)            +
    ",\"gy\":"       + String(gyroY,  1)            +
    ",\"gz\":"       + String(gyroZ,  1)            +
    ",\"pitch\":"    + String(pitchAngle, 1)        +
    ",\"roll\":"     + String(rollAngle,  1)        +
    ",\"safe\":"     + (safetyOk ? "true" : "false") +
    ",\"ir_front\":" + (irFrontBlocked ? "true" : "false") +
    ",\"accident\":" + (accidentDetected ? "true" : "false") +
    "}";
}

// ====================================================================
//  WEBSOCKET EVENT HANDLER
// ====================================================================
void webSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {

    case WStype_DISCONNECTED:
      Serial.printf("[WS] Client #%u disconnected\n", num);
      break;

    case WStype_CONNECTED: {
      IPAddress ip = webSocket.remoteIP(num);
      Serial.printf("[WS] Client #%u connected from %s\n", num, ip.toString().c_str());
      String initJson = buildSensorJson();
      webSocket.sendTXT(num, initJson);
      break;
    }

    case WStype_TEXT: {
      String msg = String((char*)payload);

      if (msg == "PING") {
        webSocket.sendTXT(num, "PONG");
        return;
      }

      // User acknowledged the accident on the web portal
      if (msg == "ACCIDENT_ACK") {
        accidentDetected = false;
        tiltOngoing      = false;
        webSocket.broadcastTXT("{\"alert\":\"ACCIDENT_CLEAR\"}");
        Serial.println("[ACCIDENT] Acknowledged by user via web portal.");
        return;
      }

      if (msg.startsWith("CMD:")) {
        lastCmdTime = millis();
        String rest = msg.substring(4);
        int    sep  = rest.indexOf(':');
        String dir  = (sep >= 0) ? rest.substring(0, sep) : rest;
        int    spd  = (sep >= 0) ? rest.substring(sep + 1).toInt() : 200;
        spd = constrain(spd, 0, 255);

        if      (dir == "forward") forward(spd);
        else if (dir == "back")    back(spd);
        else if (dir == "left")    left(spd);
        else if (dir == "right")   right(spd);
        else                       stopCar();

        webSocket.sendTXT(num, "ACK");
      }
      break;
    }

    default:
      break;
  }
}

// ====================================================================
//  HTTP ROUTES
// ====================================================================
void setupRoutes() {
  server.on("/", []() {
    server.send_P(200, "text/html", webpage);
  });

  server.on("/move", []() {
    String dir = server.arg("dir");
    int spd = server.hasArg("speed") ? server.arg("speed").toInt() : 200;
    spd = constrain(spd, 0, 255);
    if      (dir == "forward") forward(spd);
    else if (dir == "back")    back(spd);
    else if (dir == "left")    left(spd);
    else if (dir == "right")   right(spd);
    else { stopCar(); lastCmdTime = millis(); }
    server.send(200, "text/plain", "OK");
  });

  server.on("/forward", []() { forward();  server.send(200, "text/plain", "OK"); });
  server.on("/back",    []() { back();     server.send(200, "text/plain", "OK"); });
  server.on("/left",    []() { left();     server.send(200, "text/plain", "OK"); });
  server.on("/right",   []() { right();    server.send(200, "text/plain", "OK"); });
  server.on("/stop",    []() { stopCar();  server.send(200, "text/plain", "OK"); });

  server.on("/data", []() {
    server.send(200, "application/json", buildSensorJson());
  });

  // HTTP fallback: acknowledge accident alert
  server.on("/accident_ack", []() {
    accidentDetected = false;
    tiltOngoing      = false;
    webSocket.broadcastTXT("{\"alert\":\"ACCIDENT_CLEAR\"}");
    server.send(200, "text/plain", "OK");
  });

  server.on("/manifest.json", []() {
    server.send(200, "application/json",
      "{\"name\":\"ESP32 Car\","
      "\"short_name\":\"ESP32 CAR\","
      "\"start_url\":\"/\","
      "\"display\":\"fullscreen\","
      "\"background_color\":\"#dde4f0\","
      "\"theme_color\":\"#006eb8\","
      "\"orientation\":\"portrait\","
      "\"icons\":[{\"src\":\"/icon\",\"sizes\":\"192x192\",\"type\":\"image/png\"}]}");
  });
}

// ====================================================================
//  THINGSPEAK
// ====================================================================
void sendToThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) return;
  HTTPClient http;
  String url = String(TS_HOST) +
               "?api_key="  + TS_WRITE_KEY      +
               "&field1="   + String(temp,  1)  +
               "&field2="   + String(hum,   1)  +
               "&field3="   + String(gas)       +
               "&field4="   + String(pitchAngle, 1) +
               "&field5="   + String(rollAngle,  1) +
               "&field6="   + String(accelX, 2) +
               "&field7="   + String(accelY, 2) +
               "&field8="   + String(accelZ, 2);
  http.begin(url);
  int httpCode = http.GET();
  if (httpCode == 200) Serial.println("[TS] Sent OK — ID: " + http.getString());
  else                 Serial.printf("[TS] Failed — HTTP %d\n", httpCode);
  http.end();
}

// ====================================================================
//  SETUP
// ====================================================================
void setup() {
  Serial.begin(115200);
  Serial.println("\n====== ESP32 CAR BOOTING (v8.0 — Calibrated Accident Detection) ======");

  // Motor PWM
  ledcAttach(IN1, 1000, 8);
  ledcAttach(IN2, 1000, 8);
  ledcAttach(IN3, 1000, 8);
  ledcAttach(IN4, 1000, 8);
  stopCar();

  // MQ5
  pinMode(MQ5PIN, INPUT);
  analogSetPinAttenuation(MQ5PIN, ADC_11db);

  // Front IR sensor only (INPUT_PULLUP → floating reads HIGH = clear)
  pinMode(IR_FRONT, INPUT_PULLUP);
  Serial.printf("IR      : FRONT=GPIO%d (back IR removed)\n", IR_FRONT);

  // Buzzer — LEDC init + startup double-beep to confirm it works
  // Note: ledcAttach() is called here first; beepBuzzer() re-configures
  // frequency each call, which is safe with ESP32 Arduino 3.x LEDC API.
  pinMode(BUZZER, OUTPUT);
  beepBuzzer(1000, 120);
  delay(80);
  beepBuzzer(1500, 120);
  Serial.printf("Buzzer  : GPIO%d (LEDC-driven passive)\n", BUZZER);

  // DHT11
  dht.begin();

  // MPU6050
  Wire.begin(21, 22);
  delay(1000);
  Serial.println("MPU6050 : initializing...");
  mpu.initialize();
  mpu.setSleepEnabled(false);
  mpuOK = true;
  mpu.setFullScaleAccelRange(MPU6050_ACCEL_FS_4);   // +-4g, 8192 LSB/g
  mpu.setFullScaleGyroRange(MPU6050_GYRO_FS_500);
  Serial.println("MPU6050 : ready!");

  // Calibrate baseline orientation — car must be still and flat here
  // Records natural resting pitch/roll so accident detection uses DELTA
  calibrateMPU();   // takes ~3 s; buzzer will have already beeped above

  delay(2000);

  // WiFi
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.persistent(true);
  WiFi.begin(ssid, password);
  Serial.print("WiFi    : connecting");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500); Serial.print("."); attempts++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi    : CONNECTED  IP=" + WiFi.localIP().toString());
    if (MDNS.begin("esp32car")) {
      MDNS.addService("http", "tcp", 80);
      Serial.println("mDNS    : http://esp32car.local");
    }
  } else {
    Serial.println("\nWiFi    : FAILED — check credentials");
  }

  setupRoutes();
  server.begin();
  Serial.println("HTTP    : port 80");

  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  Serial.println("WS      : port 81");
  Serial.println("================================================================\n");

  lastCmdTime   = millis();
  lastMPUCheck  = millis();
}

// ====================================================================
//  LOOP
// ====================================================================
void loop() {
  // WiFi watchdog
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastReconnectAttempt > RECONNECT_INTERVAL) {
      lastReconnectAttempt = millis();
      WiFi.reconnect();
    }
  }

  // Safety timeout
  if (motorRunning && (millis() - lastCmdTime > SAFETY_TIMEOUT_MS)) {
    Serial.println("SAFETY TIMEOUT — stopping!");
    stopCar();
  }

  // IR obstacle watchdog (every 80 ms while moving forward)
  checkIRWatchdog();

  // ── FAST MPU POLL — every 100 ms ──────────────────────────────────
  // Runs independently of readSensors() so impact spikes are not missed.
  // (Previously readMPU6050 was inside the 2-second cycle — far too slow)
  if (millis() - lastMPUCheck >= MPU_POLL_INTERVAL_MS) {
    lastMPUCheck = millis();
    readMPU6050();
  }

  server.handleClient();
  webSocket.loop();
  readSensors();   // DHT + MQ5 + IR display sync (every 2 s)

  // ThingSpeak every 20 s
  if (millis() - lastThingSpeakSend >= TS_INTERVAL_MS) {
    lastThingSpeakSend = millis();
    sendToThingSpeak();
  }

  // Broadcast sensor JSON every 2 s
  if (millis() - lastWsBroadcast >= 2000) {
    lastWsBroadcast = millis();
    if (webSocket.connectedClients() > 0) {
      String broadcastJson = buildSensorJson();
      webSocket.broadcastTXT(broadcastJson);
    }
  }
}
