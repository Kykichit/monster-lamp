#pragma once
#include <Arduino.h>

static const char MONSTER_ICON_SVG[] PROGMEM = R"rawliteral(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 192 192">
<rect width="192" height="192" rx="42" fill="#050805"/>
<rect x="6" y="6" width="180" height="180" rx="36" fill="none" stroke="#39ff14" stroke-width="4" stroke-opacity="0.45"/>
<path d="M42 38 C52 32,64 36,68 46 C62 84,64 122,60 158 C54 134,52 94,50 56 C45 52,40 46,42 38 Z" fill="#39ff14"/>
<path d="M82 32 C94 26,108 32,110 44 C104 88,104 130,98 166 C92 136,90 92,88 50 C83 46,79 40,82 32 Z" fill="#39ff14"/>
<path d="M124 38 C136 32,148 38,150 48 C144 86,142 122,136 156 C131 128,130 92,129 55 C125 50,121 45,124 38 Z" fill="#39ff14"/>
</svg>)rawliteral";

static const char MONSTER_MANIFEST_JSON[] PROGMEM = R"rawliteral({
  "name": "Monster Lamp v3",
  "short_name": "Monster",
  "start_url": "/",
  "display": "standalone",
  "background_color": "#040604",
  "theme_color": "#040604",
  "orientation": "portrait",
  "icons": [{"src": "/icon.svg", "sizes": "192x192 512x512", "type": "image/svg+xml", "purpose": "any maskable"}]
})rawliteral";

