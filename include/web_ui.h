#pragma once
#include <Arduino.h>

static const char MONSTER_ICON_SVG[] PROGMEM = R"rawliteral(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 192 192">
<rect width="192" height="192" rx="42" fill="#050805"/>
<rect x="6" y="6" width="180" height="180" rx="36" fill="none" stroke="#39ff14" stroke-width="4" stroke-opacity="0.4"/>
<path d="M42 38 C52 32,64 36,68 46 C62 84,64 122,60 158 C54 134,52 94,50 56 C45 52,40 46,42 38 Z" fill="#39ff14"/>
<path d="M82 32 C94 26,108 32,110 44 C104 88,104 130,98 166 C92 136,90 92,88 50 C83 46,79 40,82 32 Z" fill="#39ff14"/>
<path d="M124 38 C136 32,148 38,150 48 C144 86,142 122,136 156 C131 128,130 92,129 55 C125 50,121 45,124 38 Z" fill="#39ff14"/>
</svg>)rawliteral";

static const char MONSTER_MANIFEST_JSON[] PROGMEM = R"rawliteral({
  "name": "Monster Control v2",
  "short_name": "Monster",
  "start_url": "/",
  "display": "standalone",
  "background_color": "#050705",
  "theme_color": "#050705",
  "orientation": "portrait",
  "icons": [{"src": "/icon.svg", "sizes": "192x192 512x512", "type": "image/svg+xml", "purpose": "any maskable"}]
})rawliteral";

