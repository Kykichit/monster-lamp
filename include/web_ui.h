#pragma once
#include <Arduino.h>

static const char MONSTER_ICON_SVG[] PROGMEM = R"rawliteral(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 192 192">
<rect width="192" height="192" rx="46" fill="#121324"/>
<rect x="38" y="38" width="52" height="52" rx="19" fill="#9b87f5"/>
<rect x="102" y="38" width="52" height="52" rx="26" fill="#f5f3ff" fill-opacity="0.92"/>
<rect x="38" y="102" width="52" height="52" rx="26" fill="#f5f3ff" fill-opacity="0.75"/>
<rect x="102" y="102" width="52" height="52" rx="19" fill="#9b87f5" fill-opacity="0.85"/>
</svg>)rawliteral";

static const char MONSTER_MANIFEST_JSON[] PROGMEM = R"rawliteral({
  "name": "Smooth — Local Light & Setup",
  "short_name": "Smooth",
  "start_url": "/",
  "display": "standalone",
  "background_color": "#0c0d16",
  "theme_color": "#0c0d16",
  "orientation": "portrait",
  "icons": [{"src": "/icon.svg", "sizes": "192x192 512x512", "type": "image/svg+xml", "purpose": "any maskable"}]
})rawliteral";

// Локальный портал в дизайне Windows 11 Smooth (без банки Monster, со стикерами/GIF, сменой обоев и мульти-Wi-Fi)
static const char MONSTER_INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="theme-color" content="#0c0d16">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Smooth">
<link rel="manifest" href="/manifest.json">
<link rel="icon" type="image/svg+xml" href="/icon.svg">
<link rel="apple-touch-icon" href="/icon.svg">
<title>Smooth — Local Light & Wi-Fi</title>
<style>
:root{
  --accent:#9b87f5;--accent-rgb:155,135,245;
  --glass:rgba(20,21,32,0.62);--glass-elev:rgba(30,32,48,0.74);
  --glass-tile:rgba(255,255,255,0.055);--glass-tile-hover:rgba(255,255,255,0.095);
  --rim:rgba(255,255,255,0.14);--rim-top:rgba(255,255,255,0.24);
  --fg:#f5f6fa;--muted:rgba(235,238,250,0.6);
  --shadow:0 18px 46px rgba(0,0,0,0.48);--spring:cubic-bezier(0.22,1.28,0.36,1);
}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;margin:0;padding:0}
html,body{min-height:100vh;color:var(--fg);overflow-x:hidden}
body{
  font-family:'Segoe UI Variable Display','Segoe UI',-apple-system,BlinkMacSystemFont,Roboto,sans-serif;
  background:#0b0c14;max-width:480px;margin:0 auto;
  padding:calc(env(safe-area-inset-top,10px) + 8px) 14px calc(env(safe-area-inset-bottom,12px) + 88px);
}
.wall-layer{position:fixed;inset:0;z-index:-2;background-size:cover;background-position:center;transition:background .45s}
.wall-dimmer{position:fixed;inset:0;z-index:-1;background:rgba(6,7,14,0.28);pointer-events:none}
.wall-0{background:radial-gradient(120% 70% at 15% 20%,#3c2a85 0%,transparent 58%),radial-gradient(110% 80% at 88% 30%,#65379b 0%,transparent 55%),radial-gradient(130% 90% at 50% 95%,#241b57 0%,#0b0b18 72%)}
.wall-1{background:radial-gradient(100% 55% at 50% 8%,#14b8a6 0%,transparent 55%),radial-gradient(90% 60% at 82% 18%,#6366f1 0%,transparent 60%),linear-gradient(180deg,#081521 0%,#090d16 100%)}
.wall-2{background:radial-gradient(115% 70% at 20% 15%,#9d4edd 0%,transparent 58%),radial-gradient(105% 75% at 85% 45%,#ff6b6b 0%,transparent 58%),linear-gradient(180deg,#1f0d29 0%,#100917 100%)}
.wall-3{background:radial-gradient(110% 65% at 75% 15%,#0ea5e9 0%,transparent 58%),radial-gradient(110% 75% at 20% 50%,#1d4ed8 0%,transparent 62%),linear-gradient(180deg,#071326 0%,#060913 100%)}

.island{
  background:var(--glass);backdrop-filter:blur(28px) saturate(165%);-webkit-backdrop-filter:blur(28px) saturate(165%);
  border:1px solid var(--rim);box-shadow:inset 0 1px 0 var(--rim-top),var(--shadow);
  border-radius:22px;padding:15px;margin-bottom:12px;position:relative;overflow:hidden;
}
.lock-screen{min-height:88vh;display:flex;flex-direction:column;justify-content:center;align-items:center;text-align:center}
.lock-clock{font-size:52px;font-weight:700;letter-spacing:-1.6px;line-height:1;margin-bottom:4px}
.lock-date{font-size:13px;color:var(--muted);margin-bottom:20px}
.sticker-frame{width:84px;height:84px;margin:0 auto 10px;border-radius:22px;overflow:hidden;border:1.5px solid var(--rim-top);box-shadow:0 10px 26px rgba(0,0,0,.4)}
.sticker-frame img{width:100%;height:100%;object-fit:cover;display:block}
.hint-box{background:rgba(var(--accent-rgb),.16);border:1px solid rgba(var(--accent-rgb),.38);border-radius:13px;padding:9px 11px;font-size:11.5px;margin-bottom:11px;display:none}
.field{position:relative;margin-bottom:10px;text-align:left}
.lbl{font-size:11px;font-weight:650;color:var(--muted);margin:0 0 4px 4px;display:block}
.inp{width:100%;padding:12px 38px 12px 13px;border-radius:14px;border:1px solid var(--rim);background:var(--glass-tile);color:var(--fg);font-size:14px;font-weight:550;outline:none}
.inp:focus{border-color:var(--accent)}
.eye{position:absolute;right:10px;bottom:9px;background:none;border:none;color:var(--muted);font-size:16px;cursor:pointer}
.btn-accent{width:100%;padding:13px;border-radius:14px;border:1px solid rgba(255,255,255,.22);background:linear-gradient(135deg,var(--accent),rgba(var(--accent-rgb),.78));color:#fff;font-size:14px;font-weight:700;cursor:pointer;box-shadow:0 8px 24px rgba(var(--accent-rgb),.3)}
.btn-soft{padding:9px 13px;border-radius:12px;border:1px solid var(--rim);background:var(--glass-tile);color:var(--fg);font-size:12.5px;font-weight:650;cursor:pointer}
.btn-soft.active{border-color:var(--accent);background:rgba(var(--accent-rgb),.22)}
.err-banner{margin-top:10px;padding:9px 11px;border-radius:12px;background:rgba(239,68,68,.16);border:1px solid rgba(239,68,68,.38);color:#fca5a5;font-size:12px;display:none}

.the-pill{
  min-height:44px;border-radius:999px;padding:6px 15px;margin-bottom:12px;
  background:var(--glass-elev);backdrop-filter:blur(28px);border:1px solid var(--rim);
  box-shadow:inset 0 1px 0 var(--rim-top),0 10px 26px rgba(0,0,0,.32);
  display:flex;align-items:center;justify-content:space-between;gap:10px;font-size:12.5px;font-weight:650;
}
.s-dot{width:8px;height:8px;border-radius:50%;background:#34d399;box-shadow:0 0 9px #34d399;display:inline-block}
.s-dot.warn{background:#fbbf24;box-shadow:0 0 8px #fbbf24}

.setup-banner{background:rgba(var(--accent-rgb),.18);border:1px solid rgba(var(--accent-rgb),.42);border-radius:18px;padding:12px 14px;margin-bottom:12px;display:none;align-items:center;justify-content:space-between;gap:10px}
.setup-banner.show{display:flex}

.tab-view{display:none}
.tab-view.active{display:block}
.sec-row{display:flex;align-items:center;justify-content:space-between;margin-bottom:10px}
.sec-title{font-size:12.5px;font-weight:700;color:var(--muted)}

.orb-stage{display:flex;align-items:center;gap:15px}
.dual-ring-viz{width:124px;height:124px;flex-shrink:0;position:relative;display:flex;align-items:center;justify-content:center;cursor:pointer}
.ring-halo{position:absolute;inset:6px;border-radius:50%;filter:blur(18px);opacity:.5;pointer-events:none}
.bento2{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.metric{padding:9px 11px;border-radius:14px;background:var(--glass-tile);border:1px solid var(--rim)}
.metric-l{font-size:10px;color:var(--muted);font-weight:600}
.metric-v{font-size:14px;font-weight:750;margin-top:2px}

.smooth-slider{display:flex;align-items:center;gap:12px;padding:10px 14px;border-radius:16px;background:var(--glass-tile);border:1px solid var(--rim);touch-action:none;user-select:none;cursor:pointer;margin-bottom:9px}
.smooth-slider:last-child{margin-bottom:0}
.ss-track{flex:1;height:6px;border-radius:99px;background:rgba(255,255,255,.14);position:relative}
.ss-fill{position:absolute;left:0;top:0;bottom:0;border-radius:99px;background:var(--accent)}
.ss-thumb{position:absolute;top:50%;width:14px;height:14px;border-radius:50%;background:#fff;transform:translate(-50%,-50%)}
.ss-val{font-size:12.5px;font-weight:700;width:42px;text-align:right;color:var(--muted)}

.fx-grid{display:grid;grid-template-columns:repeat(2,1fr);gap:7px}
.fx-tile{padding:10px 11px;border-radius:15px;border:1px solid var(--rim);background:var(--glass-tile);color:var(--fg);cursor:pointer;display:flex;align-items:center;gap:9px}
.fx-tile.active{border-color:var(--accent);background:rgba(var(--accent-rgb),.22)}
.fx-dot{width:10px;height:10px;border-radius:50%;flex-shrink:0}

.swatches{display:flex;gap:8px;overflow-x:auto;padding-bottom:4px;margin-bottom:10px}
.sw{width:31px;height:31px;border-radius:10px;flex-shrink:0;cursor:pointer;border:1.5px solid rgba(255,255,255,.25)}
.cp-pill{flex:1;min-width:125px;display:flex;align-items:center;gap:8px;padding:7px 11px;border-radius:13px;background:var(--glass-tile);border:1px solid var(--rim);font-size:12.5px;font-weight:650}
input[type=color]{-webkit-appearance:none;border:none;width:26px;height:26px;background:none;cursor:pointer}
input[type=color]::-webkit-color-swatch-wrapper{padding:0}
input[type=color]::-webkit-color-swatch{border:1px solid var(--rim-top);border-radius:7px}

.studio-2rings{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-top:10px}
.ring-editor{background:var(--glass-tile);border:1px solid var(--rim);border-radius:16px;padding:9px;text-align:center}
.led-dot{cursor:pointer;stroke:rgba(255,255,255,.24);stroke-width:1.8}

.net-list{display:flex;flex-direction:column;gap:6px;margin:9px 0;max-height:210px;overflow-y:auto}
.net-item{display:flex;align-items:center;justify-content:space-between;padding:10px 12px;border-radius:13px;background:var(--glass-tile);border:1px solid var(--rim);cursor:pointer}
.net-tag{font-size:10px;padding:2px 6px;border-radius:6px;background:rgba(var(--accent-rgb),.22);color:var(--fg);margin-left:6px}
.status-box{padding:10px 12px;border-radius:13px;font-size:12px;line-height:1.45;margin-top:9px;background:rgba(var(--accent-rgb),.16);border:1px solid var(--accent);display:none}
.status-box.err{background:rgba(239,68,68,.16);border-color:#ef4444;color:#fca5a5}
.saved-slot{display:flex;justify-content:space-between;align-items:center;padding:8px 11px;border-radius:11px;background:var(--glass-tile);border:1px solid var(--rim);margin-bottom:6px;font-size:12px}
.chk-row{display:flex;align-items:center;gap:9px;font-size:12.5px;color:var(--muted);margin-top:9px;cursor:pointer}
.chk-row input{accent-color:var(--accent);width:16px;height:16px}
.wall-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:7px;margin:8px 0 11px}
.wall-thumb{height:46px;border-radius:12px;border:2px solid var(--rim);cursor:pointer;font-size:10px;font-weight:700;padding:4px 6px;display:flex;align-items:flex-end}
.wall-thumb.active{border-color:#fff}

.smooth-dock{
  position:fixed;bottom:calc(env(safe-area-inset-bottom,10px) + 8px);left:14px;right:14px;max-width:452px;margin:0 auto;z-index:90;
  background:var(--glass-elev);backdrop-filter:blur(30px);border:1px solid var(--rim);
  box-shadow:inset 0 1px 0 var(--rim-top),0 16px 40px rgba(0,0,0,.55);border-radius:999px;padding:5px 7px;
  display:grid;grid-template-columns:repeat(3,1fr);gap:4px;
}
.dock-item{background:none;border:none;border-radius:999px;padding:8px 4px;color:var(--muted);font-size:11.5px;font-weight:650;cursor:pointer;display:flex;align-items:center;justify-content:center;gap:6px}
.dock-item.active{background:rgba(var(--accent-rgb),.24);color:var(--fg)}
.toast{position:fixed;bottom:calc(env(safe-area-inset-bottom,10px) + 74px);left:50%;transform:translateX(-50%);background:var(--glass-elev);backdrop-filter:blur(24px);border:1px solid var(--rim-top);color:var(--fg);padding:8px 16px;border-radius:99px;font-size:12.5px;font-weight:650;opacity:0;pointer-events:none;transition:.2s;z-index:130;white-space:nowrap}
.toast.show{opacity:1}
</style>
</head>
<body>

<div id="wall-layer" class="wall-layer wall-0"></div>
<div class="wall-dimmer"></div>

<!-- LOCK SCREEN -->
<div id="login-view" class="lock-screen" style="display:none">
  <div class="lock-clock" id="l-clk">00:00</div>
  <div class="lock-date" id="l-dt">Smooth Local</div>
  <div class="island" style="width:100%;max-width:390px;padding:22px 18px">
    <div class="sticker-frame"><img id="lock-st" src="/sticker-dog.png" alt=""></div>
    <div style="font-size:17px;font-weight:750;margin-bottom:4px">Smooth Device</div>
    <div style="font-size:12px;color:var(--muted);margin-bottom:12px">Локальное подключение к контроллеру</div>
    <div id="default-hint" class="hint-box">Первый вход: логин <b>monster</b> / пароль <b>monster123</b></div>
    <div id="phys-box" class="hint-box" style="border-color:#38bdf8">
      🔓 <b>Физический сброс активен (5 касаний)!</b>
      <button type="button" class="btn-accent" style="margin-top:7px;padding:9px" onclick="doPhysicalReset()">Задать как новый логин и пароль</button>
    </div>
    <form onsubmit="doLogin(event)">
      <div class="field"><label class="lbl">Логин</label><input id="in-login" class="inp" placeholder="monster" required></div>
      <div class="field"><label class="lbl">Пароль</label><input id="in-pass" type="password" class="inp" placeholder="••••••••" required><button type="button" class="eye" onclick="toggleEye('in-pass')">👁</button></div>
      <label class="chk-row" style="margin:4px 2px 13px"><input type="checkbox" id="chk-rem" checked><span>Запомнить на устройстве</span></label>
      <button type="submit" class="btn-accent">Войти</button>
      <div id="login-err" class="err-banner"></div>
    </form>
  </div>
</div>

<!-- MAIN SHELL -->
<div id="main-app" style="display:none">
  <div class="the-pill">
    <div style="display:flex;align-items:center;gap:8px">
      <img id="hdr-st" src="/sticker-dog.png" style="width:26px;height:26px;border-radius:8px;object-fit:cover">
      <span id="hdr-name">Тимофей</span>
    </div>
    <div style="display:flex;align-items:center;gap:7px;cursor:pointer" onclick="openTab('net')">
      <span class="s-dot" id="w-dot"></span><span id="w-chip">AP Режим</span>
    </div>
  </div>

  <div class="setup-banner" id="setup-banner">
    <div style="font-size:12px"><b>Подключить к домашнему Wi-Fi?</b><br><span style="color:var(--muted)">Заработает ваш хаб Smooth на GitHub Pages</span></div>
    <button class="btn-soft active" onclick="openTab('net');scanWifi()">Настроить</button>
  </div>

  <!-- TAB 1: СВЕТ -->
  <div id="view-light" class="tab-view active">
    <section class="island">
      <div class="orb-stage">
        <div class="dual-ring-viz" onclick="togglePower()">
          <div class="ring-halo" id="orb-halo"></div>
          <svg viewBox="0 0 128 128" width="124" height="124">
            <circle cx="64" cy="64" r="52" fill="none" stroke="rgba(255,255,255,0.08)" stroke-width="11"/>
            <circle id="viz-top" cx="64" cy="64" r="52" fill="none" stroke="#9b87f5" stroke-width="11"/>
            <circle cx="64" cy="64" r="32" fill="none" stroke="rgba(255,255,255,0.08)" stroke-width="10"/>
            <circle id="viz-bot" cx="64" cy="64" r="32" fill="none" stroke="#34d399" stroke-width="10"/>
            <circle id="viz-core" cx="64" cy="64" r="11" fill="#fff"/>
          </svg>
        </div>
        <div style="flex:1">
          <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:8px">
            <b style="font-size:15px">Ambient Light</b>
            <button class="btn-soft" id="btn-pwr" onclick="togglePower()">Выкл</button>
          </div>
          <div class="bento2">
            <div class="metric"><div class="metric-l">Температура</div><div class="metric-v" id="t-temp">-- °C</div></div>
            <div class="metric"><div class="metric-l">Ток схемы</div><div class="metric-v" id="t-ma">-- мА</div></div>
            <div class="metric"><div class="metric-l">Запас 18650</div><div class="metric-v" id="t-hrs">~-- ч</div></div>
            <div class="metric"><div class="metric-l">Касаний</div><div class="metric-v" id="t-tch">0</div></div>
          </div>
        </div>
      </div>
      <div style="margin-top:12px">
        <div class="smooth-slider" id="sl-bri"><span>☀️</span><div class="ss-track"><div class="ss-fill" id="fill-bri"></div><div class="ss-thumb" id="th-bri"></div></div><span class="ss-val" id="val-bri">67%</span></div>
        <div class="smooth-slider" id="sl-spd"><span>〰️</span><div class="ss-track"><div class="ss-fill" id="fill-spd"></div><div class="ss-thumb" id="th-spd"></div></div><span class="ss-val" id="val-spd">50%</span></div>
      </div>
    </section>

    <section class="island">
      <div class="sec-row"><span class="sec-title">Световые сцены</span><span id="fx-name" style="font-size:12px;color:var(--accent);font-weight:700">Breathe</span></div>
      <div class="fx-grid" id="fx-grid"></div>
    </section>

    <section class="island">
      <div class="sec-row"><span class="sec-title">Палитра, 16-LED Студия & Таймер</span></div>
      <div class="swatches" id="swatches"></div>
      <div style="display:flex;gap:8px;flex-wrap:wrap">
        <label class="cp-pill"><input type="color" id="cp-top" value="#39ff14" oninput="onColorPick()"><span>Верх / Кисть</span></label>
        <label class="cp-pill" id="wrap-bot" style="display:none"><input type="color" id="cp-bot" value="#10b981" oninput="onColorPick()"><span>Нижняя зона</span></label>
      </div>
      <label class="chk-row"><input type="checkbox" id="chk-split" onchange="onColorPick()"><span>Раздельный двухзонный цвет</span></label>

      <div class="studio-2rings">
        <div class="ring-editor"><div style="font-size:10px;color:var(--muted)">ВЕРХ (1–8)</div><svg viewBox="0 0 120 120" width="118" height="118" id="svg-top"></svg><button class="btn-soft" style="width:100%;padding:4px;font-size:11px" onclick="fillRing(0)">Залить</button></div>
        <div class="ring-editor"><div style="font-size:10px;color:var(--muted)">НИЗ (9–16)</div><svg viewBox="0 0 120 120" width="118" height="118" id="svg-bot"></svg><button class="btn-soft" style="width:100%;padding:4px;font-size:11px" onclick="fillRing(1)">Залить</button></div>
      </div>

      <div style="display:flex;gap:6px;margin-top:12px" id="tmr-row">
        <button class="btn-soft active" style="flex:1" onclick="setTimer(0)">Выкл</button>
        <button class="btn-soft" style="flex:1" onclick="setTimer(15)">15м</button>
        <button class="btn-soft" style="flex:1" onclick="setTimer(30)">30м</button>
        <button class="btn-soft" style="flex:1" onclick="setTimer(60)">1ч</button>
        <button class="btn-soft" style="flex:1" onclick="setTimer(120)">2ч</button>
      </div>
    </section>
  </div>

  <!-- TAB 2: WI-FI & СИСТЕМА -->
  <div id="view-net" class="tab-view">
    <section class="island">
      <div class="sec-row"><span class="sec-title">Подключение и Облачный Хаб</span><b id="net-mode" style="font-size:12px;color:var(--accent)">AP</b></div>
      <div class="bento2" style="margin-bottom:10px">
        <div class="metric"><div class="metric-l">Домашний Wi-Fi</div><div class="metric-v" id="m-ssid">Не подкл.</div></div>
        <div class="metric"><div class="metric-l">IP адрес</div><div class="metric-v" id="m-ip">192.168.4.1</div></div>
        <div class="metric"><div class="metric-l">Сигнал роутера</div><div class="metric-v" id="m-rssi">--</div></div>
        <div class="metric"><div class="metric-l">Облако Smooth</div><div class="metric-v" id="m-mqtt">Ожидание</div></div>
      </div>
      <button class="btn-soft active" style="width:100%" onclick="window.open('https://kykichit.github.io/monster-lamp/','_blank')">🌐 Открыть Smooth Hub на GitHub Pages →</button>
    </section>

    <section class="island">
      <div class="sec-row"><span class="sec-title">Сканер Wi-Fi (2.4 ГГц)</span><button class="btn-soft" style="padding:5px 10px;font-size:11.5px" id="btn-scan" onclick="scanWifi()">🔍 Найти сети</button></div>
      <div id="net-list" class="net-list"><div style="font-size:12px;color:var(--muted);text-align:center;padding:10px">Нажмите «Найти сети»</div></div>
      <div class="field"><input class="inp" id="w-ssid" style="padding-right:12px" placeholder="Имя Wi-Fi сети (SSID)"></div>
      <div class="field"><input class="inp" id="w-pass" type="password" placeholder="Пароль от Wi-Fi"><button type="button" class="eye" onclick="toggleEye('w-pass')">👁</button></div>
      <button class="btn-accent" id="btn-w-conn" onclick="connectWifi()">Проверить и подключить</button>
      <div id="w-box" class="status-box"></div>
    </section>

    <section class="island">
      <div class="sec-row"><span class="sec-title">Запомненные сети (до 3 роутеров) & OTA</span></div>
      <div id="saved-nets"></div>
      <label class="chk-row"><input type="checkbox" id="chk-autoap" checked onchange="saveSys()"><span>Авто-скрывать точку настройки через 3 мин в домашнем Wi-Fi (5 касаний сенсора включают её снова)</span></label>
      <label class="chk-row"><input type="checkbox" id="chk-cloud" checked onchange="saveSys()"><span>Синхронизация с облачным хабом GitHub Pages</span></label>
      <label class="chk-row"><input type="checkbox" id="chk-ka" checked onchange="saveSys()"><span>Импульс Keep-Alive для Power Bank</span></label>
      <div class="smooth-slider" id="sl-ma" style="margin-top:10px"><span>🔋</span><div class="ss-track"><div class="ss-fill" id="fill-ma"></div><div class="ss-thumb" id="th-ma"></div></div><span class="ss-val" id="val-ma">500мА</span></div>
      <input type="file" id="ota-file" accept=".bin" class="inp" style="margin:10px 0 7px;padding:9px;font-size:12px">
      <div style="display:flex;gap:7px">
        <button class="btn-soft" style="flex:1" id="ota-btn" onclick="uploadOta()">Обновить (.bin)</button>
        <button class="btn-soft" style="color:#fca5a5" onclick="forgetAllWifi()">Сброс Wi-Fi</button>
      </div>
    </section>
  </div>

  <!-- TAB 3: ПРОФИЛЬ, СТИКЕРЫ/GIF, ОБОИ И ПАРОЛЬ -->
  <div id="view-prof" class="tab-view">
    <section class="island">
      <div class="sec-row"><span class="sec-title">Стикер / GIF и Обои Smooth</span><b id="prof-tag" style="font-size:12px;color:var(--accent)">@monster</b></div>
      <div style="display:flex;gap:7px;margin-bottom:10px">
        <label class="btn-soft" style="flex:1;text-align:center">📁 Свой стикер / GIF<input type="file" accept="image/*,.gif" style="display:none" onchange="uploadLocalSticker(event)"></label>
        <label class="btn-soft" style="flex:1;text-align:center">🖼️ Свои обои / GIF<input type="file" accept="image/*,.gif" style="display:none" onchange="uploadLocalWall(event)"></label>
      </div>
      <div class="wall-grid">
        <div class="wall-thumb wall-0" onclick="setWall(0,'#9b87f5')">Indigo</div>
        <div class="wall-thumb wall-1" onclick="setWall(1,'#2dd4bf')">Northern</div>
        <div class="wall-thumb wall-2" onclick="setWall(2,'#e879f9')">Velvet</div>
        <div class="wall-thumb wall-3" onclick="setWall(3,'#38bdf8')">Ocean</div>
      </div>
      <div class="field"><label class="lbl">Ваше имя</label><input id="prof-name" class="inp" style="padding-right:12px" placeholder="Тимофей"></div>
      <button class="btn-soft active" style="width:100%" onclick="saveAppearance()">Сохранить имя</button>
    </section>

    <section class="island">
      <div class="sec-row"><span class="sec-title">Смена логина и пароля (единый с GitHub)</span></div>
      <div class="field"><label class="lbl">Текущий пароль</label><input id="sec-old" type="password" class="inp"><button type="button" class="eye" onclick="toggleEye('sec-old')">👁</button></div>
      <div class="field"><label class="lbl">Новый логин</label><input id="sec-login" class="inp" style="padding-right:12px"></div>
      <div class="field"><label class="lbl">Новый пароль (от 4 симв.)</label><input id="sec-pass" type="password" class="inp"><button type="button" class="eye" onclick="toggleEye('sec-pass')">👁</button></div>
      <button class="btn-accent" onclick="changeCredentials()">Сохранить новый логин и пароль</button>
      <button class="btn-soft" style="width:100%;margin-top:9px;color:#fca5a5" onclick="logout()">Выйти из аккаунта</button>
    </section>
  </div>

  <nav class="smooth-dock">
    <button class="dock-item active" id="dock-light" onclick="openTab('light')">💡 Свет</button>
    <button class="dock-item" id="dock-net" onclick="openTab('net')">📶 Wi-Fi</button>
    <button class="dock-item" id="dock-prof" onclick="openTab('prof')">✨ Профиль</button>
  </nav>
</div>

<div class="toast" id="toast">Готово</div>

<script>
function sha256(str){
  const bytes=new TextEncoder().encode(str);
  const K=[0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2];
  let H=[0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19];
  const bitLen=bytes.length*8,padLen=((bytes.length+9+63)>>6)<<6,buf=new Uint8Array(padLen);buf.set(bytes);buf[bytes.length]=0x80;
  const dv=new DataView(buf.buffer);dv.setUint32(padLen-4,bitLen>>>0,false);dv.setUint32(padLen-8,Math.floor(bitLen/4294967296),false);
  const W=new Int32Array(64),rotr=(x,n)=>(x>>>n)|(x<<(32-n));
  for(let off=0;off<padLen;off+=64){
    for(let i=0;i<16;i++)W[i]=dv.getInt32(off+i*4,false);
    for(let i=16;i<64;i++)W[i]=(W[i-16]+(rotr(W[i-15],7)^rotr(W[i-15],18)^(W[i-15]>>>3))+W[i-7]+(rotr(W[i-2],17)^rotr(W[i-2],19)^(W[i-2]>>>10)))|0;
    let[a,b,c,d,e,f,g,h]=H;
    for(let i=0;i<64;i++){
      const t1=(h+(rotr(e,6)^rotr(e,11)^rotr(e,25))+((e&f)^(~e&g))+K[i]+W[i])|0;
      const t2=((rotr(a,2)^rotr(a,13)^rotr(a,22))+((a&b)^(a&c)^(b&c)))|0;
      h=g;g=f;f=e;e=(d+t1)|0;d=c;c=b;b=a;a=(t1+t2)|0;
    }
    H=[(H[0]+a)|0,(H[1]+b)|0,(H[2]+c)|0,(H[3]+d)|0,(H[4]+e)|0,(H[5]+f)|0,(H[6]+g)|0,(H[7]+h)|0];
  }
  return H.map(v=>(v>>>0).toString(16).padStart(8,'0')).join('');
}
function makeAuthHash(l,p){return sha256('MonsterAuth-v3:'+l.trim().toLowerCase()+':'+p);}

const EFFECTS=[{id:0,name:'Static',col:'#34d399'},{id:1,name:'Breathe',col:'#4ade80'},{id:2,name:'Flow',col:'#38bdf8'},{id:3,name:'Storm',col:'#e0f2fe'},{id:4,name:'Ember',col:'#fb923c'},{id:5,name:'Prism',col:'#c084fc'},{id:6,name:'Pulse',col:'#f43f5e'},{id:7,name:'Night 1900K',col:'#f59e0b'},{id:8,name:'Aurora',col:'#2dd4bf'},{id:9,name:'Studio 16',col:'#a78bfa'}];
const SWATCHES=['#9b87f5','#34d399','#38bdf8','#f472b6','#fb923c','#facc15','#39ff14','#ffffff'];

let session={login:'',hash64:'',tok:''}, pollId=null, sendTimer=null;
let state={on:true,fx:1,bri:170,spd:128,top:'#39ff14',bot:'#10b981',split:false,tmr:0,maxMa:500,ka:true,autoAp:true,cloud:true,pname:'Тимофей',pix:Array(16).fill('39ff14').join(',')};

function toast(m){const el=document.getElementById('toast');el.textContent=m;el.classList.add('show');setTimeout(()=>el.classList.remove('show'),1850);}
function toggleEye(id){const el=document.getElementById(id);el.type=(el.type==='password')?'text':'password';}
function openTab(t){['light','net','prof'].forEach(id=>{document.getElementById('view-'+id).className=(id===t)?'tab-view active':'tab-view';document.getElementById('dock-'+id).className=(id===t)?'dock-item active':'dock-item';});}
function apiFetch(url,opts={}){opts.headers=Object.assign({'X-Monster-Token':session.tok},opts.headers||{});return fetch(url,opts);}

function setWall(idx, hex){
  const l=document.getElementById('wall-layer'); l.style.backgroundImage=''; l.className='wall-layer wall-'+idx;
  const n=parseInt(hex.slice(1),16);
  document.documentElement.style.setProperty('--accent',hex);
  document.documentElement.style.setProperty('--accent-rgb',`${(n>>16)&255},${(n>>8)&255},${n&255}`);
}
function uploadLocalSticker(e){
  const f=e.target.files[0]; if(!f)return;
  const r=new FileReader(); r.onload=()=>{document.getElementById('hdr-st').src=r.result;document.getElementById('lock-st').src=r.result;try{localStorage.setItem('sm_loc_st',r.result);}catch(err){}toast('Стикер обновлён!');}; r.readAsDataURL(f);
}
function uploadLocalWall(e){
  const f=e.target.files[0]; if(!f)return;
  const r=new FileReader(); r.onload=()=>{const l=document.getElementById('wall-layer');l.className='wall-layer';l.style.backgroundImage=`url("${r.result}")`;toast('Обои установлены!');}; r.readAsDataURL(f);
}

function bindSlider(id,minV,maxV,cb){
  const el=document.getElementById(id); let drag=false;
  const calc=x=>{const r=el.querySelector('.ss-track').getBoundingClientRect();return Math.round(minV+Math.max(0,Math.min(1,(x-r.left)/r.width))*(maxV-minV));};
  el.addEventListener('pointerdown',e=>{drag=true;el.setPointerCapture(e.pointerId);cb(calc(e.clientX));});
  el.addEventListener('pointermove',e=>{if(drag)cb(calc(e.clientX));});
  el.addEventListener('pointerup',()=>drag=false); el.addEventListener('pointercancel',()=>drag=false);
}
function setSl(p,pct,lbl){document.getElementById('fill-'+p).style.width=pct+'%';document.getElementById('th-'+p).style.left=pct+'%';document.getElementById('val-'+p).textContent=lbl;}

async function init(){
  const d=new Date(); document.getElementById('l-clk').textContent=`${String(d.getHours()).padStart(2,'0')}:${String(d.getMinutes()).padStart(2,'0')}`;
  const stSaved=localStorage.getItem('sm_loc_st'); if(stSaved){document.getElementById('hdr-st').src=stSaved;document.getElementById('lock-st').src=stSaved;}
  document.getElementById('fx-grid').innerHTML=EFFECTS.map(e=>`<button class="fx-tile" id="fx-${e.id}" onclick="selectFx(${e.id})"><span class="fx-dot" style="background:${e.col};box-shadow:0 0 8px ${e.col}"></span><span style="font-size:13px;font-weight:700">${e.name}</span></button>`).join('');
  document.getElementById('swatches').innerHTML=SWATCHES.map(c=>`<div class="sw" style="background:${c}" onclick="document.getElementById('cp-top').value='${c}';if(!state.split)document.getElementById('cp-bot').value='${c}';if(![0,2,6,9].includes(state.fx))state.fx=0;onColorPick()"></div>`).join('');
  buildStudio();
  bindSlider('sl-bri',2,255,v=>{state.bri=v;const p=Math.round(v*100/255);setSl('bri',p,p+'%');queueSet({bri:v});});
  bindSlider('sl-spd',0,255,v=>{state.spd=v;const p=Math.round(v*100/255);setSl('spd',p,p+'%');queueSet({spd:v});});
  bindSlider('sl-ma',150,900,v=>{state.maxMa=Math.round(v/25)*25;setSl('ma',Math.round((state.maxMa-150)*100/750),state.maxMa+'мА');queueSet({maxMa:state.maxMa});});
  requestAnimationFrame(animViz);

  try{
    const s=JSON.parse(localStorage.getItem('ml3_session')||'null');
    if(s && s.hash64 && s.hash64.length===64){
      session={login:s.login,hash64:s.hash64,tok:s.hash64.substring(24,48)};
      const r=await apiFetch('/api/state');
      if(r.ok){enterApp(await r.json());return;}
    }
  }catch(e){}
  showLogin();
}

async function showLogin(err=''){
  if(pollId){clearInterval(pollId);pollId=null;}
  document.getElementById('main-app').style.display='none';
  document.getElementById('login-view').style.display='flex';
  const eEl=document.getElementById('login-err');
  if(err){eEl.textContent=err;eEl.style.display='block';}else eEl.style.display='none';
  try{const r=await fetch('/api/auth/info');const inf=await r.json();document.getElementById('default-hint').style.display=inf.isDefault?'block':'none';document.getElementById('phys-box').style.display=inf.physReset?'block':'none';}catch(e){}
}
async function doLogin(e){
  e.preventDefault();
  const l=document.getElementById('in-login').value.trim().toLowerCase(), p=document.getElementById('in-pass').value, h64=makeAuthHash(l,p);
  session={login:l,hash64:h64,tok:h64.substring(24,48)};
  const r=await apiFetch('/api/auth/login',{method:'POST'});
  if(!r.ok){showLogin('Неверный логин или пароль');return;}
  if(document.getElementById('chk-rem').checked) localStorage.setItem('ml3_session',JSON.stringify({login:l,hash64:h64}));
  enterApp(await r.json());
}
async function doPhysicalReset(){
  const l=document.getElementById('in-login').value.trim().toLowerCase(), p=document.getElementById('in-pass').value;
  if(l.length<2||p.length<4){toast('Логин от 2 симв., пароль от 4 симв.');return;}
  const h64=makeAuthHash(l,p);
  const r=await fetch(`/api/auth/change?new_login=${encodeURIComponent(l)}&new_hash=${h64}`,{method:'POST'});
  if(r.ok){localStorage.setItem('ml3_session',JSON.stringify({login:l,hash64:h64}));session={login:l,hash64:h64,tok:h64.substring(24,48)};const sr=await apiFetch('/api/state');if(sr.ok)enterApp(await sr.json());}
}
function enterApp(d){
  document.getElementById('login-view').style.display='none'; document.getElementById('main-app').style.display='block';
  document.getElementById('sec-login').value=session.login;
  applyState(d);
  if(pollId)clearInterval(pollId);
  pollId=setInterval(async()=>{if(sendTimer)return;try{const r=await apiFetch('/api/state');if(r.status===401){localStorage.removeItem('ml3_session');showLogin();return;}if(r.ok)applyState(await r.json());}catch(e){}},2000);
}
function logout(){localStorage.removeItem('ml3_session');showLogin();}

function applyState(d){
  state=Object.assign(state,d);
  document.getElementById('hdr-name').textContent=state.pname||'Тимофей';
  if(document.activeElement!==document.getElementById('prof-name'))document.getElementById('prof-name').value=state.pname||'';
  if(d.login)document.getElementById('prof-tag').textContent='@'+d.login;
  document.getElementById('btn-pwr').textContent=state.on?'Выкл':'Вкл';
  const bp=Math.round(state.bri*100/255),sp=Math.round(state.spd*100/255);
  setSl('bri',bp,bp+'%'); setSl('spd',sp,sp+'%'); setSl('ma',Math.round((state.maxMa-150)*100/750),state.maxMa+'мА');
  EFFECTS.forEach(e=>{const c=document.getElementById('fx-'+e.id);if(c)c.className=(e.id===state.fx)?'fx-tile active':'fx-tile';});
  document.getElementById('fx-name').textContent=(EFFECTS[state.fx]||EFFECTS[0]).name;
  document.getElementById('cp-top').value=state.top; document.getElementById('cp-bot').value=state.bot;
  document.getElementById('chk-split').checked=!!state.split; document.getElementById('wrap-bot').style.display=state.split?'flex':'none';
  const totMa=(d.ledMa||18)+68;
  document.getElementById('t-ma').textContent=totMa+' мА';
  document.getElementById('t-hrs').textContent='~'+(1985/Math.max(35,totMa)).toFixed(1)+' ч';
  document.getElementById('t-tch').textContent=(d.touches||0)+' раз';
  if(d.tempC!==undefined)document.getElementById('t-temp').textContent=d.tempC.toFixed(1)+' °C';
  const vals=[0,15,30,60,120];
  document.querySelectorAll('#tmr-row .btn-soft').forEach((b,i)=>b.className=(vals[i]===state.tmr)?'btn-soft active':'btn-soft');
  if(d.staOk){document.getElementById('w-dot').className='s-dot';document.getElementById('w-chip').textContent=d.staSsid;document.getElementById('setup-banner').classList.remove('show');}
  else{document.getElementById('w-dot').className='s-dot warn';document.getElementById('w-chip').textContent='Setup AP';if((d.savedCount||0)===0)document.getElementById('setup-banner').classList.add('show');}
  document.getElementById('m-ssid').textContent=d.staOk?d.staSsid:'Не подкл.';
  document.getElementById('m-ip').textContent=d.staOk?d.staIp:'192.168.4.1';
  document.getElementById('m-rssi').textContent=d.staOk?(d.rssi+' дБм'):'Локально';
  document.getElementById('m-mqtt').textContent=d.mqttOk?'ONLINE 🟢':'Офлайн';
  document.getElementById('chk-autoap').checked=!!state.autoAp; document.getElementById('chk-cloud').checked=!!state.cloud; document.getElementById('chk-ka').checked=!!state.ka;
  updateStudio();
  if(d.savedNets){
    const v=d.savedNets.map((s,i)=>({s,i})).filter(x=>x.s);
    document.getElementById('saved-nets').innerHTML=v.map(x=>`<div class="saved-slot"><span><b>${x.s}</b>${x.s===d.staSsid?'<span class="net-tag">Активна</span>':''}</span><button class="btn-soft" style="padding:3px 8px;font-size:11px;color:#fca5a5" onclick="forgetSlot(${x.i})">Удалить</button></div>`).join('');
  }
}

function queueSet(p){if(sendTimer)clearTimeout(sendTimer);sendTimer=setTimeout(async()=>{const qs=new URLSearchParams(p).toString();sendTimer=null;try{const r=await apiFetch('/api/set?'+qs,{method:'POST'});if(r.ok)applyState(await r.json());}catch(e){}},50);}
function togglePower(){state.on=!state.on;queueSet({on:state.on?1:0});}
function selectFx(id){state.fx=id;state.on=true;queueSet({on:1,fx:id});}
function onColorPick(){state.top=document.getElementById('cp-top').value;state.bot=document.getElementById('cp-bot').value;state.split=document.getElementById('chk-split').checked;document.getElementById('wrap-bot').style.display=state.split?'flex':'none';queueSet({top:state.top.slice(1),bot:state.bot.slice(1),split:state.split?1:0,fx:state.fx});}
function setTimer(m){state.tmr=m;queueSet({tmr:m});toast(m?`Таймер: ${m} мин`:'Таймер выкл');}
function saveSys(){queueSet({autoAp:document.getElementById('chk-autoap').checked?1:0,cloud:document.getElementById('chk-cloud').checked?1:0,ka:document.getElementById('chk-ka').checked?1:0});toast('Сохранено');}
function saveAppearance(){const nm=document.getElementById('prof-name').value.trim()||'Тимофей';queueSet({pname:nm});toast('Имя сохранено');}

function buildStudio(){
  ['top','bot'].forEach((w,rIdx)=>{
    let h='<circle cx="60" cy="60" r="40" fill="none" stroke="rgba(255,255,255,0.07)" stroke-width="10"/>';
    for(let i=0;i<8;i++){const a=(i/8)*Math.PI*2-Math.PI/2,cx=(60+40*Math.cos(a)).toFixed(1),cy=(60+40*Math.sin(a)).toFixed(1),idx=rIdx*8+i;h+=`<circle class="led-dot" id="nd-${idx}" cx="${cx}" cy="${cy}" r="10" fill="#39ff14" onclick="paintNode(${idx})"/>`;}
    document.getElementById('svg-'+w).innerHTML=h;
  });
}
function updateStudio(){const a=(state.pix||'').split(',');for(let i=0;i<16;i++){const el=document.getElementById('nd-'+i);if(el&&a[i])el.setAttribute('fill','#'+a[i]);}}
function paintNode(idx){const hex=document.getElementById('cp-top').value.slice(1),a=(state.pix||'').split(',');while(a.length<16)a.push('39ff14');a[idx]=hex;state.pix=a.join(',');state.fx=9;updateStudio();queueSet({fx:9,pix:idx+':'+hex});}
function fillRing(rIdx){const hex=document.getElementById('cp-top').value.slice(1),a=(state.pix||'').split(',');while(a.length<16)a.push('39ff14');for(let i=0;i<8;i++)a[rIdx*8+i]=hex;state.pix=a.join(',');state.fx=9;updateStudio();queueSet({fx:9,pixfill:rIdx+':'+hex});}

async function changeCredentials(){
  const oldP=document.getElementById('sec-old').value,newL=document.getElementById('sec-login').value.trim().toLowerCase(),newP=document.getElementById('sec-pass').value;
  if(makeAuthHash(session.login,oldP)!==session.hash64){toast('❌ Неверный текущий пароль');return;}
  if(newL.length<2||newP.length<4){toast('Логин от 2 симв., пароль от 4 симв.');return;}
  const nh=makeAuthHash(newL,newP), nm=document.getElementById('prof-name').value.trim()||state.pname;
  const r=await apiFetch('/api/auth/change?'+new URLSearchParams({new_login:newL,new_hash:nh,pname:nm}).toString(),{method:'POST'});
  if(r.ok){session={login:newL,hash64:nh,tok:nh.substring(24,48)};localStorage.setItem('ml3_session',JSON.stringify({login:newL,hash64:nh}));document.getElementById('sec-old').value='';document.getElementById('sec-pass').value='';toast('🔐 Логин и пароль обновлены!');}
}

async function scanWifi(){
  const btn=document.getElementById('btn-scan'),list=document.getElementById('net-list');btn.textContent='⏳...';
  list.innerHTML='<div style="font-size:12px;text-align:center;padding:10px">Поиск сетей 2.4 ГГц...</div>';
  for(let k=0;k<10;k++){
    try{const r=await apiFetch('/api/wifi/scan');const d=await r.json();if(!d.scanning&&d.nets){btn.textContent='🔍 Найти сети';list.innerHTML=d.nets.length?d.nets.map(n=>`<div class="net-item" onclick="document.getElementById('w-ssid').value='${n.ssid.replace(/'/g,"\\'")}';document.getElementById('w-pass').focus()"><span style="font-size:13px;font-weight:700">${n.enc?'🔒':'🔓'} ${n.ssid}${n.active?'<span class="net-tag">Подкл.</span>':''}</span><span style="font-size:11px;color:var(--muted)">${n.rssi} dBm</span></div>`).join(''):'<div style="font-size:12px;text-align:center;padding:10px">Сети 2.4 ГГц не найдены</div>';return;}}catch(e){}
    await new Promise(r=>setTimeout(r,900));
  }
  btn.textContent='🔍 Найти сети';
}
async function connectWifi(){
  const s=document.getElementById('w-ssid').value.trim(),p=document.getElementById('w-pass').value;if(!s)return;
  const box=document.getElementById('w-box'),btn=document.getElementById('btn-w-conn');box.style.display='block';box.className='status-box';box.innerHTML=`⏳ Подключаем к <b>${s}</b>...`;btn.disabled=true;
  try{await apiFetch('/api/wifi/connect?ssid='+encodeURIComponent(s)+'&pass='+encodeURIComponent(p),{method:'POST'});}catch(e){}
  for(let i=0;i<12;i++){
    await new Promise(r=>setTimeout(r,1200));
    try{const r=await apiFetch('/api/wifi/status');const d=await r.json();if(d.state==='connected'){btn.disabled=false;box.innerHTML=`✅ Подключено к <b>${d.ssid}</b>! IP: <a href="http://${d.ip}" style="color:#fff">http://${d.ip}</a>`;return;}if(d.state==='failed'){btn.disabled=false;box.className='status-box err';box.innerHTML='❌ Проверьте пароль (и диапазон 2.4 ГГц).';return;}}catch(e){}
  }
  btn.disabled=false;
}
async function forgetSlot(i){await apiFetch('/api/wifi/forget?slot='+i,{method:'POST'});toast('Удалено');}
async function forgetAllWifi(){if(!confirm('Сбросить все Wi-Fi сети?'))return;await apiFetch('/api/wifi/forget?all=1',{method:'POST'});toast('Сброшено');}
async function uploadOta(){const f=document.getElementById('ota-file').files[0];if(!f)return;document.getElementById('ota-btn').textContent='Загрузка...';const fd=new FormData();fd.append('update',f);try{const r=await apiFetch('/update?tok='+session.tok,{method:'POST',body:fd});if(r.ok){toast('Готово!');setTimeout(()=>location.reload(),5000);}}catch(e){setTimeout(()=>location.reload(),5000);}}

function animViz(ts){
  const rt=document.getElementById('viz-top'),rb=document.getElementById('viz-bot'),halo=document.getElementById('orb-halo'),core=document.getElementById('viz-core');
  if(!state.on){rt.setAttribute('stroke','rgba(255,255,255,0.12)');rb.setAttribute('stroke','rgba(255,255,255,0.1)');core.setAttribute('fill-opacity','0.15');halo.style.opacity='0';}
  else{
    const t=ts*0.001*(0.4+state.spd/110),bOp=0.3+(state.bri/255)*0.7;
    let cT=state.top,cB=state.split?state.bot:state.top,op=bOp;
    if(state.fx===1){cT='#4ade80';cB='#10b981';op=bOp*(0.45+0.55*(0.5+0.5*Math.sin(t*2)));}
    else if(state.fx===4){cT='#fb923c';cB='#ef4444';}
    else if(state.fx===5){const h=(ts*0.05)%360;cT=`hsl(${h},95%,60%)`;cB=`hsl(${(h+65)%360},95%,55%)`;}
    else if(state.fx===7){cT='#fbbf24';cB='#d97706';}
    else if(state.fx===8){cT=`hsl(${145+40*Math.sin(t*1.3)},90%,56%)`;cB=`hsl(${195+50*Math.cos(t)},90%,54%)`;}
    rt.setAttribute('stroke',cT);rb.setAttribute('stroke',cB);core.setAttribute('fill',cT);core.setAttribute('fill-opacity',(op*0.9).toFixed(2));
    halo.style.background=`radial-gradient(circle,${cT} 0%,${cB} 55%,transparent 72%)`;halo.style.opacity=(op*0.5).toFixed(2);
  }
  requestAnimationFrame(animViz);
}
window.addEventListener('DOMContentLoaded', init);
</script>
</body>
</html>)rawliteral";
