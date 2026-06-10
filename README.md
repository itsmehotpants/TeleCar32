# TeleCar32

> A Wi-Fi controlled robotic vehicle with real-time sensor monitoring, calibrated accident detection, and cloud telemetry — served entirely as a PWA from the ESP32 itself. No app install required.

**ME-315 Mechatronics & IoT — LNMIIT Jaipur, April 2026**  
Naman Agrawal (23UME535) · Mayank Goyal (23UME531)  
Under guidance of Dr. Mohit Makkar & Mr. Udayveer Singh

---
## Demo

[![TeleCar32 Demo](https://img.youtube.com/vi/7c__fGaKLuQ/0.jpg)](https://www.youtube.com/watch?v=7c__fGaKLuQ)

---

## Screenshots

| Login Portal | Sensor Dashboard + Joystick |
|:---:|:---:|
| ![Login](docs/screenshots/login.png) | ![Dashboard](docs/screenshots/dashboard.png) |

| IMU Panel + Gas Graph | Accident Alert Banner |
|:---:|:---:|
| ![IMU](docs/screenshots/imu_gas.png) | ![Accident](docs/screenshots/accident_alert.png) |

---

## Features

**Control**
- Virtual joystick (touch + mouse) with smooth PWM ramping — no speed shock on motor start
- Keyboard arrow-key support for desktop use
- Tilt-to-steer mode via smartphone Device Orientation API
- WebSocket command latency: **12–28 ms average** on LAN (4–8x faster than HTTP polling)

**Safety**
- Front IR obstacle sensor — autonomous emergency stop with buzzer alert
- Calibrated MPU6050 rollover detection: fires on 60° delta from boot baseline, sustained 600 ms — **0 false positives, 0 false negatives** in all tests
- 3-second safety timeout auto-stops motors if connection drops
- LEDC-driven passive buzzer: distinct tones for obstacle (1400 Hz) vs accident (700 Hz)

**Sensors & Telemetry**
- DHT11 temperature + humidity, live display with peak tracking
- MQ5 gas sensor with real-time Bézier-spline trend graph and danger threshold alert
- MPU6050 6-DOF IMU: pitch/roll angles + raw accelerometer/gyroscope display
- Tilt bubble visualiser (aircraft artificial-horizon style)
- ThingSpeak cloud logging every 20 s — 8 fields (temp, humidity, gas, pitch, roll, ax, ay, az)

**Web App (PWA)**
- Entire 35 KB web app served from ESP32 flash — no external server needed
- Installable as home screen app on iOS and Android (fullscreen PWA)
- Screen Wake Lock — prevents phone from dimming during active sessions
- Session statistics: uptime, commands sent, peak gas, peak temp
- CSV export of up to 300 sensor readings
- WebSocket ping/pong RTT badge (green < 50 ms, amber 50–150 ms, red > 150 ms)
- Controller GPS location display + Google Maps link
- Secure login overlay with sessionStorage persistence

---

## Hardware

### Bill of Materials (~₹2000–2500)

| Component | Spec | GPIO |
|---|---|---|
| ESP32 DevKitC | 38-pin, dual-core 240 MHz, 4 MB flash | — |
| L298N dual H-bridge | Motor driver module | — |
| 4x DC gear motors | 3–6V, ~200 RPM no-load | IN1=25, IN2=26, IN3=27, IN4=14 |
| MPU6050 | 6-DOF IMU, I2C | SDA=21, SCL=22 |
| DHT11 | Temperature + humidity | GPIO 4 |
| MQ5 gas sensor | LPG/methane/smoke | GPIO 34 (ADC) |
| IR obstacle sensor | Front only, digital | GPIO 32 |
| Passive buzzer | LEDC-driven | GPIO 13 |
| 4WD acrylic chassis | ~20cm × 15cm, 2-layer | — |
| 7.4V Li-ion pack | Powers motors via L298N | — |

### Wiring Notes
- MPU6050: 4.7kΩ pull-up resistors on SDA/SCL to 3.3V
- Buzzer: 100Ω current-limiting resistor in series
- MQ5: requires ~5 min warm-up after power-on for stable readings
- ESP32 + sensors powered from L298N's 5V reg → ESP32 internal 3.3V LDO

---

## Setup

### 1. Install Arduino Libraries
Open Arduino IDE → Library Manager and install:
- **WebSockets** by Markus Sattler (Links2004)
- **MPU6050** by Electronic Cats (or jrowberg)
- **DHT sensor library** by Adafruit

### 2. Configure Credentials
```bash
cp secrets.h.example SmartTransport/secrets.h
```
Edit `SmartTransport/secrets.h` and fill in your WiFi SSID, password, and ThingSpeak API key.

### 3. Flash
Open `SmartTransport/SmartTransport.ino` in Arduino IDE.  
Select board: **ESP32 Dev Module** — Flash size: 4MB — Upload speed: 921600.  
Upload.

### 4. Connect
- Open Serial Monitor at 115200 baud to see boot log and assigned IP
- On the same WiFi network, open `http://esp32car.local` in any browser
  (or use the IP printed in Serial Monitor)
- Default credentials: `admin` / `esp32car` (change in `secrets.h`)

---

## Architecture

```
ESP32
├── HTTP Server (port 80)
│   ├── /            → serves full PWA from flash (PROGMEM)
│   ├── /move        → REST motor control endpoint
│   ├── /data        → JSON sensor snapshot
│   ├── /manifest.json → PWA manifest
│   └── /accident_ack → reset accident state
└── WebSocket Server (port 81)
    ├── CMD:dir:speed → motor commands
    ├── PING / PONG  → RTT measurement
    └── ACCIDENT_ACK → reset from browser

Main loop (millis-based cooperative scheduling):
  100 ms  — MPU6050 tilt check (accident detection)
   80 ms  — IR watchdog (while moving forward)
    2 s   — DHT11 + MQ5 read + WS broadcast
   20 s   — ThingSpeak upload
    3 s   — Safety timeout watchdog
```

### Accident Detection State Machine
```
NORMAL (Δ < 60°) ──[Δ > 60°]──► TILT_STARTED ──[sustained 600ms]──► ACCIDENT
                                      │                                   │
                                 [Δ drops back]                    [ACK or 30s]
                                      │                                   │
                                   NORMAL ◄──────────────────────── CLEARED
```

---

## Performance

| Metric | Value |
|---|---|
| WebSocket RTT (LAN, 20m range) | 12–28 ms avg |
| HTTP polling equivalent | ~100–200 ms |
| Accident detection latency | 520–680 ms (after sustained tilt) |
| False positives (bump/turn) | 0 |
| False negatives (rollover) | 0 |
| Web app size (served from flash) | 35 KB |
| ThingSpeak update interval | 20 s |
| IMU poll rate | 100 ms |

---

## Security Note

Login credentials are client-side only (stored in sessionStorage). This is intentional for LAN/hobbyist use. For public-facing deployments, use HTTPS and server-side authentication. Do not expose the ESP32's port 80/81 to the internet.

---

## Limitations

- Requires a WiFi access point (ESP32 AP-mode extension possible but not implemented)
- MQ5 readings are not temperature-compensated; drift can occur after prolonged heating
- IMU-only rollover detection cannot distinguish intentional chassis tilting from a real accident when the vehicle is being carried

---

## Report

Full project report: [docs/report.pdf](docs/report.pdf)

---

## License

MIT License — free to use, modify, and build upon with attribution.