// Локальный интерфейс Monster Control v2.0 с Мастером Wi-Fi, сканером сетей, Студией 16 LED и привязкой к GitHub Pages
static const char MONSTER_INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="theme-color" content="#050705">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Monster">
<link rel="manifest" href="/manifest.json">
<link rel="icon" type="image/svg+xml" href="/icon.svg">
<link rel="apple-touch-icon" href="/icon.svg">
<title>MONSTER CONTROL v2</title>
<style>
:root{
  --bg:#050705;--card:#0c110c;--card2:#080c08;--border:#1b291b;
  --neon:#39ff14;--neon-glow:rgba(57,255,20,.22);--neon-soft:rgba(57,255,20,.12);
  --cyan:#00d2ff;--amber:#ff9d00;--danger:#ff4242;
  --text:#eef7ee;--muted:#7b937b;
}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;margin:0;padding:0}
body{
  font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,sans-serif;
  background:radial-gradient(circle at 50% 0%,#102410 0%,var(--bg) 52%);
  color:var(--text);min-height:100vh;max-width:480px;margin:0 auto;
  padding:env(safe-area-inset-top,10px) 14px calc(env(safe-area-inset-bottom,14px) + 76px);
}
header{display:flex;align-items:center;justify-content:space-between;padding:10px 2px 12px}
.logo{font-size:18px;font-weight:900;letter-spacing:1.4px}
.logo b{color:var(--neon);text-shadow:0 0 12px var(--neon)}
.pills-top{display:flex;gap:6px;align-items:center}
.chip{
  font-size:11px;font-weight:700;padding:5px 9px;border-radius:99px;
  background:var(--card);border:1px solid var(--border);color:var(--muted);
  display:flex;align-items:center;gap:5px;cursor:pointer;
}
.dot{width:7px;height:7px;border-radius:50%;background:var(--neon);box-shadow:0 0 8px var(--neon)}
.dot.warn{background:var(--amber);box-shadow:0 0 8px var(--amber)}
.dot.off{background:var(--danger);box-shadow:none}

/* Баннер первичной настройки Wi-Fi */
.setup-banner{
  background:linear-gradient(135deg,#0d2212,#091720);
  border:1px solid #225533;border-radius:16px;padding:12px 14px;margin-bottom:12px;
  display:none;align-items:center;justify-content:space-between;gap:10px;
}
.setup-banner.show{display:flex}
.setup-banner button{
  padding:8px 12px;border-radius:10px;border:1px solid var(--neon);
  background:var(--neon);color:#041004;font-weight:800;font-size:12px;cursor:pointer;white-space:nowrap;
}

.tab-page{display:none;animation:fadeIn .18s ease}
.tab-page.active{display:block}
@keyframes fadeIn{from{opacity:.4;transform:translateY(3px)}to{opacity:1;transform:none}}

.card{background:var(--card);border:1px solid var(--border);border-radius:18px;padding:14px;margin-bottom:12px}
.sec-hdr{
  font-size:11px;font-weight:800;text-transform:uppercase;letter-spacing:1px;
  color:var(--muted);margin-bottom:11px;display:flex;justify-content:space-between;align-items:center;
}

/* Hero Can */
.hero{display:grid;grid-template-columns:120px 1fr;gap:12px;align-items:center}
.can-svg{width:102px;height:184px;margin:0 auto;display:block;filter:drop-shadow(0 8px 18px rgba(0,0,0,.8))}
.pwr-btn{
  width:100%;padding:13px;border-radius:14px;border:1.5px solid var(--neon);
  background:var(--neon-soft);color:var(--neon);font-size:14px;font-weight:900;
  letter-spacing:.8px;cursor:pointer;transition:.15s;margin-bottom:9px;
}
.pwr-btn.off{border-color:#2a382a;background:#101510;color:#6d806d}
.grid2{display:grid;grid-template-columns:1fr 1fr;gap:7px}
.stat{background:var(--card2);border:1px solid var(--border);border-radius:11px;padding:7px 9px}
.stat-l{font-size:10px;color:var(--muted);text-transform:uppercase}
.stat-v{font-size:13.5px;font-weight:800;margin-top:2px;font-variant-numeric:tabular-nums}

/* Effects */
.fx-grid{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.fx-btn{
  background:var(--card2);border:1px solid var(--border);border-radius:12px;
  padding:9px 4px;color:var(--text);font-size:11.5px;font-weight:700;
  cursor:pointer;display:flex;flex-direction:column;align-items:center;gap:3px;
}
.fx-btn.active{border-color:var(--neon);background:var(--neon-soft);box-shadow:0 0 14px var(--neon-glow)}
.fx-btn i{font-style:normal;font-size:16px}

/* Sliders */
.sl-wrap{margin-bottom:12px}
.sl-wrap:last-child{margin-bottom:0}
.sl-top{display:flex;justify-content:space-between;font-size:12.5px;font-weight:700;margin-bottom:6px}
.sl-top b{color:var(--neon)}
input[type=range]{-webkit-appearance:none;appearance:none;width:100%;height:7px;border-radius:99px;background:#172317;outline:none}
input[type=range]::-webkit-slider-thumb{
  -webkit-appearance:none;width:21px;height:21px;border-radius:50%;
  background:var(--neon);box-shadow:0 0 10px var(--neon);border:2px solid #fff;cursor:pointer;
}

/* Colors & Studio */
.swatches{display:flex;gap:8px;flex-wrap:wrap;margin-bottom:10px}
.sw{width:30px;height:30px;border-radius:50%;border:2px solid rgba(255,255,255,.22);cursor:pointer}
.cp-row{display:flex;gap:8px;flex-wrap:wrap}
.cp-box{
  flex:1;min-width:125px;display:flex;align-items:center;gap:8px;
  background:var(--card2);border:1px solid var(--border);padding:6px 10px;border-radius:11px;font-size:12px;font-weight:700;
}
input[type=color]{-webkit-appearance:none;border:none;width:28px;height:28px;background:none;cursor:pointer}
input[type=color]::-webkit-color-swatch-wrapper{padding:0}
input[type=color]::-webkit-color-swatch{border:1px solid rgba(255,255,255,.3);border-radius:6px}
.chk{display:flex;align-items:center;gap:8px;font-size:12px;color:var(--muted);margin-top:9px;cursor:pointer}
.chk input{accent-color:var(--neon);width:16px;height:16px}

.rings-studio{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin:10px 0}
.ring-box{background:var(--card2);border:1px solid var(--border);border-radius:14px;padding:10px;text-align:center}
.ring-svg{width:132px;height:132px;margin:4px auto 0;display:block}
.led-dot{cursor:pointer;stroke:#263826;stroke-width:2;transition:.12s}
.led-dot:hover{stroke:#fff}

/* Pills & Presets */
.pill-row{display:flex;gap:6px;flex-wrap:wrap}
.pill{
  flex:1;min-width:50px;padding:8px 5px;border-radius:10px;border:1px solid var(--border);
  background:var(--card2);color:var(--text);font-size:12px;font-weight:700;cursor:pointer;text-align:center;
}
.pill.active{border-color:var(--neon);background:var(--neon-soft);color:var(--neon)}
.pre-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:7px}
.pre-col{display:flex;flex-direction:column;gap:4px}
.btn-s{padding:8px;border-radius:10px;border:1px solid var(--border);background:var(--card2);color:var(--text);font-size:12px;font-weight:700;cursor:pointer}
.btn-s.saved{border-color:#2c6623;color:var(--neon)}
.btn-xs{padding:4px;border-radius:6px;border:none;background:#152015;color:var(--muted);font-size:10px;font-weight:700;cursor:pointer}

/* Wi-Fi Manager */
.net-list{display:flex;flex-direction:column;gap:6px;margin:10px 0;max-height:230px;overflow-y:auto}
.net-item{
  display:flex;align-items:center;justify-content:space-between;
  padding:10px 12px;border-radius:12px;background:var(--card2);border:1px solid var(--border);
  cursor:pointer;transition:.14s;
}
.net-item:hover,.net-item.sel{border-color:var(--neon);background:var(--neon-soft)}
.net-name{font-size:13px;font-weight:700;display:flex;align-items:center;gap:7px}
.net-tag{font-size:10px;padding:2px 6px;border-radius:6px;background:#143318;color:var(--neon)}
.net-rssi{font-size:11px;color:var(--muted);font-variant-numeric:tabular-nums}
.inp-wrap{position:relative;margin-bottom:8px}
.inp{width:100%;padding:10px 38px 10px 12px;border-radius:11px;border:1px solid var(--border);background:var(--card2);color:#fff;font-size:13px}
.eye-btn{position:absolute;right:10px;top:50%;transform:translateY(-50%);background:none;border:none;color:var(--muted);cursor:pointer;font-size:15px}
.btn-main{
  width:100%;padding:11px;border-radius:11px;border:1px solid var(--neon);
  background:var(--neon-soft);color:var(--neon);font-size:13px;font-weight:800;cursor:pointer;
}
.btn-danger{
  width:100%;padding:10px;border-radius:11px;border:1px solid #4d1c1c;
  background:#1f0b0b;color:#ff6e6e;font-size:12px;font-weight:700;cursor:pointer;margin-top:8px;
}
.status-box{
  padding:10px 12px;border-radius:11px;font-size:12px;line-height:1.45;margin-top:8px;
  background:#0a1910;border:1px solid #1e4d2b;display:none;
}
.status-box.err{background:#210c0c;border-color:#5c2020;color:#ff9494}
.saved-slot{
  display:flex;justify-content:space-between;align-items:center;
  padding:7px 10px;border-radius:9px;background:var(--card2);border:1px solid var(--border);margin-bottom:5px;font-size:12px;
}

/* Bottom Navigation Bar */
.nav{
  position:fixed;bottom:0;left:0;right:0;z-index:50;
  background:rgba(8,12,8,.92);backdrop-filter:blur(12px);border-top:1px solid var(--border);
  display:flex;justify-content:space-around;max-width:480px;margin:0 auto;
  padding:7px 6px calc(env(safe-area-inset-bottom,6px) + 4px);
}
.nav-btn{
  background:none;border:none;color:var(--muted);font-size:10.5px;font-weight:700;
  display:flex;flex-direction:column;align-items:center;gap:3px;cursor:pointer;flex:1;padding:4px 0;
}
.nav-btn span:first-child{font-size:17px}
.nav-btn.active{color:var(--neon)}

.toast{
  position:fixed;bottom:76px;left:50%;transform:translateX(-50%);
  background:#122812;border:1px solid var(--neon);color:#fff;
  padding:8px 16px;border-radius:99px;font-size:12px;font-weight:700;
  opacity:0;pointer-events:none;transition:.22s;z-index:99;white-space:nowrap;
}
.toast.show{opacity:1}
</style>
</head>
<body>

<header>
  <div class="logo"><b>M</b>ONSTER v2</div>
  <div class="pills-top">
    <div class="chip" onclick="switchTab('wifi')"><span class="dot" id="wifi-dot"></span><span id="wifi-chip">AP Режим</span></div>
    <div class="chip" onclick="switchTab('sys')"><span id="temp-chip">--°C</span></div>
  </div>
</header>

<!-- Умный баннер первичной настройки Wi-Fi -->
<div class="setup-banner" id="setup-banner">
  <div>
    <div style="font-size:12.5px;font-weight:800;color:#fff">Подключить банку к домашнему Wi-Fi?</div>
    <div style="font-size:11px;color:var(--muted)">Откроется удалённый мониторинг с GitHub и monster.local</div>
  </div>
  <button onclick="switchTab('wifi');scanWifi()">Настроить</button>
</div>

<!-- ==================== ВКЛАДКА 1: СВЕТ ==================== -->
<div id="tab-light" class="tab-page active">
  <div class="card hero">
    <div>
      <svg class="can-svg" viewBox="0 0 110 200" xmlns="http://www.w3.org/2000/svg">
        <defs>
          <linearGradient id="canB" x1="0" y1="0" x2="1" y2="0">
            <stop offset="0%" stop-color="#0a0c0a"/><stop offset="30%" stop-color="#222822"/>
            <stop offset="68%" stop-color="#0d100d"/><stop offset="100%" stop-color="#040504"/>
          </linearGradient>
          <linearGradient id="clawG" x1="0" y1="0" x2="0" y2="1">
            <stop offset="0%" id="cg-top" stop-color="#39ff14"/>
            <stop offset="100%" id="cg-bot" stop-color="#39ff14"/>
          </linearGradient>
          <filter id="gl" x="-40%" y="-40%" width="180%" height="180%">
            <feGaussianBlur stdDeviation="4.5" result="b"/>
            <feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge>
          </filter>
        </defs>
        <ellipse id="top-glow" cx="55" cy="14" rx="26" ry="7" fill="#39ff14" opacity="0.55" filter="url(#gl)"/>
        <path d="M22 22 L88 22 L95 36 L15 36 Z" fill="#1d3b16" stroke="#39ff14" stroke-opacity="0.35"/>
        <ellipse cx="55" cy="21" rx="33" ry="5" fill="#29591d" stroke="#4ade80" stroke-width="1"/>
        <rect x="15" y="36" width="80" height="142" rx="8" fill="url(#canB)" stroke="#263226"/>
        <path d="M17 176 L93 176 L86 186 L24 186 Z" fill="#1c3017"/>
        <g id="claws" filter="url(#gl)" fill="url(#clawG)">
          <path d="M31 58 C36 53,43 56,45 62 C41 88,43 115,40 140 C36 122,35 95,34 68 C31 65,29 62,31 58 Z"/>
          <path d="M50 53 C56 49,64 53,65 60 C61 90,61 120,58 146 C54 125,53 93,52 64 C49 61,48 58,50 53 Z"/>
          <path d="M70 58 C76 54,83 58,84 64 C80 90,79 115,76 139 C73 120,72 93,72 68 C69 65,68 62,70 58 Z"/>
        </g>
        <text x="55" y="166" text-anchor="middle" fill="#89a189" font-size="9.5" font-weight="900" letter-spacing="1.5">MONSTER</text>
      </svg>
    </div>
    <div>
      <button id="pwr-btn" class="pwr-btn" onclick="togglePower()">ВКЛЮЧЕНО</button>
      <div class="grid2">
        <div class="stat"><div class="stat-l">Потребление</div><div class="stat-v" id="st-ma">-- мА</div></div>
        <div class="stat"><div class="stat-l">Запас 18650</div><div class="stat-v" id="st-hrs">~-- ч</div></div>
        <div class="stat"><div class="stat-l">Таймер сна</div><div class="stat-v" id="st-tmr">ВЫКЛ</div></div>
        <div class="stat"><div class="stat-l">Сенсор касаний</div><div class="stat-v" id="st-tch">0</div></div>
      </div>
    </div>
  </div>

  <div class="card">
    <div class="sec-hdr"><span>Режимы свечения (10)</span><span id="fx-lbl" style="color:var(--neon)">Toxic</span></div>
    <div class="fx-grid" id="fx-grid"></div>
  </div>

  <div class="card">
    <div class="sl-wrap">
      <div class="sl-top"><span>Яркость</span><b id="lbl-bri">67%</b></div>
      <input type="range" id="sl-bri" min="2" max="255" value="170" oninput="onSlider()">
    </div>
    <div class="sl-wrap">
      <div class="sl-top"><span>Скорость анимации</span><b id="lbl-spd">50%</b></div>
      <input type="range" id="sl-spd" min="0" max="255" value="128" oninput="onSlider()">
    </div>
  </div>

  <div class="card">
    <div class="sec-hdr"><span>Быстрый цвет и Таймер</span></div>
    <div class="swatches" id="swatches"></div>
    <div class="cp-row">
      <label class="cp-box"><input type="color" id="cp-top" value="#39ff14" oninput="onColor()"><span id="cp-top-lbl">Цвет свечения</span></label>
      <label class="cp-box" id="cp-bot-box" style="display:none"><input type="color" id="cp-bot" value="#14c800" oninput="onColor()"><span>Нижнее кольцо</span></label>
    </div>
    <label class="chk"><input type="checkbox" id="chk-split" onchange="onColor()"><span>Раздельный цвет верхнего и нижнего колец</span></label>
    <div style="margin-top:12px" class="pill-row" id="tmr-pills">
      <button class="pill active" onclick="setTimer(0)">Выкл</button>
      <button class="pill" onclick="setTimer(15)">15 м</button>
      <button class="pill" onclick="setTimer(30)">30 м</button>
      <button class="pill" onclick="setTimer(60)">1 ч</button>
      <button class="pill" onclick="setTimer(120)">2 ч</button>
    </div>
  </div>
</div>

<!-- ==================== ВКЛАДКА 2: СТУДИЯ 16 LED & ПРЕСЕТЫ ==================== -->
<div id="tab-studio" class="tab-page">
  <div class="card">
    <div class="sec-hdr"><span>По-диодная студия (16 LED)</span><span style="color:var(--neon)">Тапайте по точкам</span></div>
    <div class="cp-row" style="margin-bottom:8px">
      <label class="cp-box"><input type="color" id="studio-brush" value="#39ff14"><span>Цвет кисти</span></label>
      <button class="btn-s" onclick="fillStudioRing(0)">Залить Верх</button>
      <button class="btn-s" onclick="fillStudioRing(1)">Залить Низ</button>
    </div>
    <div class="rings-studio">
      <div class="ring-box">
        <div style="font-size:11px;font-weight:800;color:var(--muted)">ВЕРХНЕЕ КОЛЬЦО (1–8)</div>
        <svg class="ring-svg" viewBox="0 0 120 120" id="svg-ring-top"></svg>
      </div>
      <div class="ring-box">
        <div style="font-size:11px;font-weight:800;color:var(--muted)">НИЖНЕЕ КОЛЬЦО (9–16)</div>
        <svg class="ring-svg" viewBox="0 0 120 120" id="svg-ring-bot"></svg>
      </div>
    </div>
    <div style="font-size:11px;color:var(--muted);text-align:center">Подсказка: если поднять «Скорость» > 10%, ваш рисунок начнёт плавно вращаться!</div>
  </div>

  <div class="card">
    <div class="sec-hdr"><span>Сохранённые пресеты в памяти лампы</span></div>
    <div class="pre-grid" id="pre-grid"></div>
  </div>
</div>

<!-- ==================== ВКЛАДКА 3: WI-FI МАСТЕР & GITHUB CLOUD ==================== -->
<div id="tab-wifi" class="tab-page">
  <div class="card">
    <div class="sec-hdr"><span>Текущее подключение</span><span id="w-status-badge" style="color:var(--neon)">AP</span></div>
    <div class="grid2" style="margin-bottom:10px">
      <div class="stat"><div class="stat-l">Домашняя сеть</div><div class="stat-v" id="w-ssid">Не подкл.</div></div>
      <div class="stat"><div class="stat-l">IP / mDNS адрес</div><div class="stat-v" id="w-ip">192.168.4.1</div></div>
      <div class="stat"><div class="stat-l">Сигнал Wi-Fi</div><div class="stat-v" id="w-rssi">-- дБм</div></div>
      <div class="stat"><div class="stat-l">Облако GitHub</div><div class="stat-v" id="w-mqtt">Ожидание Wi-Fi</div></div>
    </div>
    <label class="chk">
      <input type="checkbox" id="chk-autoap" checked onchange="saveSysCfg()">
      <span>Авто-скрывать точку Monster-Lamp через 3 мин после входа в домашний Wi-Fi (5 быстрых касаний по банке включают её снова!)</span>
    </label>
  </div>

  <div class="card">
    <div class="sec-hdr">
      <span>Подключить / сменить Wi-Fi сеть</span>
      <button class="btn-xs" style="padding:5px 10px;color:var(--neon);font-size:11px" onclick="scanWifi()" id="btn-scan">🔍 Сканировать</button>
    </div>
    <div id="net-list" class="net-list">
      <div style="font-size:12px;color:var(--muted);text-align:center;padding:12px">Нажмите «Сканировать», чтобы увидеть все сети вокруг банки</div>
    </div>
    <div class="inp-wrap">
      <input class="inp" id="w-in-ssid" placeholder="Имя Wi-Fi сети (SSID)">
    </div>
    <div class="inp-wrap">
      <input class="inp" id="w-in-pass" type="password" placeholder="Пароль от Wi-Fi">
      <button class="eye-btn" onclick="togglePass()" type="button">👁</button>
    </div>
    <button class="btn-main" id="btn-w-conn" onclick="connectWifi()">Проверить и подключить</button>
    <div class="status-box" id="w-conn-box"></div>
  </div>

  <div class="card">
    <div class="sec-hdr"><span>Память сетей (до 3 роутеров/хотспотов)</span></div>
    <div id="saved-nets"></div>
    <button class="btn-danger" onclick="forgetAllWifi()">Сбросить все Wi-Fi сети (чистая настройка)</button>
  </div>

  <div class="card">
    <div class="sec-hdr"><span>Удалённый пульт для GitHub Pages</span></div>
    <div style="font-size:12px;color:var(--muted);line-height:1.45;margin-bottom:9px">
      Скопируйте секретный ключ вашей банки и вставьте его на вашем сайте GitHub Pages, чтобы мониторить и управлять банкой через 4G/LTE из любой точки мира:
    </div>
    <div class="cp-box" style="justify-content:space-between;margin-bottom:8px">
      <code id="cloud-key" style="color:var(--neon);font-size:14px;font-weight:900">ML------</code>
      <button class="btn-s" onclick="copyKey()">Копировать ключ</button>
    </div>
    <button class="btn-main" style="margin-bottom:8px" onclick="openGithubCloud()">🚀 Открыть сайт GitHub Pages (автопривязка в 1 клик)</button>
    <label class="chk">
      <input type="checkbox" id="chk-cloud" checked onchange="saveSysCfg()">
      <span>Разрешить удалённую телеметрию и управление (MQTT Cloud)</span>
    </label>
  </div>
</div>

<!-- ==================== ВКЛАДКА 4: СИСТЕМА, МОНИТОРИНГ & OTA ==================== -->
<div id="tab-sys" class="tab-page">
  <div class="card">
    <div class="sec-hdr"><span>Диагностика внутри банки</span></div>
    <div class="grid2">
      <div class="stat"><div class="stat-l">Температура чипа</div><div class="stat-v" id="sys-temp">-- °C</div></div>
      <div class="stat"><div class="stat-l">Время работы</div><div class="stat-v" id="sys-up">--</div></div>
      <div class="stat"><div class="stat-l">Последнее касание</div><div class="stat-v" id="sys-lt">нет</div></div>
      <div class="stat"><div class="stat-l">Заряд АКБ (ADC)</div><div class="stat-v" id="sys-bat">Выкл</div></div>
    </div>
  </div>

  <div class="card">
    <div class="sec-hdr"><span>Питание и защита</span></div>
    <div class="sl-wrap">
      <div class="sl-top"><span>Лимит тока светодиодов</span><b id="lbl-ma">500 мА</b></div>
      <input type="range" id="sl-ma" min="150" max="900" step="25" value="500" onchange="saveSysCfg()">
    </div>
    <label class="chk"><input type="checkbox" id="chk-ka" checked onchange="saveSysCfg()"><span>Импульс Keep-Alive (удерживать Power Bank от сна)</span></label>
    <label class="chk"><input type="checkbox" id="chk-led" checked onchange="saveSysCfg()"><span>Мигать синим LED на плате при касании TTP223</span></label>
    <label class="chk"><input type="checkbox" id="chk-adc" onchange="saveSysCfg()"><span>Вольтметр АКБ на GPIO1 (делитель 2×100 кОм)</span></label>
    <button class="btn-danger" onclick="deepOff()">Глубокое выключение на хранение (0 мА)</button>
  </div>

  <div class="card">
    <div class="sec-hdr"><span>Обновление прошивки по Wi-Fi (OTA .bin)</span></div>
    <input type="file" id="ota-file" accept=".bin" class="inp" style="padding-right:12px;margin-bottom:8px">
    <button class="btn-main" id="ota-btn" onclick="uploadOta()">Загрузить новую прошивку (.bin)</button>
  </div>
</div>

<!-- Нижнее меню навигации -->
<nav class="nav">
  <button class="nav-btn active" id="nav-light" onclick="switchTab('light')"><span>⚡</span><span>Свет</span></button>
  <button class="nav-btn" id="nav-studio" onclick="switchTab('studio')"><span>🎨</span><span>Студия</span></button>
  <button class="nav-btn" id="nav-wifi" onclick="switchTab('wifi')"><span>📶</span><span>Wi-Fi & Облако</span></button>
  <button class="nav-btn" id="nav-sys" onclick="switchTab('sys')"><span>🛠️</span><span>Система</span></button>
</nav>

<div class="toast" id="toast">Готово</div>

<script>
const EFFECTS = [
  {id:0,name:'Static',ico:'🟢'},{id:1,name:'Toxic',ico:'☣️'},{id:2,name:'Reactor',ico:'⚛️'},
  {id:3,name:'Lightning',ico:'⚡'},{id:4,name:'Fire',ico:'🔥'},{id:5,name:'Spectrum',ico:'🌈'},
  {id:6,name:'Heartbeat',ico:'💚'},{id:7,name:'Sleep',ico:'🌙'},{id:8,name:'Aurora',ico:'🌌'},
  {id:9,name:'16-LED Студия',ico:'🎨'}
];
const SWATCHES = ['#39ff14','#00ff8c','#aa00ff','#ff146e','#ff8200','#00c3ff','#ff5500','#ffffff'];

let state = {
  on:true,fx:1,bri:170,spd:128,top:'#39ff14',bot:'#14c800',split:false,tmr:0,
  maxMa:500,ka:true,led:true,adc:false,autoAp:true,cloud:true,presets:[0,0,0,0],
  pix:Array(16).fill('39ff14').join(',')
};
let sendTimer = null;

function switchTab(t) {
  ['light','studio','wifi','sys'].forEach(id => {
    document.getElementById('tab-' + id).className = (id === t) ? 'tab-page active' : 'tab-page';
    document.getElementById('nav-' + id).className = (id === t) ? 'nav-btn active' : 'nav-btn';
  });
}

function toast(m) {
  const el = document.getElementById('toast');
  el.textContent = m; el.classList.add('show');
  setTimeout(() => el.classList.remove('show'), 1900);
}

function initUI() {
  document.getElementById('fx-grid').innerHTML = EFFECTS.map(e =>
    `<button class="fx-btn" id="fx-${e.id}" onclick="selectFx(${e.id})"><i>${e.ico}</i><span>${e.name}</span></button>`
  ).join('');
  document.getElementById('swatches').innerHTML = SWATCHES.map(c =>
    `<div class="sw" style="background:${c}" onclick="pickSwatch('${c}')"></div>`
  ).join('');
  buildStudioRings();
  renderPresets();
  fetchState();
  setInterval(fetchState, 2000);
  requestAnimationFrame(animateCan);
}

function buildStudioRings() {
  ['top','bot'].forEach((which, ringIdx) => {
    const svg = document.getElementById('svg-ring-' + which);
    let h = '<circle cx="60" cy="60" r="40" fill="none" stroke="#1b2b1b" stroke-width="10"/>';
    for (let i = 0; i < 8; i++) {
      const ang = (i / 8) * Math.PI * 2 - Math.PI / 2;
      const cx = (60 + 40 * Math.cos(ang)).toFixed(1);
      const cy = (60 + 40 * Math.sin(ang)).toFixed(1);
      const idx = ringIdx * 8 + i;
      h += `<circle class="led-dot" id="s-led-${idx}" cx="${cx}" cy="${cy}" r="10.5" fill="#39ff14" onclick="paintLed(${idx})"/>`;
    }
    svg.innerHTML = h;
  });
}

function paintLed(idx) {
  const hex = document.getElementById('studio-brush').value.substring(1);
  const arr = (state.pix || '').split(',');
  while (arr.length < 16) arr.push('39ff14');
  arr[idx] = hex;
  state.pix = arr.join(',');
  state.fx = 9;
  updateStudioDots();
  queueSend({fx: 9, pix: idx + ':' + hex});
}

function fillStudioRing(ringIdx) {
  const hex = document.getElementById('studio-brush').value.substring(1);
  const arr = (state.pix || '').split(',');
  while (arr.length < 16) arr.push('39ff14');
  for (let i = 0; i < 8; i++) arr[ringIdx * 8 + i] = hex;
  state.pix = arr.join(',');
  state.fx = 9;
  updateStudioDots();
  queueSend({fx: 9, pixfill: ringIdx + ':' + hex});
}

function updateStudioDots() {
  const arr = (state.pix || '').split(',');
  for (let i = 0; i < 16; i++) {
    const el = document.getElementById('s-led-' + i);
    if (el && arr[i]) el.setAttribute('fill', '#' + arr[i]);
  }
}

function renderPresets() {
  let h = '';
  for (let i = 0; i < 4; i++) {
    const cls = (state.presets && state.presets[i]) ? 'btn-s saved' : 'btn-s';
    h += `<div class="pre-col"><button class="${cls}" onclick="loadPreset(${i})">#${i+1}</button><button class="btn-xs" onclick="savePreset(${i})">СОХР</button></div>`;
  }
  document.getElementById('pre-grid').innerHTML = h;
}

function fmtUptime(s) {
  if (!s) return '0м';
  const h = Math.floor(s / 3600), m = Math.floor((s % 3600) / 60);
  return h > 0 ? `${h}ч ${m}м` : `${m}м ${s%60}с`;
}

function applyState(d) {
  state = Object.assign(state, d);
  const pb = document.getElementById('pwr-btn');
  pb.textContent = state.on ? 'ВКЛЮЧЕНО' : 'ВЫКЛЮЧЕНО';
  pb.className = state.on ? 'pwr-btn' : 'pwr-btn off';

  EFFECTS.forEach(e => {
    const b = document.getElementById('fx-' + e.id);
    if (b) b.className = (e.id === state.fx) ? 'fx-btn active' : 'fx-btn';
  });
  document.getElementById('fx-lbl').textContent = (EFFECTS[state.fx] || EFFECTS[0]).name;

  document.getElementById('sl-bri').value = state.bri;
  document.getElementById('lbl-bri').textContent = Math.round(state.bri * 100 / 255) + '%';
  document.getElementById('sl-spd').value = state.spd;
  document.getElementById('lbl-spd').textContent = Math.round(state.spd * 100 / 255) + '%';

  document.getElementById('cp-top').value = state.top;
  document.getElementById('cp-bot').value = state.bot;
  document.getElementById('chk-split').checked = !!state.split;
  document.getElementById('cp-bot-box').style.display = state.split ? 'flex' : 'none';

  const totalMa = (d.ledMa || 18) + 68;
  document.getElementById('st-ma').textContent = totalMa + ' мА';
  document.getElementById('st-hrs').textContent = '~' + (1985 / Math.max(35, totalMa)).toFixed(1) + ' ч';
  document.getElementById('st-tmr').textContent = d.tmrRem > 0 ? (Math.ceil(d.tmrRem / 60) + ' м') : 'ВЫКЛ';
  document.getElementById('st-tch').textContent = (d.touches || 0) + ' раз';

  const vals = [0,15,30,60,120];
  document.querySelectorAll('#tmr-pills .pill').forEach((p, i) => p.className = (vals[i] === state.tmr) ? 'pill active' : 'pill');

  // Верхние индикаторы Wi-Fi и температуры
  const wDot = document.getElementById('wifi-dot');
  const wChip = document.getElementById('wifi-chip');
  if (d.staOk) {
    wDot.className = 'dot';
    wChip.textContent = d.staSsid;
    document.getElementById('setup-banner').classList.remove('show');
  } else {
    wDot.className = 'dot warn';
    wChip.textContent = 'Monster-Lamp AP';
    if ((d.savedCount || 0) === 0) document.getElementById('setup-banner').classList.add('show');
  }

  if (d.tempC !== undefined) {
    document.getElementById('temp-chip').textContent = d.tempC.toFixed(1) + '°C';
    document.getElementById('sys-temp').textContent = d.tempC.toFixed(1) + ' °C';
  }
  document.getElementById('sys-up').textContent = fmtUptime(d.uptime);
  document.getElementById('sys-lt').textContent = (d.touches > 0) ? (d.lastTouchAgo + ' с назад') : 'не было';
  document.getElementById('sys-bat').textContent = (state.adc && d.batV > 1) ? `${d.batPct}% (${d.batV.toFixed(2)}В)` : 'Выкл';

  document.getElementById('w-ssid').textContent = d.staOk ? d.staSsid : 'Не подключено';
  document.getElementById('w-ip').textContent = d.staOk ? d.staIp : '192.168.4.1';
  document.getElementById('w-rssi').textContent = d.staOk ? (d.rssi + ' дБм') : 'Локально';
  document.getElementById('w-mqtt').textContent = d.mqttOk ? 'ONLINE 🟢' : (d.staOk ? 'Подключение...' : 'Нет интернета');
  document.getElementById('w-status-badge').textContent = d.staOk ? (d.apOn ? 'STA + AP' : 'ДОМАШНИЙ WI-FI') : 'ТОЧКА ДОСТУПА AP';

  if (d.key) document.getElementById('cloud-key').textContent = d.key;
  document.getElementById('chk-autoap').checked = !!state.autoAp;
  document.getElementById('chk-cloud').checked = !!state.cloud;
  document.getElementById('sl-ma').value = state.maxMa;
  document.getElementById('lbl-ma').textContent = state.maxMa + ' мА';
  document.getElementById('chk-ka').checked = !!state.ka;
  document.getElementById('chk-led').checked = !!state.led;
  document.getElementById('chk-adc').checked = !!state.adc;

  updateStudioDots();
  renderPresets();
  if (d.savedNets) renderSavedNets(d.savedNets, d.staSsid);
}

function renderSavedNets(arr, activeSsid) {
  const box = document.getElementById('saved-nets');
  const valid = arr.map((s, idx) => ({s, idx})).filter(x => x.s && x.s.length > 0);
  if (!valid.length) {
    box.innerHTML = '<div style="font-size:12px;color:var(--muted);margin-bottom:6px">Сохранённых сетей пока нет</div>';
    return;
  }
  box.innerHTML = valid.map(x => `
    <div class="saved-slot">
      <span><b>${x.s}</b> ${x.s === activeSsid ? '<span class="net-tag">Активна</span>' : ''}</span>
      <button class="btn-xs" style="color:#ff7b7b;padding:4px 8px" onclick="forgetSlot(${x.idx})">Удалить</button>
    </div>
  `).join('');
}

async function fetchState() {
  try {
    const r = await fetch('/api/state');
    const d = await r.json();
    if (!sendTimer) applyState(d);
  } catch (e) {
    document.getElementById('wifi-dot').className = 'dot off';
  }
}

function queueSend(params) {
  if (sendTimer) clearTimeout(sendTimer);
  sendTimer = setTimeout(async () => {
    const qs = new URLSearchParams(params).toString();
    sendTimer = null;
    try {
      const r = await fetch('/api/set?' + qs, {method:'POST'});
      applyState(await r.json());
    } catch (e) {}
  }, 55);
}

function togglePower() { state.on = !state.on; queueSend({on: state.on ? 1 : 0}); }
function selectFx(id) { state.fx = id; state.on = true; queueSend({on:1, fx:id}); }
function onSlider() {
  state.bri = +document.getElementById('sl-bri').value;
  state.spd = +document.getElementById('sl-spd').value;
  document.getElementById('lbl-bri').textContent = Math.round(state.bri * 100 / 255) + '%';
  document.getElementById('lbl-spd').textContent = Math.round(state.spd * 100 / 255) + '%';
  queueSend({bri:state.bri, spd:state.spd});
}
function pickSwatch(hex) {
  document.getElementById('cp-top').value = hex;
  document.getElementById('studio-brush').value = hex;
  if (!state.split) document.getElementById('cp-bot').value = hex;
  if (state.fx !== 0 && state.fx !== 2 && state.fx !== 6) state.fx = 0;
  onColor();
}
function onColor() {
  state.top = document.getElementById('cp-top').value;
  state.bot = document.getElementById('cp-bot').value;
  state.split = document.getElementById('chk-split').checked;
  document.getElementById('cp-bot-box').style.display = state.split ? 'flex' : 'none';
  queueSend({top:state.top.substring(1), bot:state.bot.substring(1), split:state.split?1:0, fx:state.fx});
}
function setTimer(m) { state.tmr = m; queueSend({tmr:m}); toast(m ? `Таймер: ${m} мин` : 'Таймер выключен'); }
function saveSysCfg() {
  state.maxMa = +document.getElementById('sl-ma').value;
  state.ka = document.getElementById('chk-ka').checked;
  state.led = document.getElementById('chk-led').checked;
  state.adc = document.getElementById('chk-adc').checked;
  state.autoAp = document.getElementById('chk-autoap').checked;
  state.cloud = document.getElementById('chk-cloud').checked;
  document.getElementById('lbl-ma').textContent = state.maxMa + ' мА';
  queueSend({maxMa:state.maxMa, ka:state.ka?1:0, led:state.led?1:0, adc:state.adc?1:0, autoAp:state.autoAp?1:0, cloud:state.cloud?1:0});
  toast('Настройки сохранены');
}

async function savePreset(s) { await fetch('/api/preset?save='+s,{method:'POST'}); toast('Пресет #'+(s+1)+' сохранён'); fetchState(); }
async function loadPreset(s) { const r=await fetch('/api/preset?load='+s,{method:'POST'}); applyState(await r.json()); toast('Пресет #'+(s+1)); }

// ==================== ЖИВОЙ СКАНЕР И МАСТЕР WI-FI ====================
async function scanWifi() {
  const btn = document.getElementById('btn-scan');
  const list = document.getElementById('net-list');
  btn.textContent = '⏳ Поиск...';
  list.innerHTML = '<div style="font-size:12px;color:var(--neon);text-align:center;padding:14px">Сканируем эфир 2.4 ГГц вокруг банки...</div>';
  for (let attempt = 0; attempt < 10; attempt++) {
    try {
      const r = await fetch('/api/wifi/scan');
      const d = await r.json();
      if (!d.scanning && d.nets) {
        btn.textContent = '🔍 Сканировать';
        if (!d.nets.length) {
          list.innerHTML = '<div style="font-size:12px;color:var(--muted);text-align:center;padding:12px">Сети 2.4 ГГц не найдены (ESP32 не видит 5 ГГц — выберите 2.4G сеть роутера)</div>';
          return;
        }
        list.innerHTML = d.nets.map(n => {
          const bars = n.rssi > -60 ? '▂▄▆█' : (n.rssi > -72 ? '▂▄▆_' : (n.rssi > -82 ? '▂▄__' : '▂___'));
          const esc = n.ssid.replace(/'/g, "\\'");
          return `<div class="net-item" onclick="pickNet('${esc}')">
            <div class="net-name"><span>${n.enc ? '🔒' : '🔓'}</span><span>${n.ssid}</span>${n.active ? '<span class="net-tag">Подкл.</span>' : (n.saved ? '<span class="net-tag">В памяти</span>' : '')}</div>
            <div class="net-rssi">${bars} ${n.rssi}dBm</div>
          </div>`;
        }).join('');
        return;
      }
    } catch (e) {}
    await new Promise(res => setTimeout(res, 900));
  }
  btn.textContent = '🔍 Сканировать';
}

function pickNet(ssid) {
  document.getElementById('w-in-ssid').value = ssid;
  document.getElementById('w-in-pass').focus();
}
function togglePass() {
  const el = document.getElementById('w-in-pass');
  el.type = (el.type === 'password') ? 'text' : 'password';
}

async function connectWifi() {
  const ssid = document.getElementById('w-in-ssid').value.trim();
  const pass = document.getElementById('w-in-pass').value;
  if (!ssid) { toast('Выберите или введите сеть'); return; }

  const box = document.getElementById('w-conn-box');
  const btn = document.getElementById('btn-w-conn');
  box.style.display = 'block';
  box.className = 'status-box';
  box.innerHTML = `⏳ Подключаем банку к <b>${ssid}</b>...<br><span style="color:var(--muted)">Если телефон на секунду моргнёт Wi-Fi при смене радиоканала — подождите 5–8 сек.</span>`;
  btn.disabled = true;

  try {
    await fetch('/api/wifi/connect?ssid=' + encodeURIComponent(ssid) + '&pass=' + encodeURIComponent(pass), {method:'POST'});
  } catch (e) {}

  // Устойчивый опрос статуса во время переключения радиоканала ESP32
  for (let i = 0; i < 12; i++) {
    await new Promise(res => setTimeout(res, 1200));
    try {
      const r = await fetch('/api/wifi/status');
      const d = await r.json();
      if (d.state === 'connected') {
        btn.disabled = false;
        box.className = 'status-box';
        box.innerHTML = `✅ <b>Успешно подключено к ${d.ssid}!</b><br>Домашний адрес: <a href="http://${d.ip}" style="color:var(--neon)">http://${d.ip}</a> или <a href="http://monster.local" style="color:var(--neon)">http://monster.local</a><br>Облачный ключ GitHub активен: <b>${d.key}</b>`;
        fetchState();
        return;
      } else if (d.state === 'failed') {
        btn.disabled = false;
        box.className = 'status-box err';
        box.innerHTML = `❌ Не удалось подключиться к <b>${ssid}</b>. Проверьте пароль (и убедитесь, что это сеть 2.4 ГГц, а не 5 ГГц) и попробуйте снова.`;
        return;
      }
    } catch (e) {}
  }
  btn.disabled = false;
  box.innerHTML = `ℹ️ Запрос отправлен! Если ваш телефон уже переключился на домашний Wi-Fi — откройте <a href="http://monster.local" style="color:var(--neon)">http://monster.local</a>`;
}

async function forgetSlot(idx) {
  await fetch('/api/wifi/forget?slot=' + idx, {method:'POST'});
  toast('Сеть удалена из памяти');
  fetchState();
}
async function forgetAllWifi() {
  if (!confirm('Удалить все сохранённые Wi-Fi сети и оставить точку Monster-Lamp?')) return;
  await fetch('/api/wifi/forget?all=1', {method:'POST'});
  toast('Все Wi-Fi сети сброшены');
  fetchState();
}
function copyKey() {
  const k = document.getElementById('cloud-key').textContent;
  if (navigator.clipboard) navigator.clipboard.writeText(k);
  toast('Ключ ' + k + ' скопирован!');
}
function openGithubCloud() {
  const k = document.getElementById('cloud-key').textContent;
  window.open('https://kykichit.github.io/monster-lamp/#' + k, '_blank');
}
async function uploadOta() {
  const f = document.getElementById('ota-file').files[0];
  if (!f) { toast('Выберите .bin файл'); return; }
  document.getElementById('ota-btn').textContent = 'Загрузка... Ждите!';
  const fd = new FormData(); fd.append('update', f);
  try {
    const r = await fetch('/update',{method:'POST',body:fd});
    if (r.ok) { toast('Обновлено! Перезагрузка...'); setTimeout(()=>location.reload(), 5000); }
  } catch (e) { setTimeout(()=>location.reload(), 5000); }
}
async function deepOff() {
  if (!confirm('Усыпить лампу в 0 мА?')) return;
  await fetch('/api/deepoff',{method:'POST'});
  toast('Сон 0 мА активирован');
}

function animateCan(ts) {
  const claws = document.getElementById('claws');
  const tg = document.getElementById('top-glow');
  const ct = document.getElementById('cg-top');
  const cb = document.getElementById('cg-bot');
  if (!state.on) {
    claws.setAttribute('opacity','0.08'); tg.setAttribute('opacity','0');
  } else {
    const t = ts * 0.001 * (0.4 + state.spd / 110);
    const bOp = 0.28 + (state.bri / 255) * 0.72;
    let cT = state.top, cB = state.split ? state.bot : state.top, op = bOp;
    if (state.fx === 1) { cT='#39ff14'; cB='#11aa00'; op = bOp * (0.38 + 0.62 * (0.5 + 0.5*Math.sin(t*2.1))); }
    else if (state.fx === 2) { const w = Math.sin(t*2.8) > 0; cT = w ? state.top : '#0d2b0d'; cB = !w ? state.top : '#0d2b0d'; }
    else if (state.fx === 3) { op = (Math.sin(t*17)>0.92 || Math.sin(t*29)>0.95) ? 1 : 0.22; cT='#d8ffe2'; cB='#39ff14'; }
    else if (state.fx === 4) { cT='#ff5a00'; cB='#ff1e00'; op = bOp*(0.75+0.25*Math.sin(t*9)); }
    else if (state.fx === 5) { const h=(ts*0.05)%360; cT=`hsl(${h},100%,54%)`; cB=`hsl(${(h+55)%360},100%,50%)`; }
    else if (state.fx === 6) { const p=ts%1300; op = bOp * ((p<120||(p>210&&p<330))?1:0.28); }
    else if (state.fx === 7) { cT='#ff6a00'; cB='#e04800'; op = bOp*0.75; }
    else if (state.fx === 8) { cT=`hsl(${135+45*Math.sin(t*1.4)},95%,52%)`; cB=`hsl(${175+55*Math.cos(t*1.1)},95%,48%)`; }
    else if (state.fx === 9) { const a=(state.pix||'39ff14').split(','); cT='#'+(a[0]||'39ff14'); cB='#'+(a[8]||a[0]||'39ff14'); }
    ct.setAttribute('stop-color',cT); cb.setAttribute('stop-color',cB);
    claws.setAttribute('opacity',op.toFixed(2));
    tg.setAttribute('fill',cT); tg.setAttribute('opacity',(op*0.65).toFixed(2));
  }
  requestAnimationFrame(animateCan);
}
window.addEventListener('DOMContentLoaded', initUI);
</script>
</body>
</html>)rawliteral";
