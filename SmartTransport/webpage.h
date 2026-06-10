// webpage.h — auto-split from ESP32_SmartCar_Final.ino
// Kept in a header so the Arduino IDE preprocessor never
// mistakes JavaScript "function" keywords for C++ declarations.
#pragma once
#include <pgmspace.h>

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>ESP-32 CAR</title>

<!-- [12] PWA — installable as home screen app -->
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-title" content="ESP32 CAR">
<meta name="theme-color" content="#dde4f0">
<link rel="manifest" href="/manifest.json">

<style>
@import url('https://fonts.googleapis.com/css2?family=IBM+Plex+Mono:wght@400;500;600;700&display=swap');

:root {
  --bg:       #dde4f0;
  --surface:  #e8eef8;
  --card:     #f2f6fd;
  --border:   #c4d0e8;
  --shadow:   rgba(80,110,180,0.10);
  --cyan:     #006eb8;
  --amber:    #c97a00;
  --blue:     #1565c0;
  --green:    #1b7e45;
  --red:      #c62828;
  --purple:   #6127b5;
  --pink:     #a0186a;
  --muted:    #6b84aa;
  --text:     #1a2640;
  --text2:    #384d6e;
}
*, *::before, *::after { margin:0; padding:0; box-sizing:border-box; -webkit-tap-highlight-color:transparent; }
body {
  background: var(--bg);
  background-image: radial-gradient(circle at 20% 0%, rgba(100,160,255,0.12) 0%, transparent 50%),
                    radial-gradient(circle at 80% 100%, rgba(100,140,240,0.10) 0%, transparent 50%);
  color: var(--text);
  font-family: 'IBM Plex Mono', 'Courier New', monospace;
  min-height: 100vh;
  overflow-x: hidden;
}

/* ───── LOGIN OVERLAY ───── */
#loginOverlay {
  position: fixed; inset: 0; z-index: 9999;
  background: linear-gradient(145deg, #c8d8f0 0%, #d8e6fa 100%);
  display: flex; align-items: center; justify-content: center;
}
#loginOverlay.hidden { display: none; }
.login-box {
  background: var(--card);
  border: 1.5px solid var(--border);
  border-radius: 18px;
  padding: 36px 32px 32px;
  width: 90%; max-width: 360px;
  box-shadow: 0 8px 40px rgba(80,120,200,0.18);
}
.login-logo { text-align: center; margin-bottom: 6px; font-size: 1.25rem; font-weight: 700; color: var(--cyan); letter-spacing: 4px; }
.login-sub  { text-align: center; font-size: 0.6rem; color: var(--muted); letter-spacing: 2px; margin-bottom: 28px; }
.login-field { margin-bottom: 14px; }
.login-field label { display: block; font-size: 0.58rem; color: var(--muted); letter-spacing: 2px; margin-bottom: 5px; }
.login-field input {
  width: 100%; padding: 10px 13px;
  background: var(--surface); border: 1.5px solid var(--border); border-radius: 9px;
  font-family: 'IBM Plex Mono', monospace; font-size: 0.85rem; color: var(--text);
  outline: none; transition: border-color .2s;
}
.login-field input:focus { border-color: var(--cyan); }
.login-btn {
  width: 100%; padding: 12px; background: var(--cyan); color: #fff;
  border: none; border-radius: 9px; font-family: 'IBM Plex Mono', monospace;
  font-size: 0.85rem; font-weight: 700; letter-spacing: 2px; cursor: pointer;
  margin-top: 8px; transition: opacity .15s, transform .1s;
}
.login-btn:active { transform: scale(0.97); }
.login-error { font-size: 0.58rem; color: var(--red); text-align: center; margin-top: 10px; min-height: 16px; letter-spacing: 1px; }
.login-lock  { text-align: center; font-size: 1.6rem; margin-bottom: 12px; }

/* ───── HEADER ───── */
.hdr {
  display: flex; align-items: center; justify-content: space-between;
  padding: 12px 16px; background: var(--card);
  border-bottom: 1.5px solid var(--border);
  box-shadow: 0 2px 12px var(--shadow);
}
.hdr-title { font-size: 1.15rem; color: var(--cyan); letter-spacing: 4px; font-weight: 700; }
.hdr-sub   { font-size: 0.56rem; color: var(--muted); letter-spacing: 2px; margin-top: 1px; }
.hdr-right { display:flex; align-items:center; gap:10px; }
.live-dot  { display: flex; align-items: center; gap: 6px; font-size: 0.6rem; color: var(--muted); letter-spacing: 1px; }
.dot { width: 8px; height: 8px; border-radius: 50%; background: var(--green); box-shadow: 0 0 6px rgba(27,126,69,0.5); animation: pulse 2s infinite; }
@keyframes pulse { 0%,100% { opacity: 1; } 50% { opacity: .3; } }
#wsBadge {
  font-size: 0.48rem; letter-spacing: 1.5px; font-weight: 700;
  padding: 3px 7px; border-radius: 5px; transition: background .3s, color .3s;
}
.ws-on  { color: var(--green); background: rgba(27,126,69,0.12);  border: 1px solid rgba(27,126,69,0.3); }
.ws-off { color: var(--red);   background: rgba(198,40,40,0.10);  border: 1px solid rgba(198,40,40,0.25); }
.ws-con { color: var(--amber); background: rgba(201,122,0,0.10);  border: 1px solid rgba(201,122,0,0.25); }

/* ───── SENSORS ───── */
.sensors { display: grid; grid-template-columns: repeat(3,1fr); gap: 10px; padding: 14px; }
.sc {
  background: var(--card); border: 1.5px solid var(--border);
  border-radius: 12px; padding: 12px 8px; text-align: center;
  position: relative; overflow: hidden; box-shadow: 0 2px 10px var(--shadow);
}
.sc::after { content: ''; position: absolute; bottom: 0; left: 0; right: 0; height: 3px; border-radius: 0 0 12px 12px; }
.sc.t::after { background: var(--amber); }
.sc.h::after { background: var(--blue); }
.sc.g::after { background: var(--green); }
.sc.g.danger::after { background: var(--red); }
.slabel { font-size: 0.55rem; color: var(--muted); letter-spacing: 2px; margin-bottom: 4px; }
.sval   { font-size: 1.6rem; font-weight: 700; line-height: 1; }
.sunit  { font-size: 0.54rem; color: var(--muted); margin-top: 3px; }
.t .sval { color: var(--amber); }
.h .sval { color: var(--blue); }
.g .sval { color: var(--green); }
.g.danger .sval { color: var(--red); animation: blink .6s infinite; }
@keyframes blink { 50% { opacity: .2; } }

/* ───── SECTION WRAP ───── */
.sec { padding: 0 14px 14px; }
.sec-lbl { font-size: 0.56rem; letter-spacing: 3px; color: var(--muted); margin-bottom: 9px; }
.crd {
  background: var(--card); border: 1.5px solid var(--border);
  border-radius: 12px; padding: 16px; box-shadow: 0 2px 12px var(--shadow);
}