// Локальный интерфейс Monster Lamp v3.0 (с Nano-Banana 3D банкой из PROGMEM, входом по логпассу, профилем и Wi-Fi сканером)
static const char MONSTER_INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="theme-color" content="#040604">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Monster">
<link rel="manifest" href="/manifest.json">
<link rel="icon" type="image/svg+xml" href="/icon.svg">
<link rel="apple-touch-icon" href="/icon.svg">
<title>MONSTER LAMP v3</title>
<style>
:root{
  --bg:#040604;--surface:rgba(15,21,15,0.82);--surface2:rgba(255,255,255,0.045);
  --border:rgba(255,255,255,0.09);--accent:#39ff14;--accent-rgb:57,255,20;
  --text:#f3faf3;--muted:#849b84;--danger:#ff4757;--amber:#ffa502;
}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;margin:0;padding:0}
html,body{background:var(--bg);color:var(--text);min-height:100vh;overflow-x:hidden}
body{
  font-family:-apple-system,BlinkMacSystemFont,'SF Pro Display','Segoe UI',Roboto,sans-serif;
  background:radial-gradient(ellipse 90% 42% at 50% -8%,rgba(var(--accent-rgb),.18),transparent 65%),var(--bg);
  max-width:460px;margin:0 auto;
  padding:calc(env(safe-area-inset-top,10px) + 6px) 15px calc(env(safe-area-inset-bottom,14px) + 92px);
}
.auth-screen{min-height:86vh;display:flex;flex-direction:column;justify-content:center;animation:fadeUp .28s ease}
@keyframes fadeUp{from{opacity:0;transform:translateY(10px)}to{opacity:1;transform:none}}
.auth-card{
  background:linear-gradient(180deg,rgba(18,26,18,.9),rgba(8,11,8,.96));
  backdrop-filter:blur(22px);border:1px solid rgba(var(--accent-rgb),.25);
  border-radius:28px;padding:22px 18px;box-shadow:0 24px 60px rgba(0,0,0,.85);text-align:center;
}
.auth-can{
  width:112px;height:148px;margin:0 auto 10px;border-radius:18px;overflow:hidden;
  position:relative;background:#000;box-shadow:0 10px 26px rgba(0,0,0,.9),0 0 24px rgba(var(--accent-rgb),.22);
}
.auth-can img{width:100%;height:100%;object-fit:cover;display:block}
.auth-can .tint{position:absolute;inset:0;mix-blend-mode:multiply;background:linear-gradient(180deg,#39ff14,#0ea800)}
.auth-title{font-size:21px;font-weight:900;letter-spacing:1.1px;margin-bottom:4px}
.auth-title span{color:var(--accent)}
.auth-sub{font-size:12px;color:var(--muted);margin-bottom:14px;line-height:1.4}
.hint-box{
  background:rgba(var(--accent-rgb),.1);border:1px solid rgba(var(--accent-rgb),.28);
  border-radius:13px;padding:9px 11px;font-size:11.5px;color:#d6f5d6;margin-bottom:12px;display:none;
}
.field{position:relative;margin-bottom:10px;text-align:left}
.field-lbl{font-size:10.5px;font-weight:800;color:var(--muted);text-transform:uppercase;letter-spacing:.7px;margin:0 0 4px 4px;display:block}
.inp{
  width:100%;padding:13px 40px 13px 14px;border-radius:14px;border:1px solid var(--border);
  background:rgba(0,0,0,.52);color:#fff;font-size:14.5px;font-weight:600;outline:none;
}
.inp:focus{border-color:var(--accent)}
.eye{position:absolute;right:11px;bottom:10px;background:none;border:none;color:var(--muted);font-size:16px;cursor:pointer}
.btn-primary{
  width:100%;padding:14px;border-radius:15px;border:none;
  background:linear-gradient(135deg,var(--accent),#17c900);color:#031203;
  font-size:14.5px;font-weight:900;cursor:pointer;box-shadow:0 8px 22px rgba(var(--accent-rgb),.3);
}
.btn-primary:active{transform:scale(.975)}
.auth-err{margin-top:10px;padding:9px 11px;border-radius:12px;background:rgba(255,71,87,.13);border:1px solid rgba(255,71,87,.35);color:#ff8a93;font-size:12px;display:none}

.top-bar{display:flex;align-items:center;justify-content:space-between;padding:6px 2px 13px}
.user-pill{display:flex;align-items:center;gap:10px;cursor:pointer}
.ava-badge{
  width:38px;height:38px;border-radius:13px;background:rgba(var(--accent-rgb),.18);
  border:1px solid rgba(var(--accent-rgb),.38);display:flex;align-items:center;justify-content:center;font-size:19px;
}
.greet-sub{font-size:10px;color:var(--muted);font-weight:800;text-transform:uppercase;letter-spacing:.7px}
.greet-name{font-size:15px;font-weight:800;color:#fff}
.status-pill{
  display:flex;align-items:center;gap:7px;padding:6px 11px;border-radius:99px;
  background:var(--surface);border:1px solid var(--border);font-size:11px;font-weight:800;color:var(--muted);cursor:pointer;
}
.s-dot{width:8px;height:8px;border-radius:50%;background:var(--accent);box-shadow:0 0 9px var(--accent)}
.s-dot.warn{background:var(--amber);box-shadow:0 0 8px var(--amber)}

.setup-banner{
  background:linear-gradient(135deg,rgba(var(--accent-rgb),.16),rgba(0,180,255,.1));
  border:1px solid rgba(var(--accent-rgb),.35);border-radius:18px;padding:12px 14px;
  margin-bottom:12px;display:none;align-items:center;justify-content:space-between;gap:10px;
}
.setup-banner.show{display:flex}
.setup-banner button{padding:9px 13px;border-radius:12px;border:none;background:var(--accent);color:#031203;font-weight:900;font-size:12px;cursor:pointer}

.glass-card{background:var(--surface);backdrop-filter:blur(16px);border:1px solid var(--border);border-radius:23px;padding:14px;margin-bottom:12px}
.sec-hdr{font-size:11px;font-weight:800;text-transform:uppercase;letter-spacing:.85px;color:var(--muted);margin-bottom:11px;display:flex;justify-content:space-between;align-items:center}
.sec-hdr b{color:var(--accent)}

.hero-stage{display:grid;grid-template-columns:138px 1fr;gap:13px;align-items:center;background:linear-gradient(155deg,rgba(16,25,16,.94),rgba(5,7,5,.98))}
.can-3d-box{width:138px;height:184px;border-radius:19px;overflow:hidden;position:relative;background:#000;cursor:pointer;border:1px solid rgba(255,255,255,.07)}
.can-3d-img{width:100%;height:100%;object-fit:cover;display:block;transition:filter .25s}
.can-3d-tint{position:absolute;inset:0;mix-blend-mode:multiply;pointer-events:none}
.can-3d-bloom{position:absolute;inset:16% 18%;border-radius:50%;pointer-events:none;mix-blend-mode:screen;filter:blur(15px);opacity:.4}
.pwr-toggle{
  width:100%;padding:13px 10px;border-radius:16px;border:1.5px solid rgba(var(--accent-rgb),.65);
  background:rgba(var(--accent-rgb),.18);color:#fff;font-size:13.5px;font-weight:900;cursor:pointer;margin-bottom:9px;
}
.pwr-toggle.off{border-color:var(--border);background:rgba(255,255,255,.03);color:var(--muted)}
.mini-bento{display:grid;grid-template-columns:1fr 1fr;gap:7px}
.bento-tile{background:rgba(0,0,0,.46);border:1px solid var(--border);border-radius:13px;padding:8px 9px}
.bt-lbl{font-size:9.5px;font-weight:700;color:var(--muted);text-transform:uppercase}
.bt-val{font-size:13.5px;font-weight:800;margin-top:2px;font-variant-numeric:tabular-nums}

.touch-pill{
  position:relative;height:50px;border-radius:17px;background:rgba(0,0,0,.52);border:1px solid var(--border);
  overflow:hidden;cursor:pointer;user-select:none;touch-action:none;margin-bottom:9px;
  display:flex;align-items:center;justify-content:space-between;padding:0 15px;
}
.touch-pill:last-child{margin-bottom:0}
.touch-pill-fill{position:absolute;left:0;top:0;bottom:0;width:67%;background:linear-gradient(90deg,rgba(var(--accent-rgb),.16),rgba(var(--accent-rgb),.42));border-right:2px solid var(--accent);pointer-events:none}
.tp-left{position:relative;z-index:2;display:flex;align-items:center;gap:8px;font-size:13px;font-weight:800}
.tp-val{position:relative;z-index:2;font-size:13.5px;font-weight:900;color:var(--accent)}

.fx-bento{display:grid;grid-template-columns:repeat(2,1fr);gap:8px}
.fx-card{background:rgba(0,0,0,.42);border:1px solid var(--border);border-radius:15px;padding:10px 11px;color:var(--text);cursor:pointer;display:flex;align-items:center;gap:9px;text-align:left}
.fx-ico{width:32px;height:32px;border-radius:10px;background:var(--surface2);display:flex;align-items:center;justify-content:center;font-size:16px;flex-shrink:0}
.fx-title{font-size:12.5px;font-weight:800}
.fx-desc{font-size:10px;color:var(--muted)}
.fx-card.active{border-color:var(--accent);background:rgba(var(--accent-rgb),.15)}

.swatch-bar{display:flex;gap:8px;overflow-x:auto;padding-bottom:4px;margin-bottom:10px;scrollbar-width:none}
.sw-dot{width:34px;height:34px;border-radius:11px;flex-shrink:0;cursor:pointer;border:2px solid rgba(255,255,255,.2)}
.cp-grid{display:flex;gap:8px;flex-wrap:wrap}
.cp-pill{flex:1;min-width:125px;display:flex;align-items:center;gap:8px;background:rgba(0,0,0,.45);border:1px solid var(--border);padding:7px 11px;border-radius:13px;font-size:12px;font-weight:700}
input[type=color]{-webkit-appearance:none;border:none;width:28px;height:28px;background:none;cursor:pointer}
input[type=color]::-webkit-color-swatch-wrapper{padding:0}
input[type=color]::-webkit-color-swatch{border:1.5px solid rgba(255,255,255,.35);border-radius:7px}
.seg-row{display:flex;gap:6px}
.seg-btn{flex:1;padding:9px 4px;border-radius:12px;border:1px solid var(--border);background:rgba(0,0,0,.42);color:var(--text);font-size:12px;font-weight:800;cursor:pointer}
.seg-btn.active{border-color:var(--accent);background:rgba(var(--accent-rgb),.18);color:var(--accent)}

.studio-grid{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin:10px 0}
.ring-card{background:rgba(0,0,0,.45);border:1px solid var(--border);border-radius:16px;padding:10px;text-align:center}
.ring-svg{width:130px;height:130px;margin:5px auto 0;display:block}
.led-node{cursor:pointer;stroke:rgba(255,255,255,.2);stroke-width:2}
.preset-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:7px}
.pre-box{display:flex;flex-direction:column;gap:4px}
.btn-ghost{padding:9px 8px;border-radius:12px;border:1px solid var(--border);background:rgba(0,0,0,.42);color:var(--text);font-size:12px;font-weight:800;cursor:pointer}
.btn-ghost.saved{border-color:rgba(var(--accent-rgb),.55);color:var(--accent)}
.btn-mini{padding:5px;border-radius:8px;border:none;background:rgba(255,255,255,.06);color:var(--muted);font-size:10px;font-weight:800;cursor:pointer}
.btn-danger-outline{width:100%;padding:12px;border-radius:14px;border:1px solid rgba(255,71,87,.4);background:rgba(255,71,87,.1);color:#ff7b86;font-size:13px;font-weight:800;cursor:pointer;margin-top:8px}

/* Wi-Fi список */
.net-list{display:flex;flex-direction:column;gap:6px;margin:10px 0;max-height:220px;overflow-y:auto}
.net-item{display:flex;align-items:center;justify-content:space-between;padding:10px 12px;border-radius:13px;background:rgba(0,0,0,.45);border:1px solid var(--border);cursor:pointer}
.net-item:hover{border-color:var(--accent);background:rgba(var(--accent-rgb),.1)}
.net-tag{font-size:10px;padding:2px 6px;border-radius:6px;background:rgba(var(--accent-rgb),.18);color:var(--accent);margin-left:6px}
.status-box{padding:10px 12px;border-radius:13px;font-size:12px;line-height:1.45;margin-top:9px;background:rgba(var(--accent-rgb),.1);border:1px solid rgba(var(--accent-rgb),.3);display:none}
.status-box.err{background:rgba(255,71,87,.13);border-color:rgba(255,71,87,.35);color:#ff9aa2}
.saved-slot{display:flex;justify-content:space-between;align-items:center;padding:8px 11px;border-radius:11px;background:rgba(0,0,0,.42);border:1px solid var(--border);margin-bottom:6px;font-size:12px}

.ava-picker{display:grid;grid-template-columns:repeat(6,1fr);gap:7px;margin-bottom:11px}
.ava-opt{height:44px;border-radius:13px;background:rgba(0,0,0,.45);border:1.5px solid var(--border);font-size:20px;display:flex;align-items:center;justify-content:center;cursor:pointer}
.ava-opt.active{border-color:var(--accent);background:rgba(var(--accent-rgb),.2)}
.skin-picker{display:grid;grid-template-columns:repeat(5,1fr);gap:6px;margin-top:5px}
.skin-opt{padding:7px 3px;border-radius:11px;border:1.5px solid var(--border);background:rgba(0,0,0,.45);color:var(--text);font-size:10px;font-weight:800;text-align:center;cursor:pointer}
.skin-opt.active{border-color:var(--accent);color:var(--accent)}
.chk-line{display:flex;align-items:center;gap:8px;font-size:12px;color:var(--muted);margin-top:9px;cursor:pointer}
.chk-line input{accent-color:var(--accent);width:16px;height:16px}

.tab-view{display:none;animation:fadeUp .18s ease}
.tab-view.active{display:block}
.floating-dock{
  position:fixed;bottom:calc(env(safe-area-inset-bottom,10px) + 8px);left:14px;right:14px;max-width:432px;margin:0 auto;z-index:80;
  background:rgba(12,17,12,.88);backdrop-filter:blur(22px);border:1px solid rgba(255,255,255,.12);
  border-radius:24px;padding:6px;display:grid;grid-template-columns:repeat(4,1fr);gap:4px;box-shadow:0 14px 36px rgba(0,0,0,.8);
}
.dock-tab{background:none;border:none;border-radius:18px;padding:8px 2px;color:var(--muted);font-size:10.5px;font-weight:800;cursor:pointer;display:flex;flex-direction:column;align-items:center;gap:3px}
.dock-tab span:first-child{font-size:18px}
.dock-tab.active{background:rgba(var(--accent-rgb),.16);color:var(--accent)}

.toast{position:fixed;bottom:calc(env(safe-area-inset-bottom,10px) + 84px);left:50%;transform:translateX(-50%);background:rgba(16,32,16,.95);border:1px solid var(--accent);color:#fff;padding:8px 16px;border-radius:99px;font-size:12px;font-weight:800;opacity:0;pointer-events:none;transition:.2s;z-index:120;white-space:nowrap}
.toast.show{opacity:1}
</style>
</head>
<body>

<!-- ==================== ЭКРАН ВХОДА MONSTER ID ==================== -->
<div id="login-view" class="auth-screen" style="display:none">
  <div class="auth-card">
    <div class="auth-can"><img src="/can-hero.jpg" alt="Monster"><div class="tint"></div></div>
    <div class="auth-title"><span>M</span>ONSTER ID</div>
    <div class="auth-sub">Локальный доступ к вашей умной банке</div>

    <div id="default-hint" class="hint-box">
      Первый вход из коробки: логин <b>monster</b> / пароль <b>monster123</b><br>(сразу смените на свои во вкладке «Профиль»!)
    </div>
    <div id="phys-reset-box" class="hint-box" style="border-color:#00d9ff;color:#b8f4ff">
      🔓 <b>Физический сброс активирован (5 касаний банки)!</b><br>Введите ниже желаемый новый логин и пароль:
      <button type="button" class="btn-primary" style="margin-top:8px;padding:10px" onclick="doPhysicalReset()">Задать как новый логин и пароль</button>
    </div>

    <form onsubmit="doLogin(event)">
      <div class="field">
        <label class="field-lbl">Логин</label>
        <input id="in-login" class="inp" autocomplete="username" placeholder="monster" required>
      </div>
      <div class="field">
        <label class="field-lbl">Пароль</label>
        <input id="in-pass" type="password" class="inp" autocomplete="current-password" placeholder="••••••••" required>
        <button type="button" class="eye" onclick="toggleEye('in-pass')">👁</button>
      </div>
      <label class="chk-line" style="margin:6px 2px 14px"><input type="checkbox" id="chk-rem" checked><span>Запомнить вход на этом устройстве</span></label>
      <button type="submit" id="btn-login" class="btn-primary">ВОЙТИ В ПУЛЬТ</button>
      <div id="login-err" class="auth-err"></div>
    </form>
  </div>
</div>

<!-- ==================== ГЛАВНОЕ ПРИЛОЖЕНИЕ ==================== -->
<div id="main-app" style="display:none">
  <header class="top-bar">
    <div class="user-pill" onclick="openTab('prof')">
      <div class="ava-badge" id="hdr-ava">☣️</div>
      <div><div class="greet-sub">Monster Local</div><div class="greet-name" id="hdr-name">Тимофей</div></div>
    </div>
    <div class="status-pill" onclick="openTab('net')">
      <span class="s-dot" id="w-dot"></span><span id="w-chip">AP Режим</span>
    </div>
  </header>

  <div class="setup-banner" id="setup-banner">
    <div>
      <div style="font-size:12.5px;font-weight:800">Подключить к домашнему Wi-Fi?</div>
      <div style="font-size:11px;color:var(--muted)">Заработает облачный сайт на GitHub Pages</div>
    </div>
    <button onclick="openTab('net');scanWifi()">Настроить</button>
  </div>

  <!-- ВКЛАДКА 1: ПУЛЬТ -->
  <div id="view-ctrl" class="tab-view active">
    <section class="glass-card hero-stage">
      <div class="can-3d-box" id="can-box" onclick="togglePower()">
        <img src="/can-hero.jpg" class="can-3d-img" id="can-img" alt="Monster 3D">
        <div class="can-3d-tint" id="can-tint"></div>
        <div class="can-3d-bloom" id="can-bloom"></div>
      </div>
      <div>
        <button id="btn-pwr" class="pwr-toggle" onclick="togglePower()">⚡ ВКЛЮЧЕНО</button>
        <div class="mini-bento">
          <div class="bento-tile"><div class="bt-lbl">Температура</div><div class="bt-val" id="t-temp">-- °C</div></div>
          <div class="bento-tile"><div class="bt-lbl">Потребление</div><div class="bt-val" id="t-ma">-- мА</div></div>
          <div class="bento-tile"><div class="bt-lbl">Запас 18650</div><div class="bt-val" id="t-hrs">~-- ч</div></div>
          <div class="bento-tile"><div class="bt-lbl">Касаний</div><div class="bt-val" id="t-tch">0</div></div>
        </div>
      </div>
    </section>

    <section class="glass-card">
      <div class="touch-pill" id="pill-bri">
        <div class="touch-pill-fill" id="fill-bri"></div>
        <div class="tp-left"><span>☀️</span><span>Яркость света</span></div>
        <div class="tp-val" id="val-bri">67%</div>
      </div>
      <div class="touch-pill" id="pill-spd">
        <div class="touch-pill-fill" id="fill-spd"></div>
        <div class="tp-left"><span>⚡</span><span>Скорость эффекта</span></div>
        <div class="tp-val" id="val-spd">50%</div>
      </div>
    </section>

    <section class="glass-card">
      <div class="sec-hdr"><span>Световые эффекты</span><b id="cur-fx-name">Toxic</b></div>
      <div class="fx-bento" id="fx-grid"></div>
    </section>

    <section class="glass-card">
      <div class="sec-hdr"><span>Палитра & Таймер сна</span></div>
      <div class="swatch-bar" id="swatch-bar"></div>
      <div class="cp-grid">
        <label class="cp-pill"><input type="color" id="cp-top" value="#39ff14" oninput="onColorPick()"><span>Основной цвет</span></label>
        <label class="cp-pill" id="wrap-cp-bot" style="display:none"><input type="color" id="cp-bot" value="#14c800" oninput="onColorPick()"><span>Нижнее кольцо</span></label>
      </div>
      <label class="chk-line"><input type="checkbox" id="chk-split" onchange="onColorPick()"><span>Раздельный цвет верхнего и нижнего колец</span></label>
      <div class="seg-row" id="tmr-row" style="margin-top:12px">
        <button class="seg-btn active" onclick="setTimer(0)">Выкл</button>
        <button class="seg-btn" onclick="setTimer(15)">15 м</button>
        <button class="seg-btn" onclick="setTimer(30)">30 м</button>
        <button class="seg-btn" onclick="setTimer(60)">1 ч</button>
        <button class="seg-btn" onclick="setTimer(120)">2 ч</button>
      </div>
    </section>
  </div>

  <!-- ВКЛАДКА 2: СТУДИЯ 16 LED -->
  <div id="view-studio" class="tab-view">
    <section class="glass-card">
      <div class="sec-hdr"><span>По-диодная студия 16 LED</span><b>Тап по диоду</b></div>
      <div class="cp-grid">
        <label class="cp-pill"><input type="color" id="brush-col" value="#39ff14"><span>Кисть</span></label>
        <button class="btn-ghost" onclick="fillRing(0)">Залить Верх</button>
        <button class="btn-ghost" onclick="fillRing(1)">Залить Низ</button>
      </div>
      <div class="studio-grid">
        <div class="ring-card"><div style="font-size:10.5px;font-weight:800;color:var(--muted)">ВЕРХ (1–8)</div><svg class="ring-svg" viewBox="0 0 120 120" id="svg-top"></svg></div>
        <div class="ring-card"><div style="font-size:10.5px;font-weight:800;color:var(--muted)">НИЗ (9–16)</div><svg class="ring-svg" viewBox="0 0 120 120" id="svg-bot"></svg></div>
      </div>
    </section>
    <section class="glass-card">
      <div class="sec-hdr"><span>Пресеты в памяти банки</span></div>
      <div class="preset-grid" id="preset-grid"></div>
    </section>
  </div>

  <!-- ВКЛАДКА 3: СЕТЬ WI-FI & СИСТЕМА -->
  <div id="view-net" class="tab-view">
    <section class="glass-card">
      <div class="sec-hdr"><span>Сеть и Облако GitHub</span><b id="net-mode">AP</b></div>
      <div class="mini-bento">
        <div class="bento-tile"><div class="bt-lbl">Роутер Wi-Fi</div><div class="bt-val" id="m-ssid">Не подкл.</div></div>
        <div class="bento-tile"><div class="bt-lbl">IP / mDNS</div><div class="bt-val" id="m-ip">192.168.4.1</div></div>
        <div class="bento-tile"><div class="bt-lbl">Сигнал Wi-Fi</div><div class="bt-val" id="m-rssi">--</div></div>
        <div class="bento-tile"><div class="bt-lbl">Облако GitHub</div><div class="bt-val" id="m-mqtt">Ожидание</div></div>
      </div>
      <button class="btn-ghost" style="width:100%;margin-top:10px;border-color:var(--accent);color:var(--accent)" onclick="window.open('https://kykichit.github.io/monster-lamp/','_blank')">🌐 Открыть облачный пульт на GitHub Pages</button>
    </section>

    <section class="glass-card">
      <div class="sec-hdr">
        <span>Подключить / сменить Wi-Fi (2.4 ГГц)</span>
        <button class="btn-mini" style="padding:5px 10px;color:var(--accent);font-size:11px" id="btn-scan" onclick="scanWifi()">🔍 Найти сети</button>
      </div>
      <div id="net-list" class="net-list"><div style="font-size:12px;color:var(--muted);text-align:center;padding:10px">Нажмите «Найти сети» для сканирования эфира</div></div>
      <div class="field"><input class="inp" id="w-ssid" style="padding-right:14px" placeholder="Имя Wi-Fi сети (SSID)"></div>
      <div class="field">
        <input class="inp" id="w-pass" type="password" placeholder="Пароль от Wi-Fi">
        <button type="button" class="eye" onclick="toggleEye('w-pass')">👁</button>
      </div>
      <button class="btn-primary" id="btn-w-conn" onclick="connectWifi()">Проверить и подключить</button>
      <div id="w-box" class="status-box"></div>
    </section>

    <section class="glass-card">
      <div class="sec-hdr"><span>Запомненные сети (до 3 мест)</span></div>
      <div id="saved-nets"></div>
      <label class="chk-line"><input type="checkbox" id="chk-autoap" checked onchange="saveSys()"><span>Скрывать точку Monster-Lamp через 3 мин в домашнем Wi-Fi (5 касаний банки включают её снова)</span></label>
      <label class="chk-line"><input type="checkbox" id="chk-cloud" checked onchange="saveSys()"><span>Удалённый доступ через сайт GitHub Pages</span></label>
      <button class="btn-danger-outline" onclick="forgetAllWifi()">Сбросить все Wi-Fi сети</button>
    </section>

    <section class="glass-card">
      <div class="sec-hdr"><span>Питание и OTA обновление (.bin)</span></div>
      <div class="touch-pill" id="pill-ma" style="margin-bottom:10px">
        <div class="touch-pill-fill" id="fill-ma"></div>
        <div class="tp-left"><span>🔋</span><span>Лимит тока LED</span></div>
        <div class="tp-val" id="val-ma">500 мА</div>
      </div>
      <label class="chk-line"><input type="checkbox" id="chk-ka" checked onchange="saveSys()"><span>Keep-Alive (не давать Power Bank засыпать)</span></label>
      <label class="chk-line"><input type="checkbox" id="chk-led" checked onchange="saveSys()"><span>Синий LED отклика касаний на плате</span></label>
      <input type="file" id="ota-file" accept=".bin" class="inp" style="margin:12px 0 8px;padding:10px;font-size:12px">
      <button class="btn-ghost" style="width:100%" id="ota-btn" onclick="uploadOta()">Загрузить прошивку по воздуху (.bin)</button>
      <button class="btn-danger-outline" onclick="deepOff()">Глубокое выключение на хранение (0 мА)</button>
    </section>
  </div>

  <!-- ВКЛАДКА 4: ПРОФИЛЬ И БЕЗОПАСНОСТЬ -->
  <div id="view-prof" class="tab-view">
    <section class="glass-card">
      <div class="sec-hdr"><span>Профиль владельца</span><b id="prof-tag">@monster</b></div>
      <div class="field-lbl">Аватар</div>
      <div class="ava-picker" id="ava-picker"></div>
      <div class="field">
        <label class="field-lbl">Ваше имя</label>
        <input id="prof-name" class="inp" style="padding-right:14px" maxlength="28" placeholder="Тимофей">
      </div>
      <div class="field-lbl">Тема интерфейса</div>
      <div class="skin-picker" id="skin-picker"></div>
      <button class="btn-ghost" style="width:100%;margin-top:13px;border-color:var(--accent);color:var(--accent)" onclick="saveAppearance()">Сохранить профиль</button>
    </section>

    <section class="glass-card">
      <div class="sec-hdr"><span>Смена логина и пароля (единый с GitHub)</span></div>
      <div class="field">
        <label class="field-lbl">Текущий пароль</label>
        <input id="sec-old" type="password" class="inp" placeholder="Текущий пароль">
        <button type="button" class="eye" onclick="toggleEye('sec-old')">👁</button>
      </div>
      <div class="field">
        <label class="field-lbl">Новый логин</label>
        <input id="sec-login" class="inp" style="padding-right:14px" maxlength="24" placeholder="timofey">
      </div>
      <div class="field">
        <label class="field-lbl">Новый пароль (от 4 символов)</label>
        <input id="sec-pass" type="password" class="inp" placeholder="Новый пароль">
        <button type="button" class="eye" onclick="toggleEye('sec-pass')">👁</button>
      </div>
      <button class="btn-primary" onclick="changeCredentials()">🔐 Сохранить новый логин и пароль</button>
    </section>

    <section class="glass-card">
      <button class="btn-danger-outline" style="margin-top:0" onclick="logout()">Выйти из аккаунта</button>
    </section>
  </div>

  <nav class="floating-dock">
    <button class="dock-tab active" id="tab-ctrl" onclick="openTab('ctrl')"><span>⚡</span><span>Пульт</span></button>
    <button class="dock-tab" id="tab-studio" onclick="openTab('studio')"><span>🎨</span><span>Студия</span></button>
    <button class="dock-tab" id="tab-net" onclick="openTab('net')"><span>📶</span><span>Сеть</span></button>
    <button class="dock-tab" id="tab-prof" onclick="openTab('prof')"><span>👤</span><span>Профиль</span></button>
  </nav>
</div>

<div class="toast" id="toast">Готово</div>

<script>
function sha256(asciiStr) {
  const bytes = new TextEncoder().encode(asciiStr);
  const K = [
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
  ];
  let H = [0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19];
  const bitLen = bytes.length * 8;
  const padLen = ((bytes.length + 9 + 63) >> 6) << 6;
  const buf = new Uint8Array(padLen); buf.set(bytes); buf[bytes.length] = 0x80;
  const dv = new DataView(buf.buffer);
  dv.setUint32(padLen - 4, bitLen >>> 0, false);
  dv.setUint32(padLen - 8, Math.floor(bitLen / 4294967296), false);
  const W = new Int32Array(64);
  const rotr = (x, n) => (x >>> n) | (x << (32 - n));
  for (let off = 0; off < padLen; off += 64) {
    for (let i = 0; i < 16; i++) W[i] = dv.getInt32(off + i * 4, false);
    for (let i = 16; i < 64; i++) {
      const s0 = rotr(W[i-15],7)^rotr(W[i-15],18)^(W[i-15]>>>3);
      const s1 = rotr(W[i-2],17)^rotr(W[i-2],19)^(W[i-2]>>>10);
      W[i] = (W[i-16] + s0 + W[i-7] + s1) | 0;
    }
    let [a,b,c,d,e,f,g,h] = H;
    for (let i = 0; i < 64; i++) {
      const S1 = rotr(e,6)^rotr(e,11)^rotr(e,25), ch = (e&f)^(~e&g);
      const t1 = (h + S1 + ch + K[i] + W[i]) | 0;
      const S0 = rotr(a,2)^rotr(a,13)^rotr(a,22), maj = (a&b)^(a&c)^(b&c);
      const t2 = (S0 + maj) | 0;
      h=g; g=f; f=e; e=(d+t1)|0; d=c; c=b; b=a; a=(t1+t2)|0;
    }
    H = [(H[0]+a)|0,(H[1]+b)|0,(H[2]+c)|0,(H[3]+d)|0,(H[4]+e)|0,(H[5]+f)|0,(H[6]+g)|0,(H[7]+h)|0];
  }
  return H.map(v => (v >>> 0).toString(16).padStart(8,'0')).join('');
}
function makeAuthHash(l, p) { return sha256('MonsterAuth-v3:' + l.trim().toLowerCase() + ':' + p); }

const AVATARS = ['☣️','⚡','🐉','👾','🔥','💀'];
const SKINS = [
  {name:'Toxic',hex:'#39ff14',rgb:'57,255,20'},{name:'Violet',hex:'#b537ff',rgb:'181,55,255'},
  {name:'Mango',hex:'#ff9500',rgb:'255,149,0'},{name:'Punch',hex:'#ff2a85',rgb:'255,42,133'},
  {name:'Ice',hex:'#00e1ff',rgb:'0,225,255'}
];
const EFFECTS = [
  {id:0,name:'Static',desc:'Чистый неон / градиент',ico:'🟢'},{id:1,name:'Toxic',desc:'Кислотное дыхание',ico:'☣️'},
  {id:2,name:'Reactor',desc:'Перелив энергии',ico:'⚛️'},{id:3,name:'Lightning',desc:'Грозовые разряды',ico:'⚡'},
  {id:4,name:'Fire',desc:'Живое пламя',ico:'🔥'},{id:5,name:'Spectrum',desc:'Радужный поток',ico:'🌈'},
  {id:6,name:'Heartbeat',desc:'Пульс сердца',ico:'💚'},{id:7,name:'Sleep',desc:'Ночной янтарь',ico:'🌙'},
  {id:8,name:'Aurora',desc:'Северное сияние',ico:'🌌'},{id:9,name:'Студия 16',desc:'По-диодный узор',ico:'🎨'}
];
const SWATCHES = ['#39ff14','#00ff95','#b537ff','#ff2a85','#ff8800','#00d9ff','#ff5100','#ffffff'];

let session = {login:'',hash64:'',tok:''};
let pollId = null, sendTimer = null;
let state = {on:true,fx:1,bri:170,spd:128,top:'#39ff14',bot:'#14c800',split:false,tmr:0,maxMa:500,ka:true,led:true,autoAp:true,cloud:true,pava:0,pskin:0,pname:'Тимофей',presets:[0,0,0,0],pix:Array(16).fill('39ff14').join(',')};

function haptic(ms=12){ if(navigator.vibrate) navigator.vibrate(ms); }
function toast(m){ const el=document.getElementById('toast'); el.textContent=m; el.classList.add('show'); setTimeout(()=>el.classList.remove('show'),1850); }
function toggleEye(id){ const el=document.getElementById(id); el.type=(el.type==='password')?'text':'password'; }
function openTab(t){
  haptic(10);
  ['ctrl','studio','net','prof'].forEach(id=>{
    document.getElementById('view-'+id).className=(id===t)?'tab-view active':'tab-view';
    document.getElementById('tab-'+id).className=(id===t)?'dock-tab active':'dock-tab';
  });
}
function applySkin(idx){
  const s=SKINS[idx]||SKINS[0];
  document.documentElement.style.setProperty('--accent',s.hex);
  document.documentElement.style.setProperty('--accent-rgb',s.rgb);
  document.querySelectorAll('.skin-opt').forEach((el,i)=>el.className=(i===idx)?'skin-opt active':'skin-opt');
}

function apiFetch(url, opts={}){
  opts.headers = Object.assign({'X-Monster-Token': session.tok}, opts.headers || {});
  return fetch(url, opts);
}

async function init(){
  document.getElementById('fx-grid').innerHTML = EFFECTS.map(e=>`<button class="fx-card" id="fx-${e.id}" onclick="selectFx(${e.id})"><div class="fx-ico">${e.ico}</div><div><div class="fx-title">${e.name}</div><div class="fx-desc">${e.desc}</div></div></button>`).join('');
  document.getElementById('swatch-bar').innerHTML = SWATCHES.map(c=>`<div class="sw-dot" style="background:${c}" onclick="pickSwatch('${c}')"></div>`).join('');
  document.getElementById('ava-picker').innerHTML = AVATARS.map((a,i)=>`<div class="ava-opt" onclick="selectAva(${i})">${a}</div>`).join('');
  document.getElementById('skin-picker').innerHTML = SKINS.map((s,i)=>`<div class="skin-opt" onclick="selectSkin(${i})"><div style="width:13px;height:13px;border-radius:50%;background:${s.hex};margin:0 auto 4px"></div>${s.name}</div>`).join('');
  buildStudioRings(); renderPresets();

  bindTouchPill('pill-bri', 2, 255, v => { state.bri=v; updatePills(); queueSet({bri:v}); });
  bindTouchPill('pill-spd', 0, 255, v => { state.spd=v; updatePills(); queueSet({spd:v}); });
  bindTouchPill('pill-ma', 150, 900, v => { state.maxMa=Math.round(v/25)*25; updatePills(); queueSet({maxMa:state.maxMa}); });

  requestAnimationFrame(animate3dCan);

  try {
    const saved = JSON.parse(localStorage.getItem('ml3_session') || 'null');
    if (saved && saved.hash64 && saved.hash64.length === 64) {
      session = {login:saved.login, hash64:saved.hash64, tok:saved.hash64.substring(24,48)};
      const r = await apiFetch('/api/state');
      if (r.ok) { enterApp(await r.json()); return; }
    }
  } catch(e){}
  showLogin();
}

function bindTouchPill(id, minV, maxV, cb){
  const el=document.getElementById(id); let drag=false;
  const calc=x=>{ const r=el.getBoundingClientRect(); return Math.round(minV + Math.max(0,Math.min(1,(x-r.left)/r.width))*(maxV-minV)); };
  el.addEventListener('pointerdown',e=>{drag=true;el.setPointerCapture(e.pointerId);cb(calc(e.clientX));});
  el.addEventListener('pointermove',e=>{if(drag)cb(calc(e.clientX));});
  el.addEventListener('pointerup',()=>drag=false);
  el.addEventListener('pointercancel',()=>drag=false);
}

async function showLogin(err=''){
  if(pollId){clearInterval(pollId);pollId=null;}
  document.getElementById('main-app').style.display='none';
  document.getElementById('login-view').style.display='flex';
  const eEl=document.getElementById('login-err');
  if(err){eEl.textContent=err;eEl.style.display='block';} else eEl.style.display='none';
  try {
    const r = await fetch('/api/auth/info');
    const info = await r.json();
    document.getElementById('default-hint').style.display = info.isDefault ? 'block' : 'none';
    document.getElementById('phys-reset-box').style.display = info.physReset ? 'block' : 'none';
  } catch(e){}
}

async function doLogin(e){
  e.preventDefault();
  const l = document.getElementById('in-login').value.trim().toLowerCase();
  const p = document.getElementById('in-pass').value;
  const h64 = makeAuthHash(l, p);
  session = {login:l, hash64:h64, tok:h64.substring(24,48)};
  try {
    const r = await apiFetch('/api/auth/login', {method:'POST'});
    if (!r.ok) { showLogin('Неверный логин или пароль'); haptic(40); return; }
    if (document.getElementById('chk-rem').checked) {
      localStorage.setItem('ml3_session', JSON.stringify({login:l, hash64:h64}));
    }
    haptic(20);
    enterApp(await r.json());
  } catch(err){ showLogin('Нет ответа от платы'); }
}

async function doPhysicalReset(){
  const l = document.getElementById('in-login').value.trim().toLowerCase();
  const p = document.getElementById('in-pass').value;
  if(l.length<2 || p.length<4){ toast('Введите логин и пароль (от 4 симв.)'); return; }
  const h64 = makeAuthHash(l, p);
  const r = await fetch(`/api/auth/change?new_login=${encodeURIComponent(l)}&new_hash=${h64}`, {method:'POST'});
  if(r.ok){
    localStorage.setItem('ml3_session', JSON.stringify({login:l, hash64:h64}));
    session = {login:l, hash64:h64, tok:h64.substring(24,48)};
    toast('Доступ сброшен и обновлён!');
    const sr = await apiFetch('/api/state');
    if(sr.ok) enterApp(await sr.json());
  } else toast('Сначала сделайте 5 быстрых касаний по банке!');
}

function enterApp(initialData){
  document.getElementById('login-view').style.display='none';
  document.getElementById('main-app').style.display='block';
  document.getElementById('sec-login').value = session.login;
  applyState(initialData);
  if(pollId) clearInterval(pollId);
  pollId = setInterval(async()=>{
    if(sendTimer) return;
    try {
      const r = await apiFetch('/api/state');
      if(r.status === 401){ localStorage.removeItem('ml3_session'); showLogin('Сессия истекла'); return; }
      if(r.ok) applyState(await r.json());
    } catch(e){}
  }, 2000);
}

function logout(){
  localStorage.removeItem('ml3_session');
  session={login:'',hash64:'',tok:''};
  document.getElementById('in-pass').value='';
  showLogin();
}

function updatePills(){
  const bp=Math.round(state.bri*100/255), sp=Math.round(state.spd*100/255), mp=Math.round((state.maxMa-150)*100/750);
  document.getElementById('fill-bri').style.width=bp+'%'; document.getElementById('val-bri').textContent=bp+'%';
  document.getElementById('fill-spd').style.width=sp+'%'; document.getElementById('val-spd').textContent=sp+'%';
  document.getElementById('fill-ma').style.width=mp+'%';  document.getElementById('val-ma').textContent=state.maxMa+' мА';
}

function applyState(d){
  state = Object.assign(state, d);
  document.getElementById('hdr-name').textContent = state.pname || 'Тимофей';
  document.getElementById('hdr-ava').textContent  = AVATARS[state.pava] || '☣️';
  if(document.activeElement !== document.getElementById('prof-name')) document.getElementById('prof-name').value = state.pname || '';
  if(d.login) document.getElementById('prof-tag').textContent = '@' + d.login;
  document.querySelectorAll('.ava-opt').forEach((el,i)=>el.className=(i===state.pava)?'ava-opt active':'ava-opt');
  applySkin(state.pskin || 0);

  const pb = document.getElementById('btn-pwr');
  pb.textContent = state.on ? '⚡ ВКЛЮЧЕНО' : '🌙 ВЫКЛЮЧЕНО';
  pb.className = state.on ? 'pwr-toggle' : 'pwr-toggle off';
  updatePills();

  EFFECTS.forEach(e=>{ const c=document.getElementById('fx-'+e.id); if(c) c.className=(e.id===state.fx)?'fx-card active':'fx-card'; });
  document.getElementById('cur-fx-name').textContent = (EFFECTS[state.fx]||EFFECTS[0]).name;
  document.getElementById('cp-top').value = state.top;
  document.getElementById('cp-bot').value = state.bot;
  document.getElementById('chk-split').checked = !!state.split;
  document.getElementById('wrap-cp-bot').style.display = state.split ? 'flex' : 'none';

  const totMa = (d.ledMa||18)+68;
  document.getElementById('t-ma').textContent = totMa+' мА';
  document.getElementById('t-hrs').textContent = '~'+(1985/Math.max(35,totMa)).toFixed(1)+' ч';
  document.getElementById('t-tch').textContent = (d.touches||0)+' раз';
  if(d.tempC!==undefined) document.getElementById('t-temp').textContent = d.tempC.toFixed(1)+' °C';

  const vals=[0,15,30,60,120];
  document.querySelectorAll('#tmr-row .seg-btn').forEach((b,i)=>b.className=(vals[i]===state.tmr)?'seg-btn active':'seg-btn');

  if(d.staOk){
    document.getElementById('w-dot').className='s-dot';
    document.getElementById('w-chip').textContent=d.staSsid;
    document.getElementById('setup-banner').classList.remove('show');
  } else {
    document.getElementById('w-dot').className='s-dot warn';
    document.getElementById('w-chip').textContent='Monster-Lamp';
    if((d.savedCount||0)===0) document.getElementById('setup-banner').classList.add('show');
  }
  document.getElementById('m-ssid').textContent = d.staOk ? d.staSsid : 'Не подкл.';
  document.getElementById('m-ip').textContent   = d.staOk ? d.staIp : '192.168.4.1';
  document.getElementById('m-rssi').textContent = d.staOk ? (d.rssi+' дБм') : 'Локально';
  document.getElementById('m-mqtt').textContent = d.mqttOk ? 'ONLINE 🟢' : 'Офлайн';
  document.getElementById('net-mode').textContent = d.staOk ? (d.apOn?'STA + AP':'HOME WI-FI') : 'ТОЧКА AP';

  document.getElementById('chk-autoap').checked = !!state.autoAp;
  document.getElementById('chk-cloud').checked  = !!state.cloud;
  document.getElementById('chk-ka').checked     = !!state.ka;
  document.getElementById('chk-led').checked    = !!state.led;

  updateStudioNodes(); renderPresets();
  if(d.savedNets) renderSavedNets(d.savedNets, d.staSsid);
}

function renderSavedNets(arr, active){
  const v = arr.map((s,i)=>({s,i})).filter(x=>x.s && x.s.length>0);
  document.getElementById('saved-nets').innerHTML = v.length ? v.map(x=>`
    <div class="saved-slot"><span><b>${x.s}</b>${x.s===active?'<span class="net-tag">Активна</span>':''}</span>
    <button class="btn-mini" style="color:#ff7b86;padding:4px 8px" onclick="forgetSlot(${x.i})">Удалить</button></div>`).join('')
    : '<div style="font-size:12px;color:var(--muted);margin-bottom:6px">Сетей в памяти пока нет</div>';
}

function queueSet(params){
  if(sendTimer) clearTimeout(sendTimer);
  sendTimer = setTimeout(async()=>{
    const qs = new URLSearchParams(params).toString();
    sendTimer = null;
    try { const r=await apiFetch('/api/set?'+qs,{method:'POST'}); if(r.ok) applyState(await r.json()); } catch(e){}
  }, 50);
}

function togglePower(){ haptic(16); state.on=!state.on; queueSet({on:state.on?1:0}); }
function selectFx(id){ haptic(10); state.fx=id; state.on=true; queueSet({on:1,fx:id}); }
function pickSwatch(hex){ haptic(10); document.getElementById('cp-top').value=hex; document.getElementById('brush-col').value=hex; if(!state.split) document.getElementById('cp-bot').value=hex; if(state.fx!==0&&state.fx!==2&&state.fx!==6) state.fx=0; onColorPick(); }
function onColorPick(){ state.top=document.getElementById('cp-top').value; state.bot=document.getElementById('cp-bot').value; state.split=document.getElementById('chk-split').checked; document.getElementById('wrap-cp-bot').style.display=state.split?'flex':'none'; queueSet({top:state.top.substring(1),bot:state.bot.substring(1),split:state.split?1:0,fx:state.fx}); }
function setTimer(m){ haptic(10); state.tmr=m; queueSet({tmr:m}); toast(m?`Таймер: ${m} мин`:'Таймер выкл'); }
function saveSys(){
  state.autoAp=document.getElementById('chk-autoap').checked;
  state.cloud=document.getElementById('chk-cloud').checked;
  state.ka=document.getElementById('chk-ka').checked;
  state.led=document.getElementById('chk-led').checked;
  queueSet({autoAp:state.autoAp?1:0,cloud:state.cloud?1:0,ka:state.ka?1:0,led:state.led?1:0});
  toast('Настройки обновлены');
}

function buildStudioRings(){
  ['top','bot'].forEach((w,rIdx)=>{
    let h='<circle cx="60" cy="60" r="41" fill="none" stroke="rgba(255,255,255,0.06)" stroke-width="11"/>';
    for(let i=0;i<8;i++){
      const a=(i/8)*Math.PI*2-Math.PI/2, cx=(60+41*Math.cos(a)).toFixed(1), cy=(60+41*Math.sin(a)).toFixed(1), idx=rIdx*8+i;
      h+=`<circle class="led-node" id="nd-${idx}" cx="${cx}" cy="${cy}" r="10.5" fill="#39ff14" onclick="paintNode(${idx})"/>`;
    }
    document.getElementById('svg-'+w).innerHTML=h;
  });
}
function updateStudioNodes(){ const a=(state.pix||'').split(','); for(let i=0;i<16;i++){ const el=document.getElementById('nd-'+i); if(el&&a[i]) el.setAttribute('fill','#'+a[i]); } }
function paintNode(idx){ haptic(10); const hex=document.getElementById('brush-col').value.substring(1); const a=(state.pix||'').split(','); while(a.length<16)a.push('39ff14'); a[idx]=hex; state.pix=a.join(','); state.fx=9; updateStudioNodes(); queueSet({fx:9,pix:idx+':'+hex}); }
function fillRing(rIdx){ haptic(14); const hex=document.getElementById('brush-col').value.substring(1); const a=(state.pix||'').split(','); while(a.length<16)a.push('39ff14'); for(let i=0;i<8;i++)a[rIdx*8+i]=hex; state.pix=a.join(','); state.fx=9; updateStudioNodes(); queueSet({fx:9,pixfill:rIdx+':'+hex}); }
function renderPresets(){
  let h='';
  for(let i=0;i<4;i++){
    const cls=(state.presets&&state.presets[i])?'btn-ghost saved':'btn-ghost';
    h+=`<div class="pre-box"><button class="${cls}" onclick="loadPre(${i})">#${i+1}</button><button class="btn-mini" onclick="savePre(${i})">СОХР</button></div>`;
  }
  document.getElementById('preset-grid').innerHTML=h;
}
async function savePre(s){ await apiFetch('/api/preset?save='+s,{method:'POST'}); toast('Пресет #'+(s+1)+' сохранён'); }
async function loadPre(s){ const r=await apiFetch('/api/preset?load='+s,{method:'POST'}); if(r.ok) applyState(await r.json()); toast('Пресет #'+(s+1)); }

function selectAva(i){ haptic(10); state.pava=i; document.querySelectorAll('.ava-opt').forEach((el,k)=>el.className=(k===i)?'ava-opt active':'ava-opt'); document.getElementById('hdr-ava').textContent=AVATARS[i]; }
function selectSkin(i){ haptic(10); state.pskin=i; applySkin(i); }
function saveAppearance(){
  const nm=document.getElementById('prof-name').value.trim()||'Тимофей';
  state.pname=nm; document.getElementById('hdr-name').textContent=nm;
  queueSet({pname:nm,pava:state.pava,pskin:state.pskin});
  toast('Профиль сохранён!');
}
async function changeCredentials(){
  const oldP=document.getElementById('sec-old').value;
  const newL=document.getElementById('sec-login').value.trim().toLowerCase();
  const newP=document.getElementById('sec-pass').value;
  if(makeAuthHash(session.login,oldP)!==session.hash64){ toast('❌ Неверный текущий пароль'); haptic(40); return; }
  if(newL.length<2 || newP.length<4){ toast('Логин от 2 симв., пароль от 4 симв.'); return; }
  const nh=makeAuthHash(newL,newP);
  const nm=document.getElementById('prof-name').value.trim()||state.pname;
  const qs=new URLSearchParams({new_login:newL,new_hash:nh,pname:nm,pava:state.pava,pskin:state.pskin}).toString();
  const r=await apiFetch('/api/auth/change?'+qs,{method:'POST'});
  if(r.ok){
    session={login:newL,hash64:nh,tok:nh.substring(24,48)};
    localStorage.setItem('ml3_session',JSON.stringify({login:newL,hash64:nh}));
    document.getElementById('sec-old').value=''; document.getElementById('sec-pass').value='';
    document.getElementById('prof-tag').textContent='@'+newL;
    toast('🔐 Доступ обновлён! На GitHub теперь этот же логпасс');
  }
}

async function scanWifi(){
  const btn=document.getElementById('btn-scan'), list=document.getElementById('net-list');
  btn.textContent='⏳ Поиск...';
  list.innerHTML='<div style="font-size:12px;color:var(--accent);text-align:center;padding:12px">Сканируем сети 2.4 ГГц...</div>';
  for(let k=0;k<10;k++){
    try{
      const r=await apiFetch('/api/wifi/scan'); const d=await r.json();
      if(!d.scanning && d.nets){
        btn.textContent='🔍 Найти сети';
        if(!d.nets.length){ list.innerHTML='<div style="font-size:12px;color:var(--muted);text-align:center;padding:10px">Сети 2.4 ГГц не найдены</div>'; return; }
        list.innerHTML=d.nets.map(n=>{
          const b=n.rssi>-60?'▂▄▆█':(n.rssi>-72?'▂▄▆_':(n.rssi>-82?'▂▄__':'▂___'));
          const esc=n.ssid.replace(/'/g,"\\'");
          return `<div class="net-item" onclick="document.getElementById('w-ssid').value='${esc}';document.getElementById('w-pass').focus()">
            <div style="font-size:13px;font-weight:700">${n.enc?'🔒':'🔓'} ${n.ssid}${n.active?'<span class="net-tag">Подкл.</span>':(n.saved?'<span class="net-tag">В памяти</span>':'')}</div>
            <div style="font-size:11px;color:var(--muted)">${b} ${n.rssi}</div></div>`;
        }).join('');
        return;
      }
    }catch(e){}
    await new Promise(r=>setTimeout(r,900));
  }
  btn.textContent='🔍 Найти сети';
}

async function connectWifi(){
  const s=document.getElementById('w-ssid').value.trim(), p=document.getElementById('w-pass').value;
  if(!s){ toast('Выберите сеть'); return; }
  const box=document.getElementById('w-box'), btn=document.getElementById('btn-w-conn');
  box.style.display='block'; box.className='status-box';
  box.innerHTML=`⏳ Подключаем к <b>${s}</b>... Подождите 5–8 сек.`;
  btn.disabled=true;
  try{ await apiFetch('/api/wifi/connect?ssid='+encodeURIComponent(s)+'&pass='+encodeURIComponent(p),{method:'POST'}); }catch(e){}
  for(let i=0;i<12;i++){
    await new Promise(r=>setTimeout(r,1200));
    try{
      const r=await apiFetch('/api/wifi/status'); const d=await r.json();
      if(d.state==='connected'){
        btn.disabled=false;
        box.innerHTML=`✅ <b>Подключено к ${d.ssid}!</b><br>Адрес в сети: <a href="http://${d.ip}" style="color:var(--accent)">http://${d.ip}</a> (<a href="http://monster.local" style="color:var(--accent)">monster.local</a>)<br>Теперь можете заходить на сайт GitHub Pages под вашим логином и паролем!`;
        return;
      } else if(d.state==='failed'){
        btn.disabled=false; box.className='status-box err';
        box.innerHTML=`❌ Ошибка подключения к <b>${s}</b>. Проверьте пароль (сеть должна быть 2.4 ГГц).`;
        return;
      }
    }catch(e){}
  }
  btn.disabled=false;
  box.innerHTML=`ℹ️ Запрос отправлен! Проверьте <a href="http://monster.local" style="color:var(--accent)">http://monster.local</a>`;
}
async function forgetSlot(i){ await apiFetch('/api/wifi/forget?slot='+i,{method:'POST'}); toast('Сеть удалена'); }
async function forgetAllWifi(){ if(!confirm('Сбросить все сохранённые Wi-Fi сети?'))return; await apiFetch('/api/wifi/forget?all=1',{method:'POST'}); toast('Wi-Fi сброшен'); }
async function uploadOta(){
  const f=document.getElementById('ota-file').files[0]; if(!f){toast('Выберите .bin');return;}
  document.getElementById('ota-btn').textContent='Загрузка...';
  const fd=new FormData(); fd.append('update',f);
  try{ const r=await apiFetch('/update?tok='+session.tok,{method:'POST',body:fd}); if(r.ok){toast('Обновлено!');setTimeout(()=>location.reload(),5000);} }catch(e){setTimeout(()=>location.reload(),5000);}
}
async function deepOff(){ if(!confirm('Усыпить в 0 мА?'))return; await apiFetch('/api/deepoff',{method:'POST'}); toast('Уход в сон 0 мА'); }

function animate3dCan(ts){
  const img=document.getElementById('can-img'), tint=document.getElementById('can-tint'), bloom=document.getElementById('can-bloom'), box=document.getElementById('can-box');
  if(!img){requestAnimationFrame(animate3dCan);return;}
  if(!state.on){
    img.style.filter='brightness(0.26) contrast(1.08)'; tint.style.background='#111'; bloom.style.opacity='0'; box.style.boxShadow='none';
  } else {
    const t=ts*0.001*(0.45+state.spd/105), briR=0.35+(state.bri/255)*0.65;
    let cT=state.top, cB=state.split?state.bot:state.top, pulse=1;
    if(state.fx===1){cT='#39ff14';cB='#0ea800';pulse=0.45+0.55*(0.5+0.5*Math.sin(t*2.1));}
    else if(state.fx===2){const w=Math.sin(t*2.7)>0;cT=w?state.top:'#103010';cB=!w?state.top:'#103010';}
    else if(state.fx===3){pulse=(Math.sin(t*17)>0.92||Math.sin(t*29)>0.95)?1.35:0.28;cT='#e2ffea';cB='#39ff14';}
    else if(state.fx===4){cT='#ff7b00';cB='#ff1e00';pulse=0.78+0.22*Math.sin(t*9.5);}
    else if(state.fx===5){const h=(ts*0.05)%360;cT=`hsl(${h},100%,54%)`;cB=`hsl(${(h+60)%360},100%,50%)`;}
    else if(state.fx===6){const p=ts%1300;pulse=(p<120||(p>210&&p<330))?1.15:0.3;}
    else if(state.fx===7){cT='#ff7300';cB='#d94400';pulse=0.8;}
    else if(state.fx===8){cT=`hsl(${135+45*Math.sin(t*1.4)},95%,54%)`;cB=`hsl(${180+55*Math.cos(t*1.1)},95%,48%)`;}
    else if(state.fx===9){const a=(state.pix||'39ff14').split(',');cT='#'+(a[0]||'39ff14');cB='#'+(a[8]||a[0]||'39ff14');}
    const lum=Math.min(1.25,briR*pulse);
    img.style.filter=`brightness(${(0.45+lum*0.7).toFixed(2)}) contrast(1.08)`;
    tint.style.background=`linear-gradient(180deg,${cT} 0%,${cT} 50%,${cB} 100%)`;
    bloom.style.background=`radial-gradient(circle,${cT} 0%,transparent 70%)`;
    bloom.style.opacity=(0.18+lum*0.36).toFixed(2);
    box.style.boxShadow=`0 0 24px ${cT}33`;
  }
  requestAnimationFrame(animate3dCan);
}
window.addEventListener('DOMContentLoaded', init);
</script>
</body>
</html>)rawliteral";