/* ───── JOYSTICK ───── */
.ctrl { display: flex; flex-direction: column; align-items: center; gap: 12px; padding: 0 14px 14px; }
.jswrap { position: relative; width: 220px; height: 220px; margin: 8px auto 0; }
.jlabel {
  position: absolute; font-size: 0.58rem; letter-spacing: 1.5px;
  color: var(--muted); transition: color .1s, text-shadow .1s; pointer-events: none; font-weight: 600;
}
.jlabel.active { color: var(--cyan); text-shadow: 0 0 8px rgba(0,110,184,0.4); }
#jl-fwd { top: -22px; left: 50%; transform: translateX(-50%); }
#jl-bck { bottom: -22px; left: 50%; transform: translateX(-50%); }
#jl-lft { left: -30px; top: 50%; transform: translateY(-50%); }
#jl-rgt { right: -30px; top: 50%; transform: translateY(-50%); }
.jsbase {
  width: 220px; height: 220px; border-radius: 50%;
  background: radial-gradient(circle at 50% 40%, #d8e6f8 0%, #c0d4ef 100%);
  border: 2px solid var(--border); position: relative;
  box-shadow: 0 4px 20px var(--shadow), inset 0 2px 8px rgba(255,255,255,0.6);
  touch-action: none; user-select: none; cursor: grab; overflow: hidden;
}
.jsbase::before, .jsbase::after { content: ''; position: absolute; background: var(--border); pointer-events: none; }
.jsbase::before { width: 1px; height: 100%; left: 50%; top: 0; transform: translateX(-50%); }
.jsbase::after  { height: 1px; width: 100%; top: 50%; left: 0; transform: translateY(-50%); }
.ring {
  position: absolute; border-radius: 50%; border: 1px solid var(--border);
  top: 50%; left: 50%; transform: translate(-50%,-50%); pointer-events: none;
}
#stick {
  width: 62px; height: 62px;
  background: radial-gradient(circle at 35% 30%, #5fb8e8, #0063a8);
  border-radius: 50%; position: absolute; left: 110px; top: 110px;
  transform: translate(-50%,-50%);
  box-shadow: 0 4px 18px rgba(0,110,184,0.45), 0 1px 4px rgba(0,0,0,0.1);
  pointer-events: none; transition: left .18s ease, top .18s ease, box-shadow .1s; z-index: 5;
}
#stick.dragging { transition: box-shadow .1s; }
.srow { display: flex; align-items: center; gap: 10px; width: 100%; max-width: 230px; }
.dir-txt { font-size: 0.68rem; color: var(--cyan); letter-spacing: 2px; min-width: 52px; font-weight: 600; }
.spd-wrap { flex: 1; height: 6px; background: var(--border); border-radius: 3px; overflow: hidden; }
.spd-fill { height: 100%; border-radius: 3px; width: 0%; background: linear-gradient(90deg, var(--cyan), var(--purple)); transition: width .1s; }
.spd-pct  { font-size: 0.64rem; color: var(--muted); min-width: 34px; text-align: right; }
.keys-hint { font-size: 0.54rem; color: var(--muted); letter-spacing: 1px; text-align: center; padding: 2px 0 4px; }

/* ───── SPEED CONTROL ───── */
.speed-top { display: flex; justify-content: space-between; align-items: flex-start; margin-bottom: 16px; }
.gauge-box { text-align: center; }
.gauge-pct { font-size: 1.2rem; font-weight: 700; color: var(--cyan); margin-top: -6px; line-height: 1; }
.gauge-pwm { font-size: 0.5rem; color: var(--muted); letter-spacing: 1.5px; margin-top: 2px; }
.preset-row { display: grid; grid-template-columns: repeat(5,1fr); gap: 7px; margin-bottom: 14px; }
.pbtn {
  background: var(--surface); border: 1.5px solid var(--border); border-radius: 9px;
  padding: 8px 3px; text-align: center; font-family: 'IBM Plex Mono', monospace;
  font-size: 0.52rem; letter-spacing: .5px; color: var(--muted); cursor: pointer;
  transition: all .15s; -webkit-user-select: none; user-select: none;
}
.pbtn .pv { display: block; font-size: 0.88rem; font-weight: 700; margin-top: 3px; color: var(--muted); }
.pbtn.active { border-color: var(--cyan); color: var(--cyan); background: rgba(0,110,184,0.08); box-shadow: 0 0 10px rgba(0,110,184,0.15); }
.pbtn.active .pv { color: var(--cyan); }
.pbtn:active { transform: scale(.95); }
.slider-row { display: flex; align-items: center; gap: 9px; }
.sl-edge { font-size: 0.5rem; color: var(--muted); letter-spacing: .5px; white-space: nowrap; }
input[type=range] {
  flex: 1; -webkit-appearance: none; appearance: none; height: 5px;
  border-radius: 3px; background: var(--border); outline: none; cursor: pointer;
}
input[type=range]::-webkit-slider-thumb {
  -webkit-appearance: none; width: 22px; height: 22px; border-radius: 50%;
  background: radial-gradient(circle at 35% 35%, #5fb8e8, #0063a8);
  box-shadow: 0 2px 10px rgba(0,110,184,0.45); cursor: pointer;
}
input[type=range]::-moz-range-thumb {
  width: 22px; height: 22px; border-radius: 50%; border: none;
  background: radial-gradient(circle at 35% 35%, #5fb8e8, #0063a8); cursor: pointer;
}
.sl-val { font-size: 0.76rem; color: var(--cyan); min-width: 36px; text-align: right; font-weight: 600; }

/* ───── GAS GRAPH ───── */
.ghead { display: flex; justify-content: space-between; align-items: center; margin-bottom: 10px; }
.glbl  { font-size: 0.56rem; color: var(--muted); letter-spacing: 2px; }
.gcur  { font-size: 1rem; color: var(--cyan); font-weight: 700; }
canvas { display: block; width: 100%; border-radius: 6px; }
.gbar-row { display: flex; align-items: center; gap: 9px; margin-top: 10px; }
.gbe { font-size: 0.52rem; color: var(--muted); }
.gbar-wrap { flex: 1; height: 6px; background: var(--border); border-radius: 3px; overflow: hidden; }
.gbar-fill { height: 100%; border-radius: 3px; background: linear-gradient(90deg, var(--green), var(--amber), var(--red)); transition: width .5s; }
.gstatus { font-size: 0.6rem; letter-spacing: 1px; min-width: 40px; text-align: right; transition: color .3s; font-weight: 600; }

/* ───── IMU SECTION ───── */
.imu-pr { display: grid; grid-template-columns: 1fr 1fr; gap: 10px; margin-bottom: 14px; }
.imu-sc { background: var(--surface); border: 1.5px solid var(--border); border-radius: 10px; padding: 12px 8px; text-align: center; }
.imu-val  { font-size: 1.35rem; font-weight: 700; line-height: 1.1; }
.imu-lbl  { font-size: 0.52rem; color: var(--muted); letter-spacing: 2px; margin-bottom: 4px; }
.imu-unit { font-size: 0.5rem; color: var(--muted); margin-top: 3px; }
.raw-section-lbl { font-size: 0.5rem; color: var(--muted); letter-spacing: 2px; margin-bottom: 8px; margin-top: 12px; }
.raw-grid { display: grid; grid-template-columns: repeat(3,1fr); gap: 7px; }
.raw-sc { background: var(--surface); border: 1.5px solid var(--border); border-radius: 9px; padding: 9px 4px; text-align: center; }
.raw-val  { font-size: 0.88rem; font-weight: 700; }
.raw-lbl  { font-size: 0.48rem; color: var(--muted); letter-spacing: 1.5px; margin-bottom: 3px; }
.raw-unit { font-size: 0.46rem; color: var(--muted); margin-top: 2px; }
.tilt-wrap { display: flex; justify-content: center; margin: 12px 0 6px; }

/* ───── SAFETY INDICATOR ───── */
.safety-bar {
  background: var(--card); border: 1.5px solid var(--border);
  border-radius: 10px; padding: 10px 14px;
  display: flex; align-items: center; justify-content: space-between;
  margin: 0 14px 14px; box-shadow: 0 2px 10px var(--shadow);
}
.safety-lbl { font-size: 0.56rem; color: var(--muted); letter-spacing: 2px; }
#safetyStatus {
  font-size: 0.64rem; font-weight: 700; letter-spacing: 1.5px;
  padding: 4px 10px; border-radius: 6px;
}
.safety-ok   { color: var(--green); background: rgba(27,126,69,0.1);  border: 1px solid rgba(27,126,69,0.25); }
.safety-warn { color: var(--amber); background: rgba(201,122,0,0.1);  border: 1px solid rgba(201,122,0,0.25); }
.safety-crit { color: var(--red);   background: rgba(198,40,40,0.1);  border: 1px solid rgba(198,40,40,0.25); }

/* ───── IR OBSTACLE SENSORS ───── */
.ir-grid {
  display: grid; grid-template-columns: 1fr; gap: 10px;
  padding: 0 14px 14px;
}
.ir-card {
  background: var(--card); border: 1.5px solid var(--border);
  border-radius: 12px; padding: 12px 10px; text-align: center;
  box-shadow: 0 2px 10px var(--shadow); position: relative; overflow: hidden;
  transition: border-color .3s, background .3s;
}
.ir-card::after {
  content: ''; position: absolute; bottom: 0; left: 0; right: 0;
  height: 3px; border-radius: 0 0 12px 12px;
  background: var(--green); transition: background .3s;
}
.ir-card.blocked::after { background: var(--red); }
.ir-card.blocked { border-color: rgba(198,40,40,0.4); background: rgba(198,40,40,0.04); }
.ir-lbl  { font-size: 0.52rem; color: var(--muted); letter-spacing: 2px; margin-bottom: 6px; }
.ir-icon { font-size: 1.5rem; line-height: 1; margin-bottom: 4px; }
.ir-stat {
  font-size: 0.62rem; font-weight: 700; letter-spacing: 1.5px;
  padding: 3px 8px; border-radius: 5px; display: inline-block;
  color: var(--green); background: rgba(27,126,69,0.1); border: 1px solid rgba(27,126,69,0.25);
  transition: color .3s, background .3s, border-color .3s;
}
.ir-stat.blocked {
  color: var(--red); background: rgba(198,40,40,0.1); border-color: rgba(198,40,40,0.35);
  animation: blink .6s infinite;
}

/* ───── ACCIDENT ALERT BANNER ───── */
#accidentBanner {
  display: none; position: fixed; top: 0; left: 0; right: 0; z-index: 8000;
  background: linear-gradient(135deg, #c62828, #e53935);
  color: #fff; padding: 14px 16px;
  box-shadow: 0 4px 24px rgba(198,40,40,0.5);
  animation: slideDown .35s ease;
}
#accidentBanner.show { display: block; }
@keyframes slideDown { from { transform: translateY(-100%); } to { transform: translateY(0); } }
.acc-row  { display: flex; align-items: center; justify-content: space-between; }
.acc-icon { font-size: 1.8rem; margin-right: 10px; animation: shake .4s infinite; }
@keyframes shake {
  0%,100%{ transform:rotate(0deg); } 25%{ transform:rotate(-8deg); } 75%{ transform:rotate(8deg); }
}
.acc-text h3 { font-size: 0.9rem; font-weight: 700; letter-spacing: 3px; margin-bottom: 2px; }
.acc-text p  { font-size: 0.6rem; letter-spacing: 1px; opacity: .85; }
.acc-ack {
  background: rgba(255,255,255,0.2); border: 1px solid rgba(255,255,255,0.4);
  color: #fff; padding: 7px 14px; border-radius: 8px; font-size: 0.58rem;
  letter-spacing: 1.5px; font-family: 'IBM Plex Mono', monospace;
  cursor: pointer; white-space: nowrap; font-weight: 700;
  transition: background .15s;
}
.acc-ack:active { background: rgba(255,255,255,0.35); }
.acc-sub { font-size: 0.54rem; letter-spacing: 1px; opacity: .8; margin-top: 6px; }

/* ───── FOOTER ───── */
.footer {
  border-top: 1.5px solid var(--border); background: var(--card);
  padding: 16px 18px 24px; margin-top: 8px;
  box-shadow: 0 -2px 12px var(--shadow);
}
.ftitle   { font-size: 0.54rem; color: var(--muted); letter-spacing: 2px; margin-bottom: 10px; }
.fmember  { display: flex; align-items: center; gap: 8px; font-size: 0.75rem; color: var(--text); padding: 4px 0; }
.fmember::before { content: '>'; color: var(--cyan); font-size: .65rem; }
.froll    { font-size: .55rem; color: var(--muted); margin-left: 2px; }
.fdiv     { height: 1px; background: var(--border); margin: 12px 0; }
.sup-title { font-size: .52rem; color: var(--muted); letter-spacing: 2px; margin-bottom: 8px; }
.fsup     { display: flex; align-items: center; gap: 6px; font-size: .7rem; color: var(--amber); padding: 4px 0; font-weight: 600; }
.fsup::before { content: '*'; font-size: .5rem; }
</style>
</head>
<body>

<!-- ════════ LOGIN OVERLAY ════════ -->
<div id="loginOverlay">
  <div class="login-box">
    <div class="login-lock">🔒</div>
    <div class="login-logo">ESP-32 CAR</div>
    <div class="login-sub">SECURE ACCESS PORTAL v4.0</div>
    <div class="login-field">
      <label>USERNAME</label>
      <input type="text" id="loginUser" placeholder="username" autocomplete="username">
    </div>
    <div class="login-field">
      <label>PASSWORD</label>
      <input type="password" id="loginPass" placeholder="••••••••" autocomplete="current-password">
    </div>
    <button class="login-btn" id="loginBtn">ACCESS SYSTEM</button>
    <div class="login-error" id="loginErr"></div>
  </div>
</div>

<!-- ════════ ACCIDENT ALERT BANNER ════════ -->
<div id="accidentBanner">
  <div class="acc-row">
    <div style="display:flex;align-items:center;">
      <div class="acc-icon">🚨</div>
      <div class="acc-text">
        <h3>ACCIDENT DETECTED</h3>
        <p id="accidentDesc">Car orientation exceeded safe limits — motors stopped!</p>
      </div>
    </div>
    <button class="acc-ack" onclick="acknowledgeAccident()">ACKNOWLEDGE</button>
  </div>
  <div class="acc-sub" id="accidentSub">Pitch: --°  |  Roll: --°  |  Type: --</div>
</div>

<!-- ════════ MAIN APP ════════ -->
<div id="mainApp" style="display:none;">

<!-- HEADER -->
<div class="hdr">
  <div>
    <div class="hdr-title">ESP-32 CAR</div>
    <div class="hdr-sub">SMART CONTROL INTERFACE v4.0</div>
  </div>
  <div class="hdr-right">
    <div id="wsBadge" class="ws-off">WS OFF</div>
    <div class="live-dot">LIVE <div class="dot"></div></div>
  </div>
</div>

<!-- SENSORS -->
<div class="sensors">
  <div class="sc t">
    <div class="slabel">TEMP</div>
    <div class="sval" id="temp">--</div>
    <div class="sunit">°C</div>
  </div>
  <div class="sc h">
    <div class="slabel">HUMIDITY</div>
    <div class="sval" id="hum">--</div>
    <div class="sunit">%RH</div>
  </div>
  <div class="sc g" id="gasCard">
    <div class="slabel">GAS</div>
    <div class="sval" id="gas">--</div>
    <div class="sunit">ADC</div>
    <!-- [5] Gas trend arrow -->
    <div id="gasTrend" style="font-size:1rem;margin-top:2px;">—</div>
  </div>
</div>

<!-- SAFETY STATUS -->
<div class="safety-bar">
  <div class="safety-lbl">SAFETY WATCHDOG</div>
  <div id="safetyStatus" class="safety-ok">ACTIVE</div>
</div>

<!-- IR OBSTACLE SENSORS -->
<div class="sec-lbl" style="padding:0 14px 8px;letter-spacing:3px;">IR OBSTACLE SENSORS</div>
<div class="ir-grid">
  <div class="ir-card" id="irFrontCard">
    <div class="ir-lbl">FRONT SENSOR</div>
    <div class="ir-icon">🔭</div>
    <div class="ir-stat" id="irFrontStat">CLEAR</div>
  </div>
</div>

<!-- [3] ThingSpeak Dashboard Button -->
<div style="padding:0 14px 14px;">
  <a href="https://thingspeak.com/channels/3358241" target="_blank"
     style="display:block;text-align:center;padding:10px;background:var(--surface);
            border:1.5px solid var(--border);border-radius:10px;
            font-family:'IBM Plex Mono',monospace;font-size:0.6rem;
            letter-spacing:2px;color:var(--cyan);text-decoration:none;">
    ↗ OPEN THINGSPEAK DASHBOARD
  </a>
</div>

<!-- JOYSTICK -->
<div class="ctrl">
  <div class="sec-lbl" style="align-self:flex-start;">DRIVE CONTROL</div>
  <div class="jswrap">
    <div class="jlabel" id="jl-fwd">FWD</div>
    <div class="jlabel" id="jl-bck">REV</div>
    <div class="jlabel" id="jl-lft">L</div>
    <div class="jlabel" id="jl-rgt">R</div>
    <div class="jsbase" id="jsbase">
      <div class="ring" style="width:148px;height:148px;"></div>
      <div class="ring" style="width:80px;height:80px;"></div>
      <div id="stick"></div>
    </div>
  </div>
  <div class="srow">
    <div class="dir-txt" id="dirTxt">IDLE</div>
    <div class="spd-wrap"><div class="spd-fill" id="spdFill"></div></div>
    <div class="spd-pct" id="spdPct">0%</div>
  </div>
  <div class="keys-hint">Arrow keys also work on desktop</div>
</div>

<!-- [11] Tilt-to-Steer Toggle -->
<div style="padding:0 14px 14px;">
  <button id="tiltBtn" onclick="toggleTilt()"
     style="width:100%;padding:10px;background:var(--surface);
            border:1.5px solid var(--border);border-radius:10px;
            font-family:'IBM Plex Mono',monospace;font-size:0.6rem;
            letter-spacing:2px;color:var(--muted);cursor:pointer;">
    TILT-TO-STEER: OFF
  </button>
</div>

<!-- SPEED CONTROL -->
<div class="sec">
  <div class="crd">
    <div class="speed-top">
      <div>
        <div class="sec-lbl" style="margin-bottom:6px;">SPEED LIMIT</div>
        <div style="font-size:0.52rem;color:var(--muted);letter-spacing:1px;line-height:1.9;">
          SETS JOYSTICK<br>MAX POWER
        </div>
      </div>
      <div class="gauge-box">
        <svg viewBox="0 0 96 54" width="96" height="54" style="display:block;">
          <defs>
            <linearGradient id="sg" x1="12" y1="0" x2="84" y2="0" gradientUnits="userSpaceOnUse">
              <stop offset="0%"   stop-color="#1b7e45"/>
              <stop offset="50%"  stop-color="#c97a00"/>
              <stop offset="100%" stop-color="#c62828"/>
            </linearGradient>
          </defs>
          <line x1="12" y1="48" x2="14" y2="43" stroke="#c4d0e8" stroke-width="1.5" stroke-linecap="round"/>
          <line x1="48" y1="12" x2="48" y2="17" stroke="#c4d0e8" stroke-width="1.5" stroke-linecap="round"/>
          <line x1="84" y1="48" x2="82" y2="43" stroke="#c4d0e8" stroke-width="1.5" stroke-linecap="round"/>
          <path d="M 12 48 A 36 36 0 0 0 84 48" fill="none" stroke="#d5dff0" stroke-width="7" stroke-linecap="round"/>
          <path id="arcFg" d="M 12 48 A 36 36 0 0 0 84 48" fill="none" stroke="url(#sg)" stroke-width="7" stroke-linecap="round" stroke-dasharray="0 114"/>
          <circle cx="48" cy="48" r="4" fill="#f2f6fd" stroke="#c4d0e8" stroke-width="1.5"/>
        </svg>
        <div class="gauge-pct" id="gaugePct">70%</div>
        <div class="gauge-pwm" id="gaugePwm">PWM 179</div>
      </div>
    </div>
    <div class="preset-row">
      <div class="pbtn" data-pct="30">CRAWL<span class="pv">30%</span></div>
      <div class="pbtn" data-pct="50">SLOW<span class="pv">50%</span></div>
      <div class="pbtn active" data-pct="70">MED<span class="pv">70%</span></div>
      <div class="pbtn" data-pct="85">FAST<span class="pv">85%</span></div>
      <div class="pbtn" data-pct="100">MAX<span class="pv">100%</span></div>
    </div>
    <div class="slider-row">
      <div class="sl-edge">1%</div>
      <input type="range" id="speedSlider" min="1" max="100" value="70">
      <div class="sl-edge">100%</div>
      <div class="sl-val" id="slVal">70%</div>
    </div>
  </div>
</div>

<!-- GAS GRAPH -->
<div class="sec">
  <div class="crd">
    <div class="ghead">
      <div class="glbl">GAS LEVEL — MQ5 SENSOR</div>
      <div class="gcur" id="gasNow">-- ADC</div>
    </div>
    <canvas id="graph" height="130"></canvas>
    <div class="gbar-row">
      <div class="gbe">LOW</div>
      <div class="gbar-wrap"><div class="gbar-fill" id="gbarFill"></div></div>
      <div class="gbe">HIGH</div>
      <div class="gstatus" id="gstatus" style="color:var(--green)">SAFE</div>
    </div>
  </div>
</div>

<!-- IMU SECTION -->
<div class="sec">
  <div class="crd">
    <div class="ghead" style="margin-bottom:14px;">
      <div class="glbl">IMU — MPU6050 SENSOR</div>
      <div id="mpuStatus" style="font-size:0.58rem;letter-spacing:1px;color:var(--green);font-weight:700;">ACTIVE</div>
    </div>
    <div class="imu-pr">
      <div class="imu-sc" style="border-color:rgba(97,39,181,0.3);">
        <div class="imu-lbl">PITCH</div>
        <div class="imu-val" style="color:#6127b5;" id="pitchVal">--</div>
        <div class="imu-unit">DEGREES</div>
      </div>
      <div class="imu-sc" style="border-color:rgba(160,24,106,0.3);">
        <div class="imu-lbl">ROLL</div>
        <div class="imu-val" style="color:#a0186a;" id="rollVal">--</div>
        <div class="imu-unit">DEGREES</div>
      </div>
    </div>
    <div class="tilt-wrap">
      <canvas id="tiltCanvas" width="180" height="180" style="max-width:180px;width:180px;height:180px;border-radius:50%;"></canvas>
    </div>
    <div class="raw-section-lbl">ACCELEROMETER (m/s²)</div>
    <div class="raw-grid" style="margin-bottom:0;">
      <div class="raw-sc">
        <div class="raw-lbl">AX</div>
        <div class="raw-val" style="color:#1565c0;" id="axVal">--</div>
        <div class="raw-unit">m/s²</div>
      </div>
      <div class="raw-sc">
        <div class="raw-lbl">AY</div>
        <div class="raw-val" style="color:#1565c0;" id="ayVal">--</div>
        <div class="raw-unit">m/s²</div>
      </div>
      <div class="raw-sc">
        <div class="raw-lbl">AZ</div>
        <div class="raw-val" style="color:#1565c0;" id="azVal">--</div>
        <div class="raw-unit">m/s²</div>
      </div>
    </div>

    <div class="raw-section-lbl">GYROSCOPE (deg/s)</div>
    <div class="raw-grid">
      <div class="raw-sc">
        <div class="raw-lbl">GX</div>
        <div class="raw-val" style="color:#1b7e45;" id="gxVal">--</div>
        <div class="raw-unit">deg/s</div>
      </div>
      <div class="raw-sc">
        <div class="raw-lbl">GY</div>
        <div class="raw-val" style="color:#1b7e45;" id="gyVal">--</div>
        <div class="raw-unit">deg/s</div>
      </div>
      <div class="raw-sc">
        <div class="raw-lbl">GZ</div>
        <div class="raw-val" style="color:#1b7e45;" id="gzVal">--</div>
        <div class="raw-unit">deg/s</div>
      </div>
    </div>
  </div>
</div>

<!-- LOCATION -->
<div class="sec">
  <div class="crd">
    <div class="ghead" style="margin-bottom:14px;">
      <div class="glbl">CONTROLLER LOCATION</div>
      <div id="locStatus" style="font-size:0.58rem;letter-spacing:1px;color:var(--amber);font-weight:700;">FETCHING...</div>
    </div>
    <div style="display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-bottom:12px;">
      <div class="imu-sc">
        <div class="imu-lbl">LATITUDE</div>
        <div class="imu-val" style="color:#1565c0;font-size:1rem;" id="locLat">--</div>
        <div class="imu-unit">DEGREES N/S</div>
      </div>
      <div class="imu-sc">
        <div class="imu-lbl">LONGITUDE</div>
        <div class="imu-val" style="color:#1565c0;font-size:1rem;" id="locLon">--</div>
        <div class="imu-unit">DEGREES E/W</div>
      </div>
    </div>
    <a id="locMapLink" href="#" target="_blank"
       style="display:block;text-align:center;font-size:0.6rem;letter-spacing:2px;
              color:var(--cyan);padding:9px;border:1.5px solid var(--border);
              border-radius:9px;text-decoration:none;background:var(--surface);">
      ⊕ OPEN IN GOOGLE MAPS
    </a>
  </div>
</div>

<!-- [7] Session Stats Bar -->
<div class="safety-bar" style="margin:0 14px 14px;flex-wrap:wrap;gap:8px;">
  <div style="font-size:0.52rem;color:var(--muted);letter-spacing:2px;">SESSION</div>
  <div style="display:flex;gap:14px;flex-wrap:wrap;">
    <span style="font-size:0.6rem;color:var(--cyan);">
      UP <span id="statUptime">0:00</span>
    </span>
    <span style="font-size:0.6rem;color:var(--amber);">
      CMDS <span id="statCmds">0</span>
    </span>
    <span style="font-size:0.6rem;color:var(--red);">
      MAX GAS <span id="statMaxGas">0</span>
    </span>
    <span style="font-size:0.6rem;color:var(--green);">
      PEAK TEMP <span id="statMaxTemp">0</span>°C
    </span>
  </div>
</div>

<!-- [8] CSV Export Button -->
<div style="padding:0 14px 14px;">
  <button onclick="downloadCSV()"
     style="width:100%;padding:10px;background:var(--surface);
            border:1.5px solid var(--border);border-radius:10px;
            font-family:'IBM Plex Mono',monospace;font-size:0.6rem;
            letter-spacing:2px;color:var(--cyan);cursor:pointer;">
    ↓ EXPORT SENSOR LOG (CSV)
  </button>
</div>

<!-- FOOTER -->
<div class="footer">
  <div class="ftitle">PROJECT TEAM</div>
  <div class="fmember">NAMAN AGRAWAL <span class="froll">23UME535</span></div>
  <div class="fmember">MAYANK GOYAL <span class="froll">23UME531</span></div>
  <div class="fdiv"></div>
  <div class="sup-title">DEVELOPED UNDER SUPERVISION OF</div>
  <div class="fsup">Dr. Mohit Makkar</div>
  <div class="fsup">Mr. Udayveer Singh</div>
</div>

</div><!-- end mainApp -->

<script>
// ================================================================
//  LOGIN
// ================================================================
const VALID_USER = 'admin';
const VALID_PASS = 'esp32car';

function tryLogin() {
  const u = document.getElementById('loginUser').value.trim();
  const p = document.getElementById('loginPass').value;
  const err = document.getElementById('loginErr');
  if (u === VALID_USER && p === VALID_PASS) {
    sessionStorage.setItem('esp32auth', '1');
    document.getElementById('loginOverlay').classList.add('hidden');
    document.getElementById('mainApp').style.display = '';
    initApp();
  } else {
    err.textContent = 'INVALID CREDENTIALS — TRY AGAIN';
    document.getElementById('loginPass').value = '';
  }
}
document.getElementById('loginBtn').addEventListener('click', tryLogin);
document.addEventListener('keydown', e => {
  if (e.key === 'Enter' && !document.getElementById('loginOverlay').classList.contains('hidden')) tryLogin();
});
if (sessionStorage.getItem('esp32auth') === '1') {
  document.getElementById('loginOverlay').classList.add('hidden');
  document.getElementById('mainApp').style.display = '';
  window.addEventListener('DOMContentLoaded', initApp);
  if (document.readyState !== 'loading') initApp();
}

// ================================================================
//  [2] SCREEN WAKE LOCK — phone screen stays on while driving
// ================================================================
async function requestWakeLock() {
  try {
    if ('wakeLock' in navigator) {
      await navigator.wakeLock.request('screen');
    }
  } catch(e) {}
}
document.addEventListener('visibilitychange', () => {
  if (document.visibilityState === 'visible') requestWakeLock();
});

// ================================================================
//  IR OBSTACLE ALERT FUNCTIONS
// ================================================================
let irFrontTimer = null, irBackTimer = null;

function showIRAlert(side, msg) {
  const card = document.getElementById(side === 'front' ? 'irFrontCard' : 'irBackCard');
  const stat = document.getElementById(side === 'front' ? 'irFrontStat' : 'irBackStat');
  if (card) { card.classList.add('blocked'); }
  if (stat) { stat.textContent = 'BLOCKED!'; stat.classList.add('blocked'); }

  // Audio + haptic
  beepAlertImmediate(1400, 120);
  setTimeout(() => beepAlertImmediate(1400, 120), 200);
  if (navigator.vibrate) navigator.vibrate([80, 60, 80]);

  // Safety status flash
  const ss = document.getElementById('safetyStatus');
  ss.textContent = side === 'front' ? 'OBSTACLE FWD' : 'OBSTACLE REV';
  ss.className   = 'safety-crit';
  setTimeout(() => { ss.textContent = 'ACTIVE'; ss.className = 'safety-ok'; }, 3000);

  // Auto-clear IR card highlight after 4 s (IR may still be blocked on next poll)
  const timerRef = side === 'front' ? irFrontTimer : irBackTimer;
  if (timerRef) clearTimeout(timerRef);
  const t = setTimeout(() => {
    if (card) card.classList.remove('blocked');
    if (stat) { stat.textContent = 'CLEAR'; stat.classList.remove('blocked'); }
  }, 4000);
  if (side === 'front') irFrontTimer = t; else irBackTimer = t;
}

// ================================================================
//  ACCIDENT BANNER FUNCTIONS
// ================================================================
let accidentActive = false;

function showAccidentBanner(type, pitch, roll) {
  accidentActive = true;
  const banner = document.getElementById('accidentBanner');
  const desc   = document.getElementById('accidentDesc');
  const sub    = document.getElementById('accidentSub');
  if (type === 'ORIENTATION')
    desc.textContent = 'Car rolled over / tipped beyond safe angle — motors stopped!';
  else if (type === 'IMPACT')
    desc.textContent = 'Sudden impact detected — car stopped for safety!';
  else
    desc.textContent = 'Abnormal condition detected — motors stopped!';

  sub.textContent = 'Pitch: ' + parseFloat(pitch).toFixed(1) + '°  |  Roll: '
                  + parseFloat(roll).toFixed(1) + '°  |  Type: ' + type;

  banner.classList.add('show');

  // Loud alarm + haptic
  beepAlertImmediate(600, 300);
  setTimeout(() => beepAlertImmediate(800, 300), 400);
  setTimeout(() => beepAlertImmediate(600, 300), 800);
  if (navigator.vibrate) navigator.vibrate([300, 100, 300, 100, 300]);

  // Browser Notification (if permission granted)
  sendBrowserNotification('🚨 ACCIDENT DETECTED',
    'ESP32 Car has been stopped. ' + desc.textContent);

  // Safety status
  const ss = document.getElementById('safetyStatus');
  ss.textContent = 'ACCIDENT!';
  ss.className   = 'safety-crit';
}

function hideAccidentBanner() {
  accidentActive = false;
  document.getElementById('accidentBanner').classList.remove('show');
  const ss = document.getElementById('safetyStatus');
  if (ss.textContent === 'ACCIDENT!') {
    ss.textContent = 'ACTIVE'; ss.className = 'safety-ok';
  }
}

function acknowledgeAccident() {
  // Tell the ESP32 the user has seen the alert
  if (!wsSend('ACCIDENT_ACK')) {
    fetch('/accident_ack').catch(() => {});
  }
  hideAccidentBanner();
}

// Browser Notification API wrapper
function sendBrowserNotification(title, body) {
  if (!('Notification' in window)) return;
  if (Notification.permission === 'granted') {
    new Notification(title, { body, icon: '/icon' });
  } else if (Notification.permission !== 'denied') {
    Notification.requestPermission().then(perm => {
      if (perm === 'granted') new Notification(title, { body, icon: '/icon' });
    });
  }
}

// Immediate beep (no 3-second throttle — for safety alerts)
function beepAlertImmediate(freq, duration) {
  if (!audioCtx) audioCtx = new (window.AudioContext || window.webkitAudioContext)();
  const osc = audioCtx.createOscillator();
  const gain = audioCtx.createGain();
  osc.connect(gain);
  gain.connect(audioCtx.destination);
  osc.frequency.value = freq;
  osc.type = 'square';
  gain.gain.setValueAtTime(0.4, audioCtx.currentTime);
  gain.gain.exponentialRampToValueAtTime(0.001, audioCtx.currentTime + duration / 1000);
  osc.start(audioCtx.currentTime);
  osc.stop(audioCtx.currentTime + duration / 1000);
}

// Request notification permission early (on first user interaction)
document.addEventListener('click', function reqNotif() {
  if ('Notification' in window && Notification.permission === 'default') {
    Notification.requestPermission();
  }
  document.removeEventListener('click', reqNotif);
}, { once: true });

// ================================================================
//  [6] GAS ALERT BEEP — Web Audio API
// ================================================================
let audioCtx    = null;
let lastBeepTime = 0;

function beepAlert(freq, duration) {
  freq     = freq     || 880;
  duration = duration || 200;
  const now = Date.now();
  if (now - lastBeepTime < 3000) return;
  lastBeepTime = now;
  if (!audioCtx) audioCtx = new (window.AudioContext || window.webkitAudioContext)();
  const osc  = audioCtx.createOscillator();
  const gain = audioCtx.createGain();
  osc.connect(gain);
  gain.connect(audioCtx.destination);
  osc.frequency.value = freq;
  osc.type = 'square';
  gain.gain.setValueAtTime(0.3, audioCtx.currentTime);
  gain.gain.exponentialRampToValueAtTime(0.001, audioCtx.currentTime + duration / 1000);
  osc.start();
  osc.stop(audioCtx.currentTime + duration / 1000);
}

// ================================================================
//  LOCATION — Hardcoded: LNMIIT Jamdoli, Jaipur
//  Coordinates: 26.8638° N, 75.8652° E
// ================================================================
function initLocation() {
  const LAT = 26.8638, LON = 75.8652;
  document.getElementById('locLat').textContent    = LAT.toFixed(6);
  document.getElementById('locLon').textContent    = LON.toFixed(6);
  const statusEl = document.getElementById('locStatus');
  statusEl.textContent = 'FIXED';
  statusEl.style.color = 'var(--green)';
  document.getElementById('locMapLink').href =
    'https://www.google.com/maps?q=' + LAT + ',' + LON;
}

// ================================================================
//  [7] SESSION STATS
// ================================================================
let statCmds = 0, statMaxGas = 0, statMaxTemp = 0;
const statStart = Date.now();

function initStats() {
  setInterval(() => {
    const s   = Math.floor((Date.now() - statStart) / 1000);
    const m   = Math.floor(s / 60);
    const sec = s % 60;
    document.getElementById('statUptime').textContent =
      m + ':' + String(sec).padStart(2, '0');
  }, 1000);
}

// ================================================================
//  [8] CSV LOG EXPORT
// ================================================================
const sensorLog = [];

function downloadCSV() {
  if (sensorLog.length === 0) {
    alert('No data logged yet. Wait for sensor readings to appear.');
    return;
  }
  const rows = sensorLog.map(r =>
    r.t + ',' + r.temp + ',' + r.hum + ',' + r.gas + ',' + r.pitch + ',' + r.roll);
  const blob = new Blob(['time,temp,hum,gas,pitch,roll\n' + rows.join('\n')],
    { type: 'text/csv' });
  const a = document.createElement('a');
  a.href = URL.createObjectURL(blob);
  a.download = 'esp32car_' + new Date().toISOString().slice(0,10) + '.csv';
  a.click();
}

// ================================================================
//  MAIN APP INIT
// ================================================================
function initApp() {
  requestWakeLock();
  setSpeed(70);
  resizeCanvas();
  window.addEventListener('resize', () => { resizeCanvas(); drawGraph(); });
  drawTilt(0, 0);
  initWebSocket();
  startHeartbeat();
  setInterval(() => { if (!wsReady) updateSensorsHTTP(); }, 2000);
  initLocation();
  initStats();
}

// ================================================================
//  [4] WEBSOCKET — with PING/PONG latency badge
// ================================================================
let ws          = null;
let wsReady     = false;
let wsRetry     = null;
let pingStart   = 0;
let pingInterval = null;
const wsBadge  = document.getElementById('wsBadge');

function setWsBadge(state) {
  const labels = { on:'WS LIVE', off:'WS OFF', con:'WS...' };
  wsBadge.textContent = labels[state] || 'WS OFF';
  wsBadge.className   = 'ws-' + state;
}

function initWebSocket() {
  if (ws) { try { ws.close(); } catch(e){} }
  setWsBadge('con');
  const host = window.location.hostname;
  ws = new WebSocket('ws://' + host + ':81');

  ws.onopen = () => {
    wsReady = true;
    setWsBadge('on');
    clearTimeout(wsRetry);
    // Start latency pings every 2 s
    if (pingInterval) clearInterval(pingInterval);
    pingInterval = setInterval(() => {
      if (!wsReady || !ws || ws.readyState !== WebSocket.OPEN) return;
      pingStart = performance.now();
      ws.send('PING');
    }, 2000);
  };

  ws.onclose = () => {
    wsReady = false;
    setWsBadge('off');
    if (pingInterval) { clearInterval(pingInterval); pingInterval = null; }
    wsRetry = setTimeout(initWebSocket, 3000);
  };

  ws.onerror = () => { wsReady = false; };

  ws.onmessage = (e) => {
    if (e.data === 'ACK') return;

    // [4] Handle PONG — update badge with RTT in ms
    if (e.data === 'PONG') {
      const rtt = Math.round(performance.now() - pingStart);
      wsBadge.textContent = rtt + 'ms';
      wsBadge.className   = rtt < 50 ? 'ws-on' : rtt < 150 ? 'ws-con' : 'ws-off';
      return;
    }

    try {
      const d = JSON.parse(e.data);

      // [10] Handle crash/impact alert from ESP32
      if (d.alert === 'IMPACT') {
        const ss = document.getElementById('safetyStatus');
        ss.textContent = 'IMPACT!';
        ss.className   = 'safety-crit';
        if (navigator.vibrate) navigator.vibrate([200, 100, 200]);
        beepAlert(440, 500);
        setTimeout(() => { ss.textContent = 'ACTIVE'; ss.className = 'safety-ok'; }, 4000);
        return;
      }

      // IR front obstacle alert
      if (d.alert === 'IR_FRONT') {
        showIRAlert('front', d.msg || 'Front obstacle detected — car stopped!');
        return;
      }

      // IR back obstacle alert
      if (d.alert === 'IR_BACK') {
        showIRAlert('back', d.msg || 'Rear obstacle detected — car stopped!');
        return;
      }

      // Accident / rollover alert
      if (d.alert === 'ACCIDENT') {
        showAccidentBanner(d.type || 'UNKNOWN', d.pitch || 0, d.roll || 0);
        return;
      }

      // Accident cleared
      if (d.alert === 'ACCIDENT_CLEAR') {
        hideAccidentBanner();
        return;
      }

      handleSensorData(d);
    } catch(err) { /* non-JSON frame */ }
  };
}

function wsSend(msg) {
  if (wsReady && ws && ws.readyState === WebSocket.OPEN) {
    ws.send(msg);
    return true;
  }
  return false;
}

// ================================================================
//  SPEED CONTROL
// ================================================================
const ARC_LEN  = Math.PI * 36;
const arcFg    = document.getElementById('arcFg');
const gaugePct = document.getElementById('gaugePct');
const gaugePwm = document.getElementById('gaugePwm');
const slVal    = document.getElementById('slVal');
const slider   = document.getElementById('speedSlider');

let maxSpeedPct = 70;
let maxSpeed    = Math.round(70 / 100 * 255);

function setSpeed(pct, from) {
  maxSpeedPct = Math.round(Math.max(1, Math.min(100, pct)));
  maxSpeed    = Math.round((maxSpeedPct / 100) * 255);
  const p = maxSpeedPct / 100;
  arcFg.setAttribute('stroke-dasharray', (p * ARC_LEN).toFixed(1) + ' ' + ARC_LEN.toFixed(1));
  gaugePct.textContent = maxSpeedPct + '%';
  gaugePwm.textContent = 'PWM ' + maxSpeed;
  slVal.textContent    = maxSpeedPct + '%';
  if (from !== 'slider') slider.value = maxSpeedPct;
  document.querySelectorAll('.pbtn').forEach(btn => {
    btn.classList.toggle('active', parseInt(btn.dataset.pct) === maxSpeedPct);
  });
}
document.querySelectorAll('.pbtn').forEach(btn => {
  btn.addEventListener('click', () => setSpeed(parseInt(btn.dataset.pct)));
});
slider.addEventListener('input', () => setSpeed(parseInt(slider.value), 'slider'));
document.addEventListener('keydown', e => {
  if (e.key === '+' || e.key === '=') setSpeed(maxSpeedPct + 5);
  if (e.key === '-' || e.key === '_') setSpeed(maxSpeedPct - 5);
});

// ================================================================
//  HEARTBEAT
// ================================================================
let currentDir     = 'stop';
let heartbeatTimer = null;
let lastSpdVal     = 200;

function startHeartbeat() {
  clearInterval(heartbeatTimer);
  heartbeatTimer = setInterval(() => {
    if (currentDir !== 'stop') {
      if (!wsSend('CMD:' + currentDir + ':' + lastSpdVal)) {
        fetch('/move?dir=' + currentDir + '&speed=' + lastSpdVal).catch(() => {});
      }
    }
  }, 1500);
}

// ================================================================
//  JOYSTICK  — [13] Haptic feedback on direction change
// ================================================================
const jsbase  = document.getElementById('jsbase');
const stick   = document.getElementById('stick');
const dirTxt  = document.getElementById('dirTxt');
const spdFill = document.getElementById('spdFill');
const spdPct  = document.getElementById('spdPct');
const jLabels = {
  forward: document.getElementById('jl-fwd'),
  back:    document.getElementById('jl-bck'),
  left:    document.getElementById('jl-lft'),
  right:   document.getElementById('jl-rgt')
};

const R        = 80;
const DEADZONE = 15;
const CENTER   = 110;
let dragging   = false;
let lastDir    = '';
let cmdTimer   = null;

function setStick(dx, dy) {
  stick.style.left = (CENTER + dx) + 'px';
  stick.style.top  = (CENTER + dy) + 'px';
}

function resetStick() {
  setStick(0, 0);
  spdFill.style.width = '0%';
  spdPct.textContent  = '0%';
  dirTxt.textContent  = 'IDLE';
  Object.values(jLabels).forEach(el => el.classList.remove('active'));
  lastDir    = '';
  currentDir = 'stop';
  if (!wsSend('CMD:stop')) fetch('/move?dir=stop').catch(() => {});
}

function highlightDir(d) {
  Object.values(jLabels).forEach(el => el.classList.remove('active'));
  if (d && jLabels[d]) jLabels[d].classList.add('active');
}

function sendMove(dir, spd) {
  if (dir === lastDir) return;
  lastDir    = dir;
  currentDir = dir;
  lastSpdVal = spd;

  // [13] Haptic pulse on direction change
  if (navigator.vibrate) navigator.vibrate(40);

  // [7] Session command counter
  statCmds++;
  document.getElementById('statCmds').textContent = statCmds;

  clearTimeout(cmdTimer);
  cmdTimer = setTimeout(() => {
    if (!wsSend('CMD:' + dir + ':' + spd)) {
      fetch('/move?dir=' + dir + '&speed=' + spd).catch(() => {});
    }
  }, 16);
}

function processJoystick(cx, cy) {
  const rect = jsbase.getBoundingClientRect();
  let dx = cx - (rect.left + rect.width  / 2);
  let dy = cy - (rect.top  + rect.height / 2);
  const dist = Math.sqrt(dx*dx + dy*dy);
  const cd   = Math.min(dist, R);
  if (dist > 0) { dx = (dx/dist)*cd; dy = (dy/dist)*cd; }
  setStick(dx, dy);
  const joystickPct = Math.round((cd / R) * 100);
  spdFill.style.width = joystickPct + '%';
  spdPct.textContent  = joystickPct + '%';
  if (cd < DEADZONE) { resetStick(); return; }
  const minSpd = Math.max(55, Math.round(maxSpeed * 0.3));
  const spd    = Math.round(minSpd + (cd / R) * (maxSpeed - minSpd));
  const ang    = Math.atan2(dy, dx) * 180 / Math.PI;
  let dir;
  if      (ang > -135 && ang < -45)  { dir='forward'; dirTxt.textContent='FWD';  }
  else if (ang >   45 && ang <  135) { dir='back';    dirTxt.textContent='REV';  }
  else if (ang >= 135 || ang <= -135){ dir='left';    dirTxt.textContent='LEFT'; }
  else                                { dir='right';   dirTxt.textContent='RIGHT';}
  highlightDir(dir);
  sendMove(dir, spd);
}

jsbase.addEventListener('touchstart', e => { e.preventDefault(); dragging=true; stick.classList.add('dragging'); }, {passive:false});
document.addEventListener('touchend',  () => { if (!dragging) return; dragging=false; stick.classList.remove('dragging'); resetStick(); });
document.addEventListener('touchmove', e => { if (!dragging) return; e.preventDefault(); processJoystick(e.touches[0].clientX, e.touches[0].clientY); }, {passive:false});
jsbase.addEventListener('mousedown', e => { dragging=true; stick.classList.add('dragging'); e.preventDefault(); });
document.addEventListener('mouseup',   () => { if (!dragging) return; dragging=false; stick.classList.remove('dragging'); resetStick(); });
document.addEventListener('mousemove', e => { if (!dragging) return; processJoystick(e.clientX, e.clientY); });

const keyDir   = {ArrowUp:'forward',ArrowDown:'back',ArrowLeft:'left',ArrowRight:'right'};
const keysHeld = new Set();
document.addEventListener('keydown', e => {
  if (keyDir[e.key] && !keysHeld.has(e.key)) {
    e.preventDefault();
    keysHeld.add(e.key);
    lastSpdVal = maxSpeed;
    currentDir = keyDir[e.key];
    const dir  = keyDir[e.key];
    statCmds++;
    document.getElementById('statCmds').textContent = statCmds;
    if (!wsSend('CMD:' + dir + ':' + maxSpeed)) {
      fetch('/move?dir=' + dir + '&speed=' + maxSpeed).catch(() => {});
    }
    dirTxt.textContent = ({forward:'FWD',back:'REV',left:'LEFT',right:'RIGHT'})[dir];
    highlightDir(dir);
    spdFill.style.width = maxSpeedPct + '%';
    spdPct.textContent  = maxSpeedPct + '%';
  }
});
document.addEventListener('keyup', e => {
  if (keyDir[e.key]) {
    keysHeld.delete(e.key);
    if (keysHeld.size === 0) {
      currentDir = 'stop';
      if (!wsSend('CMD:stop')) fetch('/move?dir=stop').catch(() => {});
      dirTxt.textContent  = 'IDLE';
      spdFill.style.width = '0%';
      spdPct.textContent  = '0%';
      highlightDir(null);
    }
  }
});

// ================================================================
//  [11] TILT-TO-STEER
// ================================================================
let tiltMode = false;

function toggleTilt() {
  if (!tiltMode) {
    if (typeof DeviceOrientationEvent !== 'undefined' &&
        typeof DeviceOrientationEvent.requestPermission === 'function') {
      DeviceOrientationEvent.requestPermission()
        .then(response => { if (response === 'granted') enableTilt(); })
        .catch(() => {});
    } else {
      enableTilt();
    }
  } else {
    disableTilt();
  }
}

function enableTilt() {
  tiltMode = true;
  const btn = document.getElementById('tiltBtn');
  btn.textContent  = 'TILT-TO-STEER: ON';
  btn.style.color  = 'var(--cyan)';
  btn.style.borderColor = 'var(--cyan)';
  window.addEventListener('deviceorientation', handleTilt);
}

function disableTilt() {
  tiltMode = false;
  const btn = document.getElementById('tiltBtn');
  btn.textContent  = 'TILT-TO-STEER: OFF';
  btn.style.color  = 'var(--muted)';
  btn.style.borderColor = 'var(--border)';
  window.removeEventListener('deviceorientation', handleTilt);
  if (!wsSend('CMD:stop')) fetch('/move?dir=stop').catch(() => {});
  currentDir = 'stop';
  dirTxt.textContent  = 'IDLE';
  spdFill.style.width = '0%';
  spdPct.textContent  = '0%';
  highlightDir(null);
}

function handleTilt(e) {
  if (!tiltMode) return;
  const pitch = e.beta;
  const roll  = e.gamma;

  // Null guard — some Android WebViews fire events with null values
  if (pitch === null && roll === null) {
    const btn = document.getElementById('tiltBtn');
    btn.textContent   = 'TILT-TO-STEER: NO SENSOR DATA';
    btn.style.color   = 'var(--red)';
    return;
  }

  const DEAD = 8;
  let dir = 'stop';
  const spd = maxSpeed;

  if      (pitch !== null && pitch < -DEAD) dir = 'forward';
  else if (pitch !== null && pitch >  DEAD) dir = 'back';
  else if (roll  !== null && roll  < -DEAD) dir = 'left';
  else if (roll  !== null && roll  >  DEAD) dir = 'right';

  // Show live tilt angles on the button
  const btn = document.getElementById('tiltBtn');
  const pb  = (pitch !== null ? pitch.toFixed(0) : '?');
  const rb  = (roll  !== null ? roll.toFixed(0)  : '?');
  btn.textContent = 'TILT ON  P:' + pb + '°  R:' + rb + '°';

  if (dir !== currentDir) {
    currentDir = dir;
    lastSpdVal = spd;
    if (dir === 'stop') {
      if (!wsSend('CMD:stop')) fetch('/move?dir=stop').catch(() => {});
      dirTxt.textContent  = 'IDLE';
      spdFill.style.width = '0%';
      spdPct.textContent  = '0%';
      highlightDir(null);
    } else {
      if (!wsSend('CMD:' + dir + ':' + spd))
        fetch('/move?dir=' + dir + '&speed=' + spd).catch(() => {});
      dirTxt.textContent = ({forward:'FWD',back:'REV',left:'LEFT',right:'RIGHT'})[dir];
      spdFill.style.width = maxSpeedPct + '%';
      spdPct.textContent  = maxSpeedPct + '%';
      highlightDir(dir);
      if (navigator.vibrate) navigator.vibrate(40);
    }
  }
}

// ================================================================
//  GAS GRAPH
// ================================================================
const canvas  = document.getElementById('graph');
const ctx     = canvas.getContext('2d');
const gasData = [];
const N       = 30;
const GAS_MAX = 4095;
const DANGER  = 800;

function resizeCanvas() {
  canvas.width  = canvas.parentElement.clientWidth - 32;
  canvas.height = 130;
}

function drawGraph() {
  const W = canvas.width, H = canvas.height;
  ctx.clearRect(0, 0, W, H);
  ctx.strokeStyle = 'rgba(196,208,232,0.7)';
  ctx.lineWidth = 1;
  for (let i=1; i<4; i++) {
    const gy = H * i/4;
    ctx.beginPath(); ctx.moveTo(0,gy); ctx.lineTo(W,gy); ctx.stroke();
  }
  const dY = H * (1 - DANGER / GAS_MAX);
  ctx.fillStyle = 'rgba(198,40,40,0.06)';
  ctx.fillRect(0, 0, W, dY);
  ctx.save();
  ctx.strokeStyle = 'rgba(198,40,40,0.4)';
  ctx.lineWidth = 1; ctx.setLineDash([5,4]);
  ctx.beginPath(); ctx.moveTo(0,dY); ctx.lineTo(W,dY); ctx.stroke();
  ctx.restore();
  ctx.fillStyle = 'rgba(198,40,40,0.6)';
  ctx.font = '9px IBM Plex Mono, Courier New';
  ctx.fillText('DANGER', 5, dY - 4);
  if (gasData.length < 2) return;
  const step = W / (gasData.length - 1);
  const pt   = i => ({ x: i*step, y: H*(1 - gasData[i]/GAS_MAX) });
  const grad = ctx.createLinearGradient(0,0,0,H);
  grad.addColorStop(0, 'rgba(0,110,184,0.22)');
  grad.addColorStop(1, 'rgba(0,110,184,0.01)');
  const p0 = pt(0);
  ctx.beginPath(); ctx.moveTo(p0.x, p0.y);
  for (let i=1; i<gasData.length; i++) {
    const p=pt(i), pp=pt(i-1), cx2=(pp.x+p.x)/2;
    ctx.bezierCurveTo(cx2,pp.y,cx2,p.y,p.x,p.y);
  }
  const pl = pt(gasData.length-1);
  ctx.lineTo(pl.x,H); ctx.lineTo(p0.x,H); ctx.closePath();
  ctx.fillStyle = grad; ctx.fill();
  ctx.beginPath(); ctx.moveTo(p0.x, p0.y);
  for (let i=1; i<gasData.length; i++) {
    const p=pt(i), pp=pt(i-1), cx2=(pp.x+p.x)/2;
    ctx.bezierCurveTo(cx2,pp.y,cx2,p.y,p.x,p.y);
  }
  ctx.strokeStyle='#006eb8'; ctx.lineWidth=2.5; ctx.stroke();
  ctx.beginPath(); ctx.arc(pl.x,pl.y,5,0,Math.PI*2);
  ctx.fillStyle='#006eb8'; ctx.fill();
  ctx.beginPath(); ctx.arc(pl.x,pl.y,9,0,Math.PI*2);
  ctx.strokeStyle='rgba(0,110,184,0.3)'; ctx.lineWidth=2; ctx.stroke();
}

// ================================================================
//  TILT BUBBLE VISUALIZER
// ================================================================
const tiltCanvas = document.getElementById('tiltCanvas');
const tCtx = tiltCanvas.getContext('2d');

function drawTilt(pitch, roll) {
  const W = tiltCanvas.width, H = tiltCanvas.height;
  const cx = W/2, cy = H/2;
  const outerR = Math.min(W,H)/2 - 6;
  tCtx.clearRect(0, 0, W, H);
  tCtx.beginPath(); tCtx.arc(cx,cy,outerR,0,Math.PI*2);
  tCtx.fillStyle = '#e0eaf8'; tCtx.fill();
  tCtx.strokeStyle = '#c4d0e8'; tCtx.lineWidth = 2; tCtx.stroke();
  [0.65, 0.35].forEach(r => {
    tCtx.beginPath(); tCtx.arc(cx,cy,outerR*r,0,Math.PI*2);
    tCtx.strokeStyle = '#c4d0e8'; tCtx.lineWidth = 1; tCtx.stroke();
  });
  tCtx.strokeStyle = '#b8c8e0'; tCtx.lineWidth = 1;
  tCtx.beginPath(); tCtx.moveTo(cx-outerR,cy); tCtx.lineTo(cx+outerR,cy); tCtx.stroke();
  tCtx.beginPath(); tCtx.moveTo(cx,cy-outerR); tCtx.lineTo(cx,cy+outerR); tCtx.stroke();
  tCtx.fillStyle = '#6b84aa'; tCtx.font = '8px IBM Plex Mono, Courier New';
  tCtx.textAlign = 'center'; tCtx.fillText('P+', cx, cy-outerR+10);
  tCtx.fillText('P-', cx, cy+outerR-3);
  tCtx.textAlign = 'left';  tCtx.fillText('R+', cx+outerR-14, cy-3);
  tCtx.textAlign = 'right'; tCtx.fillText('R-', cx-outerR+14, cy-3);
  const MAX_ANGLE = 45, maxR = outerR * 0.78;
  const rawBx = cx + (roll/MAX_ANGLE)*maxR;
  const rawBy = cy - (pitch/MAX_ANGLE)*maxR;
  const dist  = Math.sqrt((rawBx-cx)**2+(rawBy-cy)**2);
  const clamp = dist > maxR ? maxR/dist : 1;
  const bx = cx + (rawBx-cx)*clamp;
  const by = cy + (rawBy-cy)*clamp;
  tCtx.shadowBlur  = 16; tCtx.shadowColor = 'rgba(97,39,181,0.35)';
  const bGrad = tCtx.createRadialGradient(bx-4,by-4,2,bx,by,16);
  bGrad.addColorStop(0, 'rgba(180,150,255,0.95)');
  bGrad.addColorStop(1, 'rgba(97,39,181,0.45)');
  tCtx.beginPath(); tCtx.arc(bx,by,16,0,Math.PI*2);
  tCtx.fillStyle = bGrad; tCtx.fill();
  tCtx.shadowBlur = 0; tCtx.strokeStyle = '#7c3aed'; tCtx.lineWidth = 1.5; tCtx.stroke();
  tCtx.beginPath(); tCtx.arc(cx,cy,4,0,Math.PI*2);
  tCtx.fillStyle = '#0063a8'; tCtx.fill();
}

// ================================================================
//  SHARED SENSOR DATA HANDLER
//  [5] Gas Trend  [6] Beep  [7] Stats  [8] Log  [13] Haptic
// ================================================================
let lastGasVal = 0;

function handleSensorData(d) {
  document.getElementById('temp').textContent   = d.temp;
  document.getElementById('hum').textContent    = d.hum;
  document.getElementById('gas').textContent    = d.gas;
  document.getElementById('gasNow').textContent = d.gas + ' ADC';

  const pct = Math.min(100, (d.gas / GAS_MAX) * 100);
  document.getElementById('gbarFill').style.width = pct + '%';

  const gasCard = document.getElementById('gasCard');
  const gstatus = document.getElementById('gstatus');
  if (d.gas > DANGER) {
    gasCard.classList.add('danger');
    gstatus.textContent = 'ALERT!';
    gstatus.style.color = 'var(--red)';
    beepAlert(880, 300);
    if (navigator.vibrate) navigator.vibrate([100, 50, 100]);
  } else {
    gasCard.classList.remove('danger');
    gstatus.textContent = 'SAFE';
    gstatus.style.color = 'var(--green)';
  }

  // [5] Gas trend arrow
  const trend  = d.gas - lastGasVal;
  const trendEl = document.getElementById('gasTrend');
  if (trendEl) {
    if      (trend >  30) { trendEl.textContent = '\u25b2'; trendEl.style.color = 'var(--red)'; }
    else if (trend < -30) { trendEl.textContent = '\u25bc'; trendEl.style.color = 'var(--green)'; }
    else                  { trendEl.textContent = '\u2014'; trendEl.style.color = 'var(--muted)'; }
  }
  lastGasVal = d.gas;

  // Safety watchdog display
  const ss = document.getElementById('safetyStatus');
  if (d.safe !== undefined) {
    if (d.safe) { ss.textContent = 'ACTIVE'; ss.className = 'safety-ok'; }
    else        { ss.textContent = 'TIMEOUT!'; ss.className = 'safety-warn'; }
  }

  // Gas graph
  gasData.push(d.gas);
  if (gasData.length > N) gasData.shift();
  drawGraph();

  // IMU display
  const mpuEl = document.getElementById('mpuStatus');
  if (d.mpu) {
    mpuEl.textContent = 'ACTIVE'; mpuEl.style.color = 'var(--green)';
    document.getElementById('pitchVal').textContent = d.pitch.toFixed(1);
    document.getElementById('rollVal').textContent  = d.roll.toFixed(1);
    document.getElementById('axVal').textContent    = d.ax.toFixed(2);
    document.getElementById('ayVal').textContent    = d.ay.toFixed(2);
    document.getElementById('azVal').textContent    = d.az.toFixed(2);
    document.getElementById('gxVal').textContent    = d.gx.toFixed(1);
    document.getElementById('gyVal').textContent    = d.gy.toFixed(1);
    document.getElementById('gzVal').textContent    = d.gz.toFixed(1);
    drawTilt(d.pitch, d.roll);
  } else {
    mpuEl.textContent = 'OFFLINE'; mpuEl.style.color = 'var(--red)';
  }

  // [7] Session stats
  if (d.gas > statMaxGas)  { statMaxGas  = d.gas;  document.getElementById('statMaxGas').textContent  = statMaxGas; }
  if (d.temp > statMaxTemp){ statMaxTemp = d.temp; document.getElementById('statMaxTemp').textContent = parseFloat(statMaxTemp).toFixed(1); }

  // [8] Sensor log for CSV export
  sensorLog.push({
    t: new Date().toLocaleTimeString(),
    temp:  d.temp,
    hum:   d.hum,
    gas:   d.gas,
    pitch: d.mpu ? d.pitch.toFixed(1) : 0,
    roll:  d.mpu ? d.roll.toFixed(1)  : 0
  });
  if (sensorLog.length > 300) sensorLog.shift();

  // ── IR sensor status update (from periodic sensor JSON) ──────────
  if (d.ir_front !== undefined) {
    const fc = document.getElementById('irFrontCard');
    const fs = document.getElementById('irFrontStat');
    if (d.ir_front) {
      fc.classList.add('blocked'); fs.textContent = 'BLOCKED!'; fs.classList.add('blocked');
    } else {
      fc.classList.remove('blocked'); fs.textContent = 'CLEAR'; fs.classList.remove('blocked');
      if (irFrontTimer) { clearTimeout(irFrontTimer); irFrontTimer = null; }
    }
  }
  if (d.ir_back !== undefined) {
    const bc = document.getElementById('irBackCard');
    const bs = document.getElementById('irBackStat');
    if (d.ir_back) {
      bc.classList.add('blocked'); bs.textContent = 'BLOCKED!'; bs.classList.add('blocked');
    } else {
      bc.classList.remove('blocked'); bs.textContent = 'CLEAR'; bs.classList.remove('blocked');
      if (irBackTimer) { clearTimeout(irBackTimer); irBackTimer = null; }
    }
  }

  // ── Accident state sync (from periodic sensor JSON) ───────────────
  if (d.accident !== undefined) {
    if (d.accident && !accidentActive) {
      // Accident still active on ESP32 but banner not shown — show it
      showAccidentBanner('ACTIVE', d.pitch || 0, d.roll || 0);
    } else if (!d.accident && accidentActive) {
      hideAccidentBanner();
    }
  }
}

// ================================================================
//  HTTP FALLBACK POLLER
// ================================================================
function updateSensorsHTTP() {
  fetch('/data')
    .then(r => r.json())
    .then(d => handleSensorData(d))
    .catch(() => {});
}
</script>
</body>
</html>
)rawliteral";
