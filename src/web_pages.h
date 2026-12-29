#pragma once
#include <pgmspace.h>

// =============================================================================
//  SHARED CSS
// =============================================================================
const char style_css[] PROGMEM = R"css(
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,Arial,sans-serif;background:#EEF2F7;color:#1A1A2E;font-size:14px;line-height:1.5}
header{background:linear-gradient(135deg,#1565C0 0%,#0D47A1 100%);color:#fff;padding:10px 16px;display:flex;align-items:center;gap:10px;position:sticky;top:0;z-index:50;box-shadow:0 2px 10px rgba(0,0,0,.3);flex-wrap:wrap}
nav{display:flex;gap:3px;flex-wrap:wrap;flex:1}
nav a{color:rgba(255,255,255,.8);text-decoration:none;padding:5px 8px;border-radius:5px;font-size:12px;transition:.15s}
nav a:hover,nav a.cur{background:rgba(255,255,255,.2);color:#fff}
.hdr-r{display:flex;align-items:center;gap:6px;margin-left:auto;font-size:12px;white-space:nowrap}
.dot{width:8px;height:8px;border-radius:50%;display:inline-block;background:#546E7A;flex-shrink:0}
.g{background:#69F0AE}.r{background:#FF5252}.y{background:#FFD740}.b{background:#42A5F5}
main{max-width:1200px;margin:0 auto;padding:16px}
.ptitle{font-size:17px;font-weight:700;color:#1565C0;margin-bottom:14px}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(340px,1fr));gap:14px}
.card{background:#fff;border-radius:10px;box-shadow:0 2px 8px rgba(0,0,0,.08);padding:16px;transition:box-shadow .2s}
.card:hover{box-shadow:0 4px 18px rgba(0,0,0,.13)}
.card-hdr{display:flex;align-items:center;justify-content:space-between;margin-bottom:10px}
.ctitle{font-weight:700;font-size:15px;cursor:pointer;transition:background .15s;padding:2px 4px;border-radius:4px}
.ctitle:hover{background:#E3F2FD;color:#1565C0}
.badge{padding:3px 9px;border-radius:20px;font-size:11px;font-weight:700}
.bon{background:#E8F5E9;color:#2E7D32}.boff{background:#FFEBEE;color:#C62828}.bman{background:#FFF3E0;color:#E65100}.bman-on{background:#FFF3E0;color:#E65100;border:1px solid #FFB74D}.bman-off{background:#FBE9E7;color:#BF360C;border:1px solid #FF8A65}
.brow{display:flex;gap:6px;flex-wrap:wrap;margin-bottom:10px}
.btn{border:none;padding:7px 12px;border-radius:6px;cursor:pointer;font-size:12px;font-weight:600;transition:.15s}
.btn:hover{filter:brightness(1.1)}.btn:disabled{opacity:.5;cursor:default}
.bon-b{background:#43A047;color:#fff}.boff-b{background:#E53935;color:#fff}.baut{background:#546E7A;color:#fff}
.bsave{background:#1565C0;color:#fff;width:100%;padding:9px;font-size:13px;border-radius:6px;margin-top:8px}
.bsync{background:#FB8C00;color:#fff}.bdanger{background:#B71C1C;color:#fff}.bwarn{background:#F9A825;color:#212121}
.bscan{background:#0288D1;color:#fff}
.slist{display:flex;flex-direction:column;gap:6px;margin-bottom:8px;max-height:500px;overflow-y:auto;padding-right:2px}
.si{border:1px solid #E3E8EF;border-radius:7px;padding:9px;min-height:auto;height:auto;overflow:visible}
.si.act{border-color:#90CAF9;background:#F0F7FF}
.shdr{display:flex;align-items:flex-start;gap:7px;margin-bottom:7px;font-size:11px;font-weight:700;color:#607D8B;text-transform:uppercase;flex-wrap:wrap}
.shdr label{display:flex;align-items:center;gap:4px;cursor:pointer;font-size:12px;font-weight:700;color:#1A1A2E;text-transform:none;white-space:nowrap}
.trow{display:flex;align-items:center;gap:8px;font-size:12px;margin-top:5px}
.trow .l{color:#90A4AE;font-weight:600;width:32px;flex-shrink:0}
.days{display:flex;gap:3px;margin-top:5px;flex-wrap:wrap}
.day{width:36px;height:36px;border-radius:4px;border:1px solid #CFD8DC;display:flex;align-items:center;justify-content:center;font-size:11px;font-weight:600;cursor:pointer;background:#FAFAFA;transition:.15s;user-select:none;padding:0;font-family:inherit;color:#1A1A2E;-webkit-appearance:none;appearance:none}
.day:hover{border-color:#90CAF9;background:#E3F2FD}
.day.on{background:#1565C0;color:#fff;border-color:#1565C0}
.day:focus-visible{outline:2px solid #1565C0;outline-offset:2px}
.mdays{display:flex;gap:2px;margin-top:5px;flex-wrap:wrap}
.mday{width:32px;height:32px;border-radius:3px;border:1px solid #CFD8DC;display:flex;align-items:center;justify-content:center;font-size:10px;font-weight:600;cursor:pointer;background:#FAFAFA;transition:.15s;user-select:none;padding:0;font-family:inherit;color:#1A1A2E;-webkit-appearance:none;appearance:none}
.mday:hover{border-color:#90CAF9;background:#E3F2FD}
.mday.on{background:#1565C0;color:#fff;border-color:#1565C0}
.mday:focus-visible{outline:2px solid #1565C0;outline-offset:2px}
.months{display:flex;gap:3px;margin-top:5px;flex-wrap:wrap}
.month{width:44px;height:36px;border-radius:4px;border:1px solid #CFD8DC;display:flex;align-items:center;justify-content:center;font-size:10px;font-weight:600;cursor:pointer;background:#FAFAFA;transition:.15s;user-select:none;padding:0;font-family:inherit;color:#1A1A2E;-webkit-appearance:none;appearance:none}
.month:hover{border-color:#90CAF9;background:#E3F2FD}
.month.on{background:#1565C0;color:#fff;border-color:#1565C0}
.month:focus-visible{outline:2px solid #1565C0;outline-offset:2px}
.sched-section{margin-top:4px;font-size:10px;font-weight:600;color:#90A4AE;text-transform:uppercase;margin-bottom:2px}
.night{font-size:10px;color:#0D47A1;background:#E3F2FD;padding:2px 6px;border-radius:4px;margin-left:auto;white-space:normal;word-break:break-word;max-width:100%;line-height:1.4;flex:1 1 auto;text-align:right}
.night.always{background:#E8F5E9;color:#2E7D32}
.trow input{flex:1;padding:5px 30px 5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:14px;font-family:monospace;background-color:#FAFAFA;background-image:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='%23546E7A' stroke-width='2'%3E%3Ccircle cx='12' cy='12' r='10'/%3E%3Cpath d='M12 6v6l4 2'/%3E%3C/svg%3E");background-repeat:no-repeat;background-position:right 8px center;background-size:16px 16px;min-width:0}
.trow input:focus{outline:none;border-color:#1565C0;box-shadow:0 0 0 3px rgba(21,101,192,.15);background-color:#fff}
.tfmt{font-size:14px;font-weight:400;color:#546E7A;white-space:nowrap}
.ibar{display:grid;grid-template-columns:repeat(auto-fill,minmax(160px,1fr));gap:8px;margin-bottom:16px}
.ibox{background:#fff;border-radius:8px;padding:12px;box-shadow:0 1px 4px rgba(0,0,0,.07)}
.ibox .l{font-size:11px;color:#90A4AE;text-transform:uppercase;font-weight:600}
.ibox .v{font-size:15px;font-weight:700;color:#1A1A2E;margin-top:2px}
.fcrd{max-width:600px}
.fg{margin-bottom:14px}
.fg label{display:block;font-size:11px;font-weight:700;color:#607D8B;margin-bottom:5px;text-transform:uppercase;letter-spacing:.4px}
.fg input,.fg select{width:100%;padding:9px 12px;border:1px solid #CFD8DC;border-radius:7px;font-size:14px;background:#FAFAFA}
.fg input:focus,.fg select:focus{outline:none;border-color:#1565C0;box-shadow:0 0 0 3px rgba(21,101,192,.15);background:#fff}
.fg input::placeholder{color:#B0BEC5;opacity:1;font-weight:400}
.fg input::-webkit-input-placeholder{color:#B0BEC5}
.fg input::-moz-placeholder{color:#B0BEC5;opacity:1}
.fg small{display:block;margin-top:4px;font-size:11px;color:#90A4AE}
.input-row{display:flex;gap:8px}
.input-row input{flex:1;min-width:0}
.alert{border-radius:7px;padding:11px 14px;font-size:13px;margin-bottom:14px}
.aw{background:#FFF8E1;border-left:4px solid #F9A825;color:#5D4037}
.ai{background:#E3F2FD;border-left:4px solid #1565C0;color:#0D47A1}
hr{border:none;border-top:1px solid #ECEFF1;margin:14px 0}
.netlist{margin-top:10px;display:none}
.net-hdr{font-size:11px;font-weight:700;color:#607D8B;text-transform:uppercase;margin-bottom:6px}
.netitem{display:flex;align-items:center;gap:8px;padding:8px 10px;border:1px solid #E3E8EF;border-radius:7px;cursor:pointer;margin-bottom:5px;background:#FAFAFA;transition:.15s}
.netitem:hover{background:#EEF2F7;border-color:#90CAF9}
.netitem .ns{flex:1;font-size:13px;font-weight:600;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.netitem .nr{font-size:11px;color:#90A4AE;white-space:nowrap}
.bars{display:inline-flex;align-items:flex-end;gap:2px;height:14px}
.bar{width:4px;border-radius:1px;background:#CFD8DC}
.bar.on{background:#43A047}
#toast{position:fixed;bottom:22px;left:50%;transform:translateX(-50%) translateY(80px);background:#323232;color:#fff;padding:10px 20px;border-radius:8px;font-size:13px;transition:transform .28s;z-index:999;pointer-events:none;box-shadow:0 4px 16px rgba(0,0,0,.3);min-width:180px;text-align:center}
#toast.show{transform:translateX(-50%) translateY(0)}
#toast.ok{background:#2E7D32}#toast.er{background:#C62828}
@media(max-width:500px){.grid{grid-template-columns:1fr}.ibar{grid-template-columns:1fr}.input-row{flex-direction:column}.day{width:34px;height:34px;font-size:10px}.mday{width:30px;height:30px;font-size:9px}.month{width:40px;height:34px;font-size:9px}}
@media(max-width:768px){
  nav{flex:1 1 100%}
  .grid{grid-template-columns:minmax(0,1fr)}
  .card{min-width:0;max-width:100%}
  #grid .card{display:flex;flex-direction:column}
  .card-hdr{flex-wrap:wrap;gap:6px;order:1}
  #grid .brow{order:2}
  #grid .slist{order:4;margin-bottom:0}
  .slist+div{order:3;flex-wrap:wrap!important;margin-top:0!important;margin-bottom:10px!important}
  .slist+div>.btn{flex:1 1 0!important;min-width:0!important;overflow-wrap:anywhere}
  #pins>div[style*="display:flex"],#btnInfo>div[style*="display:flex"],#sensorList>div[style*="display:flex"]{flex-wrap:wrap!important;gap:6px 10px!important}
  #pins>div[style*="display:flex"]>span,#btnInfo>div[style*="display:flex"]>span,#sensorList>div[style*="display:flex"]>span{flex:1 1 auto!important;min-width:0!important}
  #pins>div[style*="display:flex"]>span:first-child,#btnInfo>div[style*="display:flex"]>span:first-child,#sensorList>div[style*="display:flex"]>span:first-child{flex:1 1 100%!important;min-width:0!important}
  #pins>div[style*="display:flex"]>button{flex:1 1 auto!important}
  #sensorList>div[id^="cal_"]>div[style*="display:grid"]{grid-template-columns:1fr!important}
  #conditionList>div[style*="display:flex"]{flex-wrap:wrap!important;gap:6px!important}
  #conditionList .cond-left{flex:1 1 calc(100% - 30px)!important;min-width:0!important}
  #conditionList .cond-op,#conditionList .cond-right,#conditionList .cond-val{flex:1 1 100%!important;width:100%!important;min-width:0!important}
  #conditionList>div[style*="display:flex"]>button{margin-left:auto!important}
  .fcrd table{table-layout:fixed;width:100%}
  .fcrd td,.fcrd th{word-break:break-word;overflow-wrap:anywhere}
  #webPass,#webPass2{max-width:100%!important;width:100%!important}
}
)css";

// =============================================================================
//  INDEX PAGE
// =============================================================================
const char index_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Relays</title>
<link rel="stylesheet" href="/style.css"></head><body>
<header>
<nav>
<a href="/" class="cur">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle">Relay Controls &amp; Schedules</p>
<div class="grid" id="grid"></div>
</main>
<div id="toast"></div>
<script>
const D=['Sun','Mon','Tue','Wed','Thu','Fri','Sat'];
const M=['Jan','Feb','Mar','Apr','May','Jun','Jul','Aug','Sep','Oct','Nov','Dec'];

function toast(m,ok=true){
  const t=document.getElementById('toast');
  if(!t) return;
  t.textContent=m;
  t.className='show '+(ok?'ok':'er');
  clearTimeout(t._t);
  t._t=setTimeout(()=>t.className='',3000);
}

function fetchWithTimeout(url, options = {}, timeout = 10000) {
  const controller = new AbortController();
  const signal = controller.signal;
  const timer = setTimeout(() => controller.abort(), timeout);
  const opts = Object.assign({}, options, {signal: signal});
  return fetch(url, opts).then(
    response => { clearTimeout(timer); return response; },
    error => { clearTimeout(timer); throw error; }
  );
}

function tick(){
  if(tick._inflight) return;
  tick._inflight = true;
  fetchWithTimeout('/api/time').then(r=>{if(!r.ok) throw new Error('HTTP '+r.status);return r.json();}).then(d=>{
    tick._inflight = false;
    if(!d || typeof d !== 'object') return;
    const clkEl = document.getElementById('clk');
    if(clkEl) clkEl.textContent = (typeof d.time === 'string' && d.time) ? d.time : '--:--:--';
    const de = document.getElementById('date');
    if(de){
      const wk = (typeof d.weekday === 'string' && d.weekday) ? d.weekday + ' ' : '';
      const dt = (typeof d.date === 'string' && d.date) ? d.date : '--/--/----';
      de.textContent = wk + dt;
    }
    const w=document.querySelector('.wd'),t=document.querySelector('.td');
    if(w)w.className='dot '+(d.wifi?'g':'r');
    if(t){
      let tc='y';
      const auth = (typeof d.authority === 'string' && d.authority) ? d.authority : d.timeSource;
      if(auth==='ntp'){
        tc = (d.authorityStale === true) ? 'y' : 'g';
      }
      else if(auth==='browser')tc='y';
      else if(auth==='ds3231')tc='g';
      else if(auth==='internal_rtc')tc='y';
      else if(auth==='rtc')tc=(d.rtcPresent === true) ? 'g' : 'y';
      else tc='y';
      t.className='dot '+tc;
    }
  }).catch(()=>{ tick._inflight = false; });
}
setInterval(tick,1000);tick();

const NS=8;
let relays=[],busyCount=0;
let loadInFlight = false;
let pendingLoad = false;
let forceRenderNext = false;
let editingRelay = -1;
let editingInput = null;
let editSuppressBlur = false;
let savingRelays = {};
let nameEditSeq = {};

function escapeHtml(text) {
  const div = document.createElement('div');
  div.textContent = text;
  return div.innerHTML;
}

function utf8ByteLen(str){
  if(typeof str !== 'string') return 0;
  try {
    if(typeof TextEncoder !== 'undefined') return new TextEncoder().encode(str).length;
  } catch(e) {}
  let n = 0;
  for(let i = 0; i < str.length; i++){
    const c = str.charCodeAt(i);
    if(c < 0x80) n += 1;
    else if(c < 0x800) n += 2;
    else if(c >= 0xD800 && c <= 0xDBFF) { n += 4; i++; }
    else n += 3;
  }
  return n;
}

function clampUtf8Bytes(str, maxBytes){
  if(typeof str !== 'string') return '';
  if(maxBytes <= 0) return '';
  let bytes = 0;
  let out = '';
  for(let i = 0; i < str.length; i++){
    const c = str.charCodeAt(i);
    let step;
    if(c < 0x80){ step = 1; }
    else if(c < 0x800){ step = 2; }
    else if(c >= 0xD800 && c <= 0xDBFF){
      if(i + 1 < str.length){
        const c2 = str.charCodeAt(i + 1);
        if(c2 >= 0xDC00 && c2 <= 0xDFFF){ step = 4; }
        else { step = 3; }
      } else { step = 3; }
    } else { step = 3; }
    if(bytes + step > maxBytes) break;
    bytes += step;
    if(step === 4){ out += str[i] + str[i+1]; i++; }
    else out += str[i];
  }
  return out;
}

function requestLoad(){
  if(busyCount > 0){ pendingLoad = true; return; }
  load();
}

function ensure12(arr, fill){
  const out = [];
  const f = (typeof fill === 'number') ? fill : 0;
  for (let i = 0; i < 12; i++) {
    out.push((arr && typeof arr[i] === 'number') ? arr[i] : f);
  }
  return out;
}

function ensurePerMonth(sc){
  if (!sc || typeof sc !== 'object') return;
  const legacyDays = (typeof sc.days === 'number') ? (sc.days & 0x7F) : 0;
  const legacyMd   = (typeof sc.monthDays === 'number') ? (sc.monthDays & 0x7FFFFFFF) : 0;
  if (!Array.isArray(sc.daysByMonth) || sc.daysByMonth.length !== 12) {
    sc.daysByMonth = ensure12(null, legacyDays);
  } else {
    sc.daysByMonth = ensure12(sc.daysByMonth, 0);
  }
  if (!Array.isArray(sc.monthDaysByMonth) || sc.monthDaysByMonth.length !== 12) {
    sc.monthDaysByMonth = ensure12(null, legacyMd);
  } else {
    sc.monthDaysByMonth = ensure12(sc.monthDaysByMonth, 0);
  }
  if (typeof sc.editMonth !== 'number' || sc.editMonth < 0 || sc.editMonth > 11) {
    let em = 0;
    const mm = (typeof sc.monthMask === 'number' ? sc.monthMask : 0) & 0x0FFF;
    for (let m = 0; m < 12; m++) {
      if (mm & (1 << m)) { em = m; break; }
    }
    sc.editMonth = em;
  }
}

function monthDayBitsForWeekdayInMonth(dayIdx, monthIdx){
  const y = new Date().getFullYear();
  const dim = new Date(y, monthIdx + 1, 0).getDate();
  let bits = 0;
  for (let d = 1; d <= dim; d++) {
    if (new Date(y, monthIdx, d).getDay() === dayIdx) bits |= (1 << (d - 1));
  }
  return bits >>> 0;
}

function markDirty(ri){
  if (relays[ri]) relays[ri]._dirty = true;
}

function applyPatternToAllSelectedMonths(ri, si){
  if (!relays[ri] || !Array.isArray(relays[ri].schedules)) return;
  const sc = relays[ri].schedules[si];
  if (!sc) return;
  ensurePerMonth(sc);
  const em = sc.editMonth;
  const d  = (sc.daysByMonth[em] || 0) & 0x7F;
  const md = (sc.monthDaysByMonth[em] || 0) & 0x7FFFFFFF;
  const mm = (typeof sc.monthMask === 'number' ? sc.monthMask : 0) & 0x0FFF;
  for (let m = 0; m < 12; m++) {
    if (mm & (1 << m)) {
      sc.daysByMonth[m] = d;
      sc.monthDaysByMonth[m] = md;
    }
  }
  markDirty(ri);
  toast('Pattern applied to all selected months');
  if (typeof render === 'function') render();
}

function badgeFor(r){
  if (r.maxTime) return {sl:'MAX TIME', sc:'bman-off'};
  if (r.override) return {sl:'BUTTON ON', sc:'bman-on'};
  if (r.forceOff) return {sl:'BUTTON OFF', sc:'bman-off'};
  if (r.manual) return r.state ? {sl:'MANUAL ON', sc:'bman-on'} : {sl:'MANUAL OFF', sc:'bman-off'};
  return r.state ? {sl:'AUTO ON', sc:'bon'} : {sl:'AUTO OFF', sc:'boff'};
}
function updateStatusInPlace(){
  relays.forEach((r,i)=>{
    if(!r || r.hidden) return;
    const b = document.getElementById('badge_'+i);
    if(b){ const st=badgeFor(r); if(b.textContent!==st.sl) b.textContent=st.sl; if(b.className!=='badge '+st.sc) b.className='badge '+st.sc; }
    if(editingRelay !== i){
      const dn = r.name || ('Relay '+(i+1));
      const nm = document.getElementById('name_'+i);
      if(nm && nm.textContent!==dn) nm.textContent=dn;
      const sb = document.querySelector('#card_'+i+' .bsave');
      if(sb && !savingRelays[i]){ const w='\uD83D\uDCBE Save '+dn; if(sb.textContent!==w) sb.textContent=w; }
    }
  });
}
function load(forceRender){
  if(forceRender) forceRenderNext = true;
  if(busyCount > 0){ if(forceRender) pendingLoad = true; return; }
  if(loadInFlight){ if(forceRender) pendingLoad = true; return; }
  loadInFlight = true;
  const g = document.getElementById('grid');
  fetchWithTimeout('/api/relays').then(r=>r.json()).then(d=>{
    loadInFlight = false;
    if(!Array.isArray(d)){toast('Load error',false);if(g && (!Array.isArray(relays) || relays.length === 0))g.innerHTML='';return;}
    d=d.filter(r=>r&&typeof r==='object');
    d.forEach(r=>{
      if(!Array.isArray(r.schedules))r.schedules=[];
      r.schedules=r.schedules.filter(s=>s&&typeof s==='object');
      if(r.schedules.length > NS) r.schedules = r.schedules.slice(0, NS);
      while(r.schedules.length<NS)r.schedules.push({startHour:0,startMinute:0,startSecond:0,stopHour:0,stopMinute:0,stopSecond:0,enabled:false,days:0,monthDays:0,monthMask:0,daysByMonth:ensure12(null,0),monthDaysByMonth:ensure12(null,0),editMonth:0});
      r.schedules.forEach(function(sc){ ensurePerMonth(sc); });
    });
    // Keep local schedule edits that are not saved yet
    const dirtySchedules = {};
    if (Array.isArray(relays)) {
      relays.forEach((r, i) => {
        if (r && r._dirty) dirtySchedules[i] = r.schedules;
      });
    }
    relays = d;
    Object.keys(dirtySchedules).forEach((k) => {
      const i = parseInt(k, 10);
      if (relays[i]) {
        relays[i].schedules = dirtySchedules[i];
        relays[i]._dirty = true;
      }
    });
    relays.forEach(function(r){
      if (r && Array.isArray(r.schedules)) r.schedules.forEach(function(sc){ ensurePerMonth(sc); });
    });
    const vc = relays.filter(r => r && !r.hidden).length;
    const rc = g ? g.querySelectorAll('.card[id^="card_"]').length : 0;
    const needFull = forceRenderNext || !g || g.children.length === 0 || (vc !== rc) || relays.some((r, i) => {
      const hc = !!document.getElementById('card_' + i);
      return r.hidden ? hc : !hc;
    });
    forceRenderNext = false;
    if(needFull) render(); else updateStatusInPlace();
    if(pendingLoad && busyCount === 0){ pendingLoad = false; load(); }
  }).catch(()=>{
    loadInFlight = false;
    toast('Load error',false);
    if(g && (!Array.isArray(relays) || relays.length === 0)) g.innerHTML='';
    if(pendingLoad && busyCount === 0){ pendingLoad = false; load(); }
  });
}

function toTS(h,m,s){return String(h).padStart(2,'0')+':'+String(m).padStart(2,'0')+':'+String(s).padStart(2,'0');}
// Click on hh, mm or ss selects just that pair, so typing overwrites it
function pickPart(el){
  const p = Math.min(2, Math.floor(el.selectionStart / 3));
  el.setSelectionRange(p*3, p*3+2);
}
function setAllDay(ri,si,on){
  relays[ri].schedules[si].allDay = on;
  markDirty(ri);
  render();
}
function fromTS(v){const p=(v||'00:00:00').split(':');return{h:parseInt(p[0])||0,m:parseInt(p[1])||0,s:parseInt(p[2])||0};}

function dayMaskToStr(d){
  if(d === undefined || d === null) d = 0x7F;
  d = d & 0x7F;
  if(d===0x7F) return 'Everyday';
  if(d===0) return 'None';
  let s='';
  for(let i=0;i<7;i++) if(d&(1<<i)) s+=D[i]+' ';
  return s.trim()||'None';
}

function monthDayMaskToStr(md){
  let v = (md === undefined || md === null) ? 0x7FFFFFFF : md;
  v = v & 0x7FFFFFFF;
  if(v === 0) return 'None';
  if(v === 0x7FFFFFFF) return 'All month days';
  let s='';
  for(let i=0;i<31;i++) if(v&(1<<i)) s+=(i+1)+',';
  return s.replace(/,$/,'')||'None';
}

function monthMaskToStr(mm) {
  if (mm === undefined || mm === null) return '';
  mm = mm & 0x0FFF;
  if (mm === 0x0FFF) return 'All months';
  if (mm === 0) return 'None';
  let s='';
  for(let i=0;i<12;i++) if(mm&(1<<i)) s+=M[i]+' ';
  return s.trim()||'None';
}

function nightBadge(sc){
  if(!sc) return '';
  if(!sc.enabled) return '';
  const sh = (typeof sc.startHour === 'number') ? sc.startHour : 0;
  const sm = (typeof sc.startMinute === 'number') ? sc.startMinute : 0;
  const ss = (typeof sc.startSecond === 'number') ? sc.startSecond : 0;
  const eh = (typeof sc.stopHour === 'number') ? sc.stopHour : 0;
  const em = (typeof sc.stopMinute === 'number') ? sc.stopMinute : 0;
  const es = (typeof sc.stopSecond === 'number') ? sc.stopSecond : 0;
  const a = sh*3600 + sm*60 + ss;
  const b = eh*3600 + em*60 + es;
  const em2 = (typeof sc.editMonth === 'number') ? sc.editMonth : 0;
  const mMask = ((typeof sc.monthMask === 'number') ? sc.monthMask : 0) & 0x0FFF;
  const enM = [];
  for(let m=0;m<12;m++) if(mMask & (1<<m)) enM.push(m);
  let info = '';
  if(enM.length === 0){
    info = 'No months';
  } else {
    const getW = m => (sc.daysByMonth ? (sc.daysByMonth[m] || 0) : (sc.days || 0)) & 0x7F;
    const getD = m => (sc.monthDaysByMonth ? (sc.monthDaysByMonth[m] || 0) : (sc.monthDays || 0)) & 0x7FFFFFFF;
    const w0 = getW(enM[0]), d0 = getD(enM[0]);
    const same = enM.every(m => getW(m) === w0 && getD(m) === d0);
    const anyAct = enM.some(m => getW(m) || getD(m));
    const refM = (!same && (mMask & (1<<em2))) ? em2 : enM[0];
    const wdBits = getW(refM), dtBits = getD(refM);
    const ds = dayMaskToStr(wdBits), ms = monthDayMaskToStr(dtBits), mm = monthMaskToStr(mMask);
    let dParts = [], parts = [];
    if(wdBits) dParts.push(ds);
    if(dtBits && ms !== 'All month days') dParts.push('Days: ' + ms);
    if(!wdBits && dtBits === 0x7FFFFFFF) dParts.push('All month days');
    if(!anyAct) parts.push('No days');
    else if(same) parts.push(...dParts);
    else parts.push(M[refM] + ': ' + (dParts.length ? dParts.join(' | ') : 'No days'));
    if(mm && mm !== 'All months') parts.push('Months: ' + mm + (same ? '' : ' (varies)'));
    else if(!same) parts.push('Months: All (varies)');
    info = parts.join(' | ') || 'Always';
  }
  if(a===b) return '<span class="night always">&#x25CF; Always ON ('+info+')</span>';
  if(a>b) return '<span class="night">&#x1F319; Overnight ('+info+')</span>';
  return '<span class="night">&#x1F319; '+info+'</span>';
}

function startEditName(relayIdx) {
  if(!relays[relayIdx] || typeof relays[relayIdx] !== 'object') return;
  if (editingRelay === relayIdx) {
    if (editingInput) { editingInput.focus(); editingInput.select(); }
    return;
  }
  if (editingRelay !== -1) cancelEdit();
  const nameSpan = document.getElementById('name_' + relayIdx);
  if (!nameSpan) return;
  const currentName = relays[relayIdx].name || ('Relay ' + (relayIdx + 1));
  const input = document.createElement('input');
  input.type = 'text';
  input.value = currentName;
  input.maxLength = 15;
  input.style.cssText = 'font-size:15px;font-weight:700;padding:2px 6px;border:1px solid #1565C0;border-radius:5px;width:120px;background:#fff;color:#1A1A2E;';
  input.onblur = () => {
    if (editSuppressBlur) return;
    saveNameEdit(relayIdx, input.value);
  };
  input.addEventListener('input', () => {
    if(utf8ByteLen(input.value) > 15){
      input.value = clampUtf8Bytes(input.value, 15);
    }
  });
  input.onkeydown = (e) => {
    if (e.key === 'Enter') {
      e.preventDefault();
      editSuppressBlur = true;
      saveNameEdit(relayIdx, input.value);
      editSuppressBlur = false;
    } else if (e.key === 'Escape') {
      e.preventDefault();
      editSuppressBlur = true;
      cancelEdit();
      editSuppressBlur = false;
    }
  };
  nameSpan.style.display = 'none';
  nameSpan.parentNode.insertBefore(input, nameSpan.nextSibling);
  editingRelay = relayIdx;
  editingInput = input;
  input.focus();
  input.select();
}

function cancelEdit() {
  if (editingRelay !== -1) {
    const nameSpan = document.getElementById('name_' + editingRelay);
    if (nameSpan) nameSpan.style.display = '';
    editSuppressBlur = true;
    if (editingInput) editingInput.remove();
    editSuppressBlur = false;
    editingRelay = -1;
    editingInput = null;
  }
}

function saveNameEdit(relayIdx, newName) {
  if(!relays[relayIdx] || typeof relays[relayIdx] !== 'object'){
    if(editingRelay === relayIdx){ editingRelay = -1; editingInput = null; }
    return;
  }
  if(typeof newName !== 'string') newName = '';
  newName = newName.trim();
  if(utf8ByteLen(newName) > 15){
    newName = clampUtf8Bytes(newName, 15).trim();
  }
  while(newName.length > 0 && utf8ByteLen(newName) > 15){
    newName = newName.slice(0, -1).trim();
  }
  if (newName.length === 0) {
    newName = 'Relay ' + (relayIdx + 1);
  }
  const nameSpan = document.getElementById('name_' + relayIdx);
  const oldName = relays[relayIdx].name || ('Relay ' + (relayIdx + 1));
  relays[relayIdx].name = newName;
  if (nameSpan) {
    nameSpan.textContent = newName;
    nameSpan.style.display = '';
  }
  editSuppressBlur = true;
  if (editingInput) editingInput.remove();
  editSuppressBlur = false;
  editingRelay = -1;
  editingInput = null;
  const mySeq = (nameEditSeq[relayIdx] || 0) + 1;
  nameEditSeq[relayIdx] = mySeq;
  busyCount++;
  fetchWithTimeout('/api/relay/name', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({relay: relayIdx, name: newName})
  })
  .then(r => r.json())
  .then(d => {
    busyCount--;
    if (busyCount === 0 && pendingLoad) { pendingLoad = false; load(); }
    if (nameEditSeq[relayIdx] !== mySeq) return;
    if (d && d.success) {
      toast('Name saved!');
    } else {
      relays[relayIdx].name = oldName;
      const span = document.getElementById('name_' + relayIdx);
      if (span) span.textContent = oldName;
      toast('Failed to save name', false);
    }
  })
  .catch(() => {
    busyCount--;
    if (busyCount === 0 && pendingLoad) { pendingLoad = false; load(); }
    if (nameEditSeq[relayIdx] !== mySeq) return;
    relays[relayIdx].name = oldName;
    const span = document.getElementById('name_' + relayIdx);
    if (span) span.textContent = oldName;
    toast('Error saving name', false);
  });
}

// Remember the relay when Cond or Dur is opened, and scroll back to it on return
document.addEventListener('click', function(e){
  const a = e.target.closest('a[href*="?relay="]');
  if(a) sessionStorage.setItem('retRelay', a.href.split('relay=')[1]);
});
(function(){
  const r = sessionStorage.getItem('retRelay');
  if(r === null) return;
  sessionStorage.removeItem('retRelay');
  const t = setInterval(function(){
    const card = document.getElementById('card_' + r);
    if(!card) return;                      // cards not drawn yet
    const hdr = document.querySelector('header');
    card.style.scrollMarginTop = ((hdr ? hdr.offsetHeight : 0) + 8) + 'px';
    card.scrollIntoView();
    clearInterval(t);
  }, 100);
})();
function render(){
  const g = document.getElementById('grid');
  if(!g) return;
  g.innerHTML='';
  if (!Array.isArray(relays) || relays.length === 0) {
    g.innerHTML = '<div class="card" style="text-align:center;padding:40px"><p style="color:#90A4AE">No relays configured. <a href="/gpio" style="color:#1565C0">Configure GPIO pins</a></p></div>';
    return;
  }
  relays.forEach((r,i)=>{
    if(!r || typeof r !== 'object'){
      r = {state:false, manual:false, name:'Relay '+(i+1), schedules:[]};
      relays[i] = r;
    }
    if(r.hidden) return;
    let sl, sc;
    if (r.maxTime) {
        sl = 'MAX TIME';
        sc = 'bman-off';
    } else if (r.override) {
        sl = 'BUTTON ON';
        sc = 'bman-on';
    } else if (r.forceOff) {
        sl = 'BUTTON OFF';
        sc = 'bman-off';
    } else if (r.manual) {
        sl = r.state ? 'MANUAL ON' : 'MANUAL OFF';
        sc = r.state ? 'bman-on' : 'bman-off';
    } else if (r.maxTime) {
        sl = 'MAX TIME';
        sc = 'bman-off';
    } else if (r.state) {
        sl = 'AUTO ON';
        sc = 'bon';
    } else {
        sl = 'AUTO OFF';
        sc = 'boff';
    }
    const displayName = r.name || ('Relay '+(i+1));
    let html = `<div class="card" id="card_${i}">
<div class="card-hdr">
<span class="ctitle" id="name_${i}" ondblclick="startEditName(${i})" title="Double-click to rename">${escapeHtml(displayName)}</span>
<span class="badge ${sc}" id="badge_${i}">${sl}</span>
</div>
<div class="brow">
<button type="button" class="btn bon-b" onclick="mc(${i},true)">ON</button>
<button type="button" class="btn boff-b" onclick="mc(${i},false)">OFF</button>
<button type="button" class="btn baut" onclick="ra(${i})">Auto</button>
<a class="btn baut" href="/conditions?relay=${i}" style="text-decoration:none;display:inline-block">Cond</a>
<a class="btn baut" href="/duration?relay=${i}" style="text-decoration:none;display:inline-block">Dur</a>
</div>
<div class="slist">`;
    for(let s=0;s<NS;s++){
      const sc2 = r.schedules[s] || {startHour:0,startMinute:0,startSecond:0,stopHour:0,stopMinute:0,stopSecond:0,enabled:false,days:0,monthDays:0,monthMask:0};
      ensurePerMonth(sc2);
      const monthMask = (sc2.monthMask === undefined || sc2.monthMask === null) ? 0 : (sc2.monthMask & 0x0FFF);
      const allMonths = (monthMask === 0x0FFF);
      const em = sc2.editMonth;
      const dayBits = (sc2.daysByMonth[em] || 0) & 0x7F;
      const monthDayBits = (sc2.monthDaysByMonth[em] || 0) & 0x7FFFFFFF;
      const noTime = !(sc2.startHour||sc2.startMinute||sc2.startSecond||sc2.stopHour||sc2.stopMinute||sc2.stopSecond);
      html+=`<div class="si${sc2.enabled?' act':''}" id="si_${i}_${s}">
<div class="shdr">
<label><input type="checkbox" id="en_${i}_${s}" ${sc2.enabled?'checked':''} onchange="uf(${i},${s},'en',this.checked)"> Sched ${s+1}</label>
<span id="nb_${i}_${s}">${nightBadge(sc2)}</span>
</div>
<div class="trow"><span class="l">Start</span>
<input type="text" inputmode="numeric" maxlength="8" placeholder="--:--:--" id="st_${i}_${s}" style="opacity:${sc2.allDay?0.4:1}" value="${noTime?'':toTS(sc2.startHour,sc2.startMinute,sc2.startSecond)}" onclick="pickPart(this)" onchange="uf(${i},${s},'start',this.value)">
<span class="tfmt">hh:mm:ss</span>
</div>
<div class="trow"><span class="l">Stop</span>
<input type="text" inputmode="numeric" maxlength="8" placeholder="--:--:--" id="et_${i}_${s}" style="opacity:${sc2.allDay?0.4:1}" value="${noTime?'':toTS(sc2.stopHour,sc2.stopMinute,sc2.stopSecond)}" onclick="pickPart(this)" onchange="uf(${i},${s},'stop',this.value)">
<span class="tfmt">hh:mm:ss</span>
</div>
<label style="display:flex;align-items:center;gap:6px;font-size:12px;margin:0 0 6px"><input type="checkbox" style="width:auto" ${sc2.allDay?'checked':''} onchange="setAllDay(${i},${s},this.checked)"> All day</label>
<div class="sched-section" style="display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap">
  <span>Months</span>
  <button type="button" class="btn" style="padding:4px 10px;font-size:11px;background:${allMonths?'#1565C0':'#90A4AE'};color:#fff;margin:0" onclick="toggleAllMonths(${i},${s})">${allMonths?'All months ON':'All months'}</button>
</div>
<div class="months" id="mon_${i}_${s}">`;
      if (allMonths) {
        html+=`<div style="font-size:13px;font-weight:700;color:#1565C0;padding:6px 2px">All months selected — click a month below to choose which one you edit</div>`;
      }
      for(let m=0;m<12;m++){
        const mask = 1<<m;
        const isOn = allMonths ? true : !!(monthMask & mask);
        const isEdit = (m === em);
        const extra = isEdit ? ';outline:2px solid #FF6F00;outline-offset:1px' : '';
        html+=`<button type="button" class="month${isOn?' on':''}" style="${extra}" onclick="toggleMonth(${i},${s},${m})" aria-pressed="${isOn?'true':'false'}" aria-label="${M[m]}">${M[m]}</button>`;
      }
      html+=`</div>
<div style="display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap;padding:6px 2px">
  <div style="font-size:12px;font-weight:700;color:#1565C0">Editing: ${M[em]} — days below apply only to ${M[em]}</div>
  <button type="button" class="btn" style="padding:4px 10px;font-size:11px;background:#FF6F00;color:#fff;margin:0" onclick="applyPatternToAllSelectedMonths(${i},${s})">Apply to all selected months</button>
</div>
<div class="sched-section" style="display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap">
  <span>Days of Week <span style="font-weight:400;color:#78909C;font-size:11px">(for ${M[em]} · OR with dates)</span></span>
  <button type="button" class="btn" style="padding:4px 10px;font-size:11px;background:${(dayBits&0x7F)===0x7F?'#1565C0':'#90A4AE'};color:#fff;margin:0" onclick="toggleAllWeekdays(${i},${s})">${(dayBits&0x7F)===0x7F?'All weekdays ON':'All weekdays'}</button>
</div>
<div class="days" id="day_${i}_${s}">`;
      for(let d=0;d<7;d++){
        const mask = 1<<d;
        html+=`<button type="button" class="day${(dayBits&mask)?' on':''}" onclick="toggleDay(${i},${s},${d})" aria-pressed="${(dayBits&mask)?'true':'false'}" aria-label="${D[d]}">${D[d]}</button>`;
      }
      html+=`</div>
<div class="sched-section" style="display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap">
  <span>Days of Month <span style="font-weight:400;color:#78909C;font-size:11px">(for ${M[em]} · OR with weekdays)</span></span>
  <button type="button" class="btn" style="padding:4px 10px;font-size:11px;background:${(monthDayBits&0x7FFFFFFF)===0x7FFFFFFF?'#1565C0':'#90A4AE'};color:#fff;margin:0" onclick="toggleAllMonthDays(${i},${s})">${(monthDayBits&0x7FFFFFFF)===0x7FFFFFFF?'All days ON':'All days'}</button>
</div>
<div class="mdays" id="mday_${i}_${s}">`;
      for(let d=0;d<31;d++){
        const mask = 1<<d;
        html+=`<button type="button" class="mday${(monthDayBits&mask)?' on':''}" onclick="toggleMonthDay(${i},${s},${d})" title="Day ${d+1}" aria-pressed="${(monthDayBits&mask)?'true':'false'}" aria-label="Day ${d+1}">${d+1}</button>`;
      }
      html+=`</div>
<div style="font-size:11px;color:#607D8B;line-height:1.35;padding:6px 2px 2px">
  Weekdays follow the calendar every year. Fixed dates (e.g. 1st, 15th) stay the same number. Relay runs if <b>weekday</b> or <b>date</b> matches (OR). Nothing selected = never runs.
</div>
</div>`;
    }
    html+=`</div><div style="display:flex;gap:8px;margin-top:8px;align-items:stretch">
<button type="button" class="btn bsave" onclick="save(${i})" style="flex:1;width:auto;margin-top:0;padding:9px 12px;font-size:13px;line-height:1.2;height:auto;box-sizing:border-box">&#x1F4BE; Save ${escapeHtml(displayName)}</button>
<button type="button" class="btn" onclick="discardSchedules(${i})" style="flex:1;width:auto;margin-top:0;padding:9px 12px;font-size:13px;line-height:1.2;height:auto;box-sizing:border-box;background:#78909C;color:#fff;border-radius:6px;font-weight:600">&#x2715; Cancel</button>
</div></div>`;
    const el=document.createElement('div');
    el.innerHTML=html;
    while (el.firstChild) g.appendChild(el.firstChild);
  });
}

function toggleAllMonths(ri,si){
  if(!relays[ri] || !Array.isArray(relays[ri].schedules)) return;
  let sc = relays[ri].schedules[si];
  if(!sc || typeof sc !== 'object') return;
  let cur = (sc.monthMask === undefined || sc.monthMask === null) ? 0 : (sc.monthMask & 0x0FFF);
  sc.monthMask = (cur === 0x0FFF) ? 0 : 0x0FFF;
  markDirty(ri);
  // Refresh only this relay card by re-render of whole grid is heavy; force local rebuild via load-safe render
  if (typeof render === 'function') render();
}

// Dates 1–31 in the current calendar month that fall on weekday dayIdx (0=Sun … 6=Sat)
function monthDayBitsForWeekday(dayIdx){
  const now = new Date();
  const y = now.getFullYear();
  const m = now.getMonth(); // 0–11
  const dim = new Date(y, m + 1, 0).getDate(); // days in this month
  let bits = 0;
  for (let d = 1; d <= dim; d++) {
    if (new Date(y, m, d).getDay() === dayIdx) bits |= (1 << (d - 1));
  }
  return bits >>> 0;
}

function refreshMonthDayButtons(ri, si){
  const sc = relays[ri] && relays[ri].schedules && relays[ri].schedules[si];
  if (!sc) return;
  ensurePerMonth(sc);
  const em = sc.editMonth;
  let cur = (sc.monthDaysByMonth[em] || 0) & 0x7FFFFFFF;
  const el = document.getElementById('mday_' + ri + '_' + si);
  if (!el) return;
  for (let d = 0; d < 31; d++) {
    const c = el.children[d];
    if (!c) continue;
    const on = !!(cur & (1 << d));
    c.className = 'mday' + (on ? ' on' : '');
    c.setAttribute('aria-pressed', on ? 'true' : 'false');
  }
}

function toggleAllWeekdays(ri, si){
  if (!relays[ri] || !Array.isArray(relays[ri].schedules)) return;
  let sc = relays[ri].schedules[si];
  if (!sc || typeof sc !== 'object') return;
  ensurePerMonth(sc);
  const em = sc.editMonth;
  let cur = (sc.daysByMonth[em] || 0) & 0x7F;
  sc.daysByMonth[em] = (cur === 0x7F) ? 0 : 0x7F;
  sc.monthDaysByMonth[em] = (cur === 0x7F) ? 0 : 0x7FFFFFFF;
  markDirty(ri);
  if (typeof render === 'function') render();
}

function toggleAllMonthDays(ri, si){
  if (!relays[ri] || !Array.isArray(relays[ri].schedules)) return;
  let sc = relays[ri].schedules[si];
  if (!sc || typeof sc !== 'object') return;
  ensurePerMonth(sc);
  const em = sc.editMonth;
  let cur = (sc.monthDaysByMonth[em] || 0) & 0x7FFFFFFF;
  sc.monthDaysByMonth[em] = (cur === 0x7FFFFFFF) ? 0 : 0x7FFFFFFF;
  markDirty(ri);
  if (typeof render === 'function') render();
}

function toggleDay(ri,si,dayIdx){
  if(!relays[ri] || !Array.isArray(relays[ri].schedules)) return;
  let sc = relays[ri].schedules[si];
  if(!sc || typeof sc !== 'object') return;
  ensurePerMonth(sc);
  const em = sc.editMonth;
  const mask = 1 << dayIdx;
  let cur = (sc.daysByMonth[em] || 0) & 0x7F;
  cur = (cur ^ mask) & 0x7F;
  sc.daysByMonth[em] = cur;

  const dateBits = monthDayBitsForWeekdayInMonth(dayIdx, em);
  let md = (sc.monthDaysByMonth[em] || 0) & 0x7FFFFFFF;
  if (cur & mask) md = (md | dateBits) >>> 0;
  else            md = (md & ~dateBits) >>> 0;
  sc.monthDaysByMonth[em] = md;

  markDirty(ri);
  if (typeof render === 'function') render();
}

function toggleMonthDay(ri,si,dayIdx){
  if(!relays[ri] || !Array.isArray(relays[ri].schedules)) return;
  let sc = relays[ri].schedules[si];
  if(!sc || typeof sc !== 'object') return;
  ensurePerMonth(sc);
  const em = sc.editMonth;
  const mask = 1 << dayIdx;
  let cur = (sc.monthDaysByMonth[em] || 0) & 0x7FFFFFFF;
  cur = (cur ^ mask) >>> 0;
  sc.monthDaysByMonth[em] = cur;
  markDirty(ri);
  if (typeof render === 'function') render();
}

function toggleMonth(ri,si,mIdx){
  if(!relays[ri] || !Array.isArray(relays[ri].schedules)) return;
  let sc = relays[ri].schedules[si];
  if(!sc || typeof sc !== 'object') return;
  ensurePerMonth(sc);
  const mask = 1 << mIdx;
  let cur = (sc.monthMask === undefined || sc.monthMask === null) ? 0 : (sc.monthMask & 0x0FFF);

  if (cur & mask) {
    if (sc.editMonth === mIdx) {
      cur = (cur & ~mask) & 0x0FFF;
      sc.monthMask = cur;
      sc.editMonth = 0;
      for (let m = 0; m < 12; m++) {
        if (cur & (1 << m)) { sc.editMonth = m; break; }
      }
    } else {
      sc.editMonth = mIdx;
    }
  } else {
    cur = (cur | mask) & 0x0FFF;
    sc.monthMask = cur;
    sc.editMonth = mIdx;
  }
  markDirty(ri);
  if (typeof render === 'function') render();
}

function uf(ri,si,field,val){
  if(!relays[ri] || !Array.isArray(relays[ri].schedules)) return;
  if(field==='start' || field==='stop'){
    const box = document.getElementById((field==='start'?'st_':'et_')+ri+'_'+si);
    const p = String(val).trim().match(/^([01]?\d|2[0-3]):?([0-5]\d)(?::?([0-5]\d))?$/);
    if(!p){
      const o = relays[ri].schedules[si] || {};
      if(box) box.value = field==='start' ? toTS(o.startHour||0,o.startMinute||0,o.startSecond||0) : toTS(o.stopHour||0,o.stopMinute||0,o.stopSecond||0);
      toast('Use 24h time hh:mm:ss', false);
      return;
    }
    val = toTS(+p[1], +p[2], +(p[3]||0));
    if(box) box.value = val;
  }
  markDirty(ri);
  let sc=relays[ri].schedules[si];
  if(!sc || typeof sc !== 'object'){
    sc={startHour:0,startMinute:0,startSecond:0,stopHour:0,stopMinute:0,stopSecond:0,enabled:false,days:0x7F,monthDays:0x7FFFFFFF,monthMask:0x0FFF};
    relays[ri].schedules[si] = sc;
  }
  if(field==='en'){
    sc.enabled = !!val;
    const el = document.getElementById('si_'+ri+'_'+si);
    if(el) el.className = 'si' + (val?' act':'');
  }else if(field==='start'){
    const t=fromTS(val);sc.startHour=t.h;sc.startMinute=t.m;sc.startSecond=t.s;
  }else if(field==='stop'){
    const t=fromTS(val);sc.stopHour=t.h;sc.stopMinute=t.m;sc.stopSecond=t.s;
  }
  const nb=document.getElementById('nb_'+ri+'_'+si);
  if(nb) nb.innerHTML = nightBadge(sc);
}

function mc(ri,state){
  if(!relays[ri]) return;
  busyCount++;
  fetchWithTimeout('/api/relay/manual',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({relay:ri,state:!!state})})
  .then(r=>r.json()).then(d=>{
    busyCount--;
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    if(d && d.success){toast((relays[ri].name||('Relay '+(ri+1)))+' '+(state?'ON':'OFF'));requestLoad();}
    else toast('Failed',false);
  }).catch(()=>{
    busyCount--;
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    toast('Error',false);
  });
}

function ra(ri){
  if(!relays[ri]) return;
  busyCount++;
  fetchWithTimeout('/api/relay/reset',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({relay:ri})})
  .then(r=>r.json()).then(d=>{
    busyCount--;
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    if(d && d.success){toast((relays[ri].name||('Relay '+(ri+1)))+' \u2192 Auto');requestLoad();}
    else toast('Failed',false);
  }).catch(()=>{
    busyCount--;
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    toast('Error',false);
  });
}

function discardSchedules(ri){
  if(!relays[ri]) return;
  relays[ri]._dirty = false;
  load(true);  // reload schedules from ESP
  toast('Changes discarded');
}

function save(ri){
  if(!relays[ri]) return;
  if(savingRelays[ri]) return;
  savingRelays[ri] = true;
  busyCount++;
  const btn = document.querySelector(`button[onclick="save(${ri})"]`);
  if(btn){ btn.disabled = true; btn.textContent = 'Saving...'; }
  const safeName = escapeHtml((relays[ri] && relays[ri].name) || ('Relay '+(ri+1)));
  const srcSchedules = (Array.isArray(relays[ri].schedules) ? relays[ri].schedules : []).slice(0, NS);
  const payloadSchedules = srcSchedules.map(function(s){
    s = s || {};
    const clampInt = (v, lo, hi, dflt) => {
      const n = parseInt(v, 10);
      if(isNaN(n)) return dflt;
      return Math.max(lo, Math.min(hi, n));
    };
    ensurePerMonth(s);
    return {
      startHour:   clampInt(s.startHour,   0, 23, 0),
      startMinute: clampInt(s.startMinute, 0, 59, 0),
      startSecond: clampInt(s.startSecond, 0, 59, 0),
      stopHour:    clampInt(s.stopHour,    0, 23, 0),
      stopMinute:  clampInt(s.stopMinute,  0, 59, 0),
      stopSecond:  clampInt(s.stopSecond,  0, 59, 0),
      enabled:     !!s.enabled,
      allDay:      !!s.allDay,
      monthMask:   ((typeof s.monthMask === 'number' ? s.monthMask : 0) & 0x0FFF),
      daysByMonth: ensure12(s.daysByMonth, 0).map(function(v){ return (v & 0x7F); }),
      monthDaysByMonth: ensure12(s.monthDaysByMonth, 0).map(function(v){ return (v & 0x7FFFFFFF) >>> 0; }),
      days:        (s.daysByMonth[0] || 0) & 0x7F,
      monthDays:   (s.monthDaysByMonth[0] || 0) & 0x7FFFFFFF
    };
  });
  while(payloadSchedules.length < NS){
    payloadSchedules.push({
      startHour:0, startMinute:0, startSecond:0,
      stopHour:0, stopMinute:0, stopSecond:0,
      enabled:false, monthMask:0,
      daysByMonth: ensure12(null, 0),
      monthDaysByMonth: ensure12(null, 0),
      days:0, monthDays:0
    });
  }
  fetchWithTimeout('/api/relay/save',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({relay:ri,schedules:payloadSchedules})})
  .then(r=>r.json()).then(d=>{
    savingRelays[ri] = false;
    if(busyCount > 0) busyCount--;
    if(btn){
      btn.disabled = false;
      btn.innerHTML = '&#x1F4BE; Save ' + safeName;
    }
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    if(d && d.success){
      if(relays[ri]) relays[ri]._dirty = false;
      toast((relays[ri].name||('Relay '+(ri+1)))+' saved!');
    }
    else toast('Save failed',false);
  })
  .catch(()=>{
    savingRelays[ri] = false;
    if(busyCount > 0) busyCount--;
    if(btn){
      btn.disabled = false;
      btn.innerHTML = '&#x1F4BE; Save ' + safeName;
    }
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    toast('Error',false);
  });
}

load();
setInterval(function() {
    const a = document.activeElement;
    if (a && ((a.tagName === 'INPUT' && a.type === 'text') || a.tagName === 'SELECT')) return;
    load();
}, 3000);
</script></body></html>)raw";

// =============================================================================
//  WIFI PAGE
// =============================================================================
const char wifi_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>WiFi</title>
<link rel="stylesheet" href="/style.css"></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi" class="cur">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle">WiFi Station Settings</p>
<div class="card fcrd">
<div id="status" class="alert ai" style="display:none"></div>

<div class="fg">
<label style="display:flex;align-items:center;justify-content:space-between;cursor:pointer;margin-bottom:8px">
<span style="font-size:14px;font-weight:600">WiFi Station Mode</span>
<button id="staToggleBtn" class="btn" style="min-width:90px;padding:8px 16px;font-weight:700;transition:all 0.2s" onclick="toggleStation()"></button>
</label>
<small>When disabled, ESP32S3 runs in AP-only mode (no internet/NTP). Relay schedules using internal RTC/DS3231 will still work. You can still access this UI via the AP.</small>
</div>

<hr>

<div id="stationConfig">
<div class="fg">
<label>Network SSID</label>
<div class="input-row">
<input type="text" id="ssid" placeholder="Enter wifi name or scan" required>
<button class="btn bscan" id="scanBtn" onclick="startScan()" style="white-space:nowrap">&#x1F4F6; Scan</button>
</div>
</div>
<div class="netlist" id="netlist"></div>
<div class="fg"><label>Password</label><input type="password" id="pw" placeholder="Enter password"></div>
<hr>
<div class="fg">
<label>IP mode</label>
<select id="ipMode" onchange="toggleStaticFields()">
<option value="dhcp">DHCP (automatic)</option>
<option value="static">Static IP</option>
</select>
<small>DHCP = router assigns IP. Static = ESP uses the address below. Prefer one method only (do not also reserve a different IP on the router).</small>
</div>
<div id="staticFields" style="display:none">
<div class="fg"><label>Static IP</label>
<input type="text" id="staticIp" placeholder="e.g. 192.168.2.49" autocomplete="off"></div>
<div class="fg"><label>Gateway</label>
<input type="text" id="gateway" placeholder="e.g. 192.168.2.1" autocomplete="off"></div>
<div class="fg"><label>Subnet mask</label>
<input type="text" id="subnet" placeholder="255.255.255.0" autocomplete="off"></div>
<div class="fg"><label>DNS</label>
<input type="text" id="dns" placeholder="e.g. 192.168.2.1 or 8.8.8.8" autocomplete="off"></div>
<small style="display:block;margin-top:4px;color:#90A4AE">Grey example text is only a hint — type over it. Subnet defaults to 255.255.255.0 when you choose Static.</small>
</div>
<button class="btn bsave" onclick="saveWiFi()">&#x1F4BE; Save &amp; Connect</button>
</div>
</div>
</main>
<div id="toast"></div>
<style>
.btn-sta-on {
    background: linear-gradient(135deg, #1565C0 0%, #0D47A1 100%);
    color: #fff;
    box-shadow: 0 2px 4px rgba(21,101,192,0.3);
}
.btn-sta-on:hover {
    background: linear-gradient(135deg, #1E88E5 0%, #1565C0 100%);
    filter: brightness(1.05);
}
.btn-sta-off {
    background: linear-gradient(135deg, #C62828 0%, #B71C1C 100%);
    color: #fff;
    box-shadow: 0 2px 4px rgba(198,40,40,0.3);
}
.btn-sta-off:hover {
    background: linear-gradient(135deg, #E53935 0%, #C62828 100%);
    filter: brightness(1.05);
}
</style>
<script>
function toast(m,ok=true){
  const t = document.getElementById('toast');
  if(!t) return;
  t.textContent = (typeof m === 'string') ? m : String(m == null ? '' : m);
  t.className = 'show ' + (ok ? 'ok' : 'er');
  clearTimeout(t._t);
  t._t = setTimeout(()=>{ t.className = ''; }, 3000);
}

function fetchWithTimeout(url, options, timeout){
  options = options || {};
  timeout = timeout || 10000;
  const controller = new AbortController();
  const timer = setTimeout(()=>controller.abort(), timeout);
  const opts = Object.assign({}, options, {signal: controller.signal});
  return fetch(url, opts).then(
    r => { clearTimeout(timer); return r; },
    e => { clearTimeout(timer); throw e; }
  );
}

function tick(){
  if(tick._inflight) return;
  tick._inflight = true;
  fetchWithTimeout('/api/time', {}, 8000).then(r=>{
    if(!r.ok) throw new Error('HTTP '+r.status);
    return r.json();
  }).then(d=>{
    tick._inflight = false;
    if(!d || typeof d !== 'object' || Array.isArray(d)) return;
    const clkEl = document.getElementById('clk');
    if(clkEl) clkEl.textContent = d.time || '--:--:--';
    const de = document.getElementById('date');
    if(de) de.textContent = (d.weekday ? d.weekday + ' ' : '') + (d.date || '--/--/----');
    const w = document.querySelector('.wd');
    const t = document.querySelector('.td');
    if(w) w.className = 'dot ' + (d.wifi ? 'g' : 'r');
    if(t){
      let tc = 'y';
      const auth = (typeof d.authority === 'string' && d.authority) ? d.authority : d.timeSource;
      if(auth === 'ntp'){
        tc = (d.authorityStale === true) ? 'y' : 'g';
      }
      else if(auth === 'browser') tc = 'y';
      else if(auth === 'ds3231') tc = 'g';
      else if(auth === 'internal_rtc') tc = 'y';
      else if(auth === 'rtc') tc = (d.rtcPresent === true) ? 'g' : 'y';
      else tc = 'y';
      t.className = 'dot ' + tc;
    }
  }).catch(()=>{ tick._inflight = false; });
}
setInterval(tick,1000);tick();

function updateStaButton(enabled) {
    const btn = document.getElementById('staToggleBtn');
    if(!btn) return;
    const on = !!enabled;
    btn.dataset.enabled = on ? 'true' : 'false';
    if(on) {
        btn.textContent = '✓ ON';
        btn.className = 'btn btn-sta-on';
    } else {
        btn.textContent = '✗ OFF';
        btn.className = 'btn btn-sta-off';
    }
    btn.style.minWidth = '90px';
}

function isStaEnabled() {
    const btn = document.getElementById('staToggleBtn');
    return !!(btn && btn.dataset && btn.dataset.enabled === 'true');
}

function loadWiFiStatus() {
    if(loadWiFiStatus._inflight) return;
    loadWiFiStatus._inflight = true;
    fetchWithTimeout('/api/wifi', {}, 8000).then(r=>{
        if(!r.ok) throw new Error('HTTP '+r.status);
        return r.json();
    }).then(d=>{
        loadWiFiStatus._inflight = false;
        if(!d || typeof d !== 'object' || Array.isArray(d)) return;
        const ssidEl = document.getElementById('ssid');
        const active = document.activeElement;
        const serverSSID = d.ssid || '';
        if (ssidEl && active !== ssidEl && ssidEl.value !== serverSSID) {
            ssidEl.value = serverSSID;
        }
        window._lastSSID = serverSSID;
        const staEnabled = d.sta_enabled !== undefined ? d.sta_enabled : true;
        updateStaButton(staEnabled);
        const ipMode = document.getElementById('ipMode');
        if (ipMode) ipMode.value = d.useStatic ? 'static' : 'dhcp';
        // Only put real saved values into the boxes (never treat placeholder as "typed")
        const setVal = (id, v) => {
            const el = document.getElementById(id);
            if (!el || document.activeElement === el) return;
            const s = (typeof v === 'string') ? v.trim() : '';
            // Ignore empty or all-zero addresses — leave field empty so placeholder shows
            if (!s || s === '0.0.0.0') { el.value = ''; return; }
            el.value = s;
        };
        if (d.useStatic) {
            setVal('staticIp', d.staticIp);
            setVal('gateway', d.gateway);
            setVal('subnet', d.subnet);
            setVal('dns', d.dns);
            const sn = document.getElementById('subnet');
            if (sn && !String(sn.value || '').trim()) sn.value = '255.255.255.0';
        } else {
            // DHCP mode: clear boxes so only grey placeholders show
            ['staticIp','gateway','subnet','dns'].forEach(id => {
                const el = document.getElementById(id);
                if (el && document.activeElement !== el) el.value = '';
            });
        }
        if (typeof toggleStaticFields === 'function') toggleStaticFields();
        const stationDiv = document.getElementById('stationConfig');
        if(stationDiv) {
            stationDiv.style.opacity = staEnabled ? '1' : '0.5';
            const inputs = stationDiv.querySelectorAll('input, button, select');
            inputs.forEach(inp => inp.disabled = !staEnabled);
        }
        const s = document.getElementById('status');
        if(!s) return;
        s.style.display = '';
        s.textContent = '';
        if(staEnabled && d.connected){
            const span1 = document.createElement('span');
            span1.style.fontWeight = '700';
            span1.textContent = '✓ Connected';
            s.appendChild(span1);
            s.appendChild(document.createTextNode(' to: '));
            const strong = document.createElement('strong');
            strong.textContent = d.ssid || '';
            s.appendChild(strong);
            s.appendChild(document.createTextNode(' ('+(d.ip||'')+') '));
            const bars = document.createElement('span');
            bars.innerHTML = rssiBar(d.rssi||0);
            s.appendChild(bars);
            s.appendChild(document.createTextNode(' '+(d.rssi||0)+'dBm'));
            s.className = 'alert ai';
        } else if(staEnabled && !d.connected) {
            const b1 = document.createElement('span');
            b1.style.fontWeight = '700';
            b1.textContent = '⚠ Not Connected';
            s.appendChild(b1);
            s.appendChild(document.createElement('br'));
            s.appendChild(document.createTextNode('Configure SSID/password above to connect to a WiFi network.'));
            s.className = 'alert aw';
        } else {
            const b1 = document.createElement('span');
            b1.style.fontWeight = '700';
            b1.textContent = '⛔ WiFi Station Disabled';
            s.appendChild(b1);
            s.appendChild(document.createElement('br'));
            s.appendChild(document.createTextNode('ESP32S3 running in AP-only mode. Enable above to connect to WiFi networks for NTP time sync.'));
            s.className = 'alert aw';
        }
    }).catch(()=>{
        loadWiFiStatus._inflight = false;
        const s = document.getElementById('status');
        if(s){
            s.style.display = '';
            s.textContent = '';
            const b1 = document.createElement('span');
            b1.style.fontWeight = '700';
            b1.textContent = '⚠ Could not refresh WiFi status';
            s.appendChild(b1);
            s.className = 'alert aw';
        }
    });
}

function rssiBar(rssi){
    const r = (typeof rssi === 'number' && isFinite(rssi)) ? rssi : -100;
    const b = r >= -50 ? 4 : r >= -60 ? 3 : r >= -70 ? 2 : 1;
    let s = '<span class="bars">';
    for(let i = 1; i <= 4; i++){
        s += '<span class="bar' + (i <= b ? ' on' : '') + '" style="height:' + (i*3+2) + 'px"></span>';
    }
    return s + '</span>';
}

function toggleStation() {
    const btn = document.getElementById('staToggleBtn');
    if(!btn || btn.disabled) return;
    const wasEnabled = isStaEnabled();
    const willEnable = !wasEnabled;
    btn.disabled = true;
    btn.textContent = '...';
    fetchWithTimeout('/api/wifi', {
        method:'POST',
        headers:{'Content-Type':'application/json'},
        body:JSON.stringify({sta_enabled: willEnable})
    }, 10000).then(r=>{
        if(!r.ok) throw new Error('HTTP '+r.status);
        return r.json();
    }).then(d=>{
        btn.disabled = false;
        if(!d || typeof d !== 'object' || Array.isArray(d)){
            toast('Failed to toggle WiFi station', false);
            updateStaButton(wasEnabled);
            return;
        }
        if(d.success) {
            updateStaButton(willEnable);
            if(!willEnable) {
                window._staDisabled = true;
                if(scanTimer){ clearInterval(scanTimer); scanTimer=null; }
                if(pollScan){ pollScan._inflight = false; }
                if(scanning) endScan();
                const nlReset = document.getElementById('netlist');
                if(nlReset){ nlReset.innerHTML=''; nlReset.style.display='none'; }
                toast('WiFi Station OFF \u2014 NTP unavailable; use RTC/Browser sync', false);
            } else {
                window._staDisabled = false;
                toast('WiFi Station ON', true);
            }
            const stationDiv = document.getElementById('stationConfig');
            if(stationDiv) {
                stationDiv.style.opacity = willEnable ? '1' : '0.5';
                const inputs = stationDiv.querySelectorAll('input, button, select');
                inputs.forEach(inp => inp.disabled = !willEnable);
            }
            loadWiFiStatus();
        } else {
            toast('Failed to toggle WiFi station', false);
            updateStaButton(wasEnabled);
        }
    }).catch(()=>{
        btn.disabled = false;
        toast('Error toggling WiFi station', false);
        updateStaButton(wasEnabled);
        setTimeout(loadWiFiStatus, 1000);
    });
}

let scanTimer=null,scanning=false;
function startScan(){
    if(!isStaEnabled()) {
        toast('Please enable WiFi Station Mode first', false);
        return;
    }
    window._staDisabled = false;
    if(scanning)return;
    scanning=true;
    const scanBtn = document.getElementById('scanBtn');
    if(scanBtn){
        scanBtn.textContent = '\u23F3 Scanning\u2026';
        scanBtn.disabled = true;
    }
    const nl = document.getElementById('netlist');
    if(nl){
        nl.style.display = 'block';
        nl.innerHTML = '<div style="text-align:center;color:#90A4AE;padding:12px;font-size:13px">📡 Scanning for networks...</div>';
    }
    fetchWithTimeout('/api/wifi/scan', {method:'POST'}, 10000)
    .then(r => {
        if(!r.ok) throw new Error('HTTP '+r.status);
        return r.json();
    })
    .then(()=>{
        if(scanTimer){ clearInterval(scanTimer); scanTimer = null; }
        pollScan._inflight = false;
        scanTimer = setInterval(pollScan, 2500);
    })
    .catch(()=>{
        endScan();
        toast('Scan failed \u2014 enable WiFi Station', false);
        const nl2 = document.getElementById('netlist');
        if(nl2){ nl2.innerHTML = ''; nl2.style.display = 'none'; }
    });
}
function pollScan(){
    if(pollScan._inflight) return;
    pollScan._inflight = true;
    fetchWithTimeout('/api/wifi/scan', {}, 10000).then(r=>{
        if(!r.ok) throw new Error('HTTP '+r.status);
        return r.json();
    }).then(d=>{
        pollScan._inflight = false;
        if(window._staDisabled){ return; }
        if(!d || typeof d !== 'object' || Array.isArray(d)) return;
        if(!d.scanning){
            if(scanTimer){ clearInterval(scanTimer); scanTimer=null; }
            endScan();
            const nets = Array.isArray(d.networks) ? d.networks : [];
            renderNets(nets);
        }
    }).catch(()=>{
        pollScan._inflight = false;
        if(scanTimer){ clearInterval(scanTimer); scanTimer=null; }
        endScan();
        toast('Scan poll failed', false);
    });
}
function endScan(){
    scanning = false;
    const btn = document.getElementById('scanBtn');
    if(btn){
        btn.textContent = '\uD83D\uDCF6 Scan';
        btn.disabled = false;
    }
}
function renderNets(nets){
    const nl = document.getElementById('netlist');
    if(!nl) return;
    if(!Array.isArray(nets) || nets.length === 0){
        nl.innerHTML = '<div style="color:#90A4AE;text-align:center;padding:8px;font-size:13px">No networks found. Make sure WiFi is enabled.</div>';
        return;
    }
    const frag=document.createDocumentFragment();
    const hdr=document.createElement('div');hdr.className='net-hdr';hdr.textContent='Available Networks';frag.appendChild(hdr);
    const sorted = nets.slice().sort((a,b)=>(b.rssi||0)-(a.rssi||0));
    sorted.forEach(n=>{
        const d=document.createElement('div');d.className='netitem';
        const ns=document.createElement('span');ns.className='ns';ns.textContent=n.ssid;
        const nr=document.createElement('span');nr.className='nr';nr.textContent=(n.rssi||0)+'dBm';
        const bar=document.createElement('span');bar.innerHTML=rssiBar(n.rssi||0);
        const lock=document.createElement('span');lock.style.fontSize='13px';lock.textContent=n.enc?'\uD83D\uDD12':'';
        d.appendChild(ns);d.appendChild(nr);d.appendChild(bar);d.appendChild(lock);
        d.addEventListener('click',()=>{
            const ssidEl=document.getElementById('ssid');
            const pwEl=document.getElementById('pw');
            if(ssidEl && ssidEl.value !== n.ssid && pwEl) pwEl.value='';
            if(ssidEl) ssidEl.value=n.ssid;
            if(pwEl) pwEl.focus();
        });
        frag.appendChild(d);
    });
    nl.innerHTML='';nl.appendChild(frag);
}
function toggleStaticFields(){
    const mode = document.getElementById('ipMode');
    const box = document.getElementById('staticFields');
    if (!mode || !box) return;
    const show = (mode.value === 'static');
    box.style.display = show ? 'block' : 'none';
    if (show) {
        const sn = document.getElementById('subnet');
        // Auto-populate subnet only when empty (placeholder is not a value)
        if (sn && !String(sn.value || '').trim()) {
            sn.value = '255.255.255.0';
        }
    }
}
function saveWiFi(){
    if(!isStaEnabled()) {
        toast('Enable WiFi Station Mode first to save credentials', false);
        return;
    }
    const ssidEl = document.getElementById('ssid');
    if(!ssidEl){ toast('SSID field not found', false); return; }
    const ssid = ssidEl.value.trim();
    if(!ssid){ toast('SSID required', false); return; }
    try {
        if(new TextEncoder().encode(ssid).length > 31){ toast('SSID must be 31 bytes or less', false); return; }
    } catch(e) {
        if(ssid.length > 31){ toast('SSID must be 31 characters or less', false); return; }
    }
    const btn = document.querySelector('.bsave');
    if(!btn || btn.disabled) return;
    btn.disabled = true;
    btn.textContent = 'Saving...';
    const body = {ssid: ssid};
    const pwEl = document.getElementById('pw');
    const pwVal = pwEl ? pwEl.value : '';
    if (pwVal.length > 0) body.password = pwVal;
    const ipMode = document.getElementById('ipMode');
    const useStatic = !!(ipMode && ipMode.value === 'static');
    body.useStatic = useStatic;
    if (useStatic) {
        body.staticIp = (document.getElementById('staticIp') || {}).value || '';
        body.gateway  = (document.getElementById('gateway')  || {}).value || '';
        body.subnet   = (document.getElementById('subnet')   || {}).value || '255.255.255.0';
        body.dns      = (document.getElementById('dns')      || {}).value || '';
        if (!body.staticIp.trim() || !body.gateway.trim()) {
            btn.disabled = false;
            btn.innerHTML = '&#x1F4BE; Save &amp; Connect';
            toast('Static IP and Gateway are required', false);
            return;
        }
    }
    const lastKnownSSID = (typeof window._lastSSID === 'string') ? window._lastSSID : '';
    const ssidChanged = (ssid !== lastKnownSSID);
    fetchWithTimeout('/api/wifi', {
        method:'POST',
        headers:{'Content-Type':'application/json'},
        body:JSON.stringify(body)
    }, 15000)
    .then(r=>{
        if(!r.ok) return r.json().catch(()=>({error:'HTTP '+r.status})).then(e=>Promise.reject(e));
        return r.json();
    }).then(d=>{
        btn.disabled = false;
        btn.innerHTML = '&#x1F4BE; Save &amp; Connect';
        if(!d || typeof d !== 'object' || Array.isArray(d)){
            toast('Error: invalid response', false);
            return;
        }
        if(d.success){
            if(ssidChanged){
                toast('Credentials saved! Reconnecting...');
                setTimeout(()=>{ window.location.href='/'; }, 3000);
            } else {
                toast('Settings saved.');
            }
        } else {
            toast('Failed: '+(d.error||'Unknown'), false);
        }
    }).catch((e)=>{
        btn.disabled = false;
        btn.innerHTML = '&#x1F4BE; Save &amp; Connect';
        toast('Error: '+((e && e.error) || 'request failed'), false);
    });
}
loadWiFiStatus();
</script></body></html>)raw";

// =============================================================================
//  NTP PAGE
// =============================================================================
const char ntp_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Time</title>
<link rel="stylesheet" href="/style.css"></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp" class="cur">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle">Time &amp; NTP Settings</p>
<div class="card fcrd">
<div id="timeStatus" class="alert ai" style="display:none;margin-bottom:12px"></div>
<div class="fg">
<label>Timezone</label>
<select id="tz">
<option value="">Loading&hellip;</option>
</select>
<small id="tzInfo">Auto-DST handled by firmware. Transitions detected within 5 seconds.</small>
</div>
<div class="fg">
<label>Manual GMT Offset (seconds)</label>
<input type="number" id="gmt" readonly style="background:#ECEFF1;color:#607D8B">
<small>Read-only when a named timezone is selected. Select &quot;Manual Offset (custom GMT)&quot; and enter manual offset to override.</small>
</div>
<div class="fg">
<label>NTP Server</label>
<input type="text" id="srv" placeholder="time.google.com" required>
<small>Fallbacks: time.google.com &rarr; time.windows.com &rarr; time.cloudflare.com &rarr; time.facebook.com</small>
</div>
<div class="fg"><label>Auto Sync (hours, 1&ndash;24)</label><input type="number" id="shi" min="1" max="24" value="1"></div>
<div style="display:flex;gap:8px;flex-wrap:wrap;align-items:stretch">
<button class="btn bsave" style="flex:1;min-width:140px;margin-top:0;height:40px;padding:0 12px;background:#1565C0;color:#fff;border-radius:6px;font-size:13px;font-weight:600" onclick="save()">&#x1F4BE; Save Settings</button>
<button class="btn bsync" id="sbtn" style="flex:1;min-width:120px;margin-top:0;height:40px;padding:0 12px;background:#1565C0;color:#fff;border-radius:6px;font-size:13px;font-weight:600;white-space:nowrap" onclick="sync()">&#x1F504; Sync NTP</button>
<button class="btn bwarn" id="bsbtn" style="flex:1;min-width:130px;margin-top:0;height:40px;padding:0 12px;background:#1565C0;color:#fff;border-radius:6px;font-size:13px;font-weight:600;white-space:nowrap" onclick="syncFromBrowser()">&#x1F310; Sync Browser</button>
</div>
<small style="display:block;margin-top:12px;color:#90A4AE">Use <strong>Sync Browser</strong> when NTP servers are unreachable. <strong>NTP</strong> will automatically override browser time when available. <strong>DS3231 RTC Module</strong> is the primary time authority and maintains time across power cycles.</small>
</div>
</main>
<div id="toast"></div>
<script>
function toast(m,ok=true){const t=document.getElementById('toast');t.textContent=m;t.className='show '+(ok?'ok':'er');clearTimeout(t._t);t._t=setTimeout(()=>t.className='',3000);}
let lastNtpSyncAge = -1;
function fmtOff(s){const h=Math.floor(Math.abs(s)/3600);const m=Math.floor((Math.abs(s)%3600)/60);return (s<0?'-':'+')+h+(m?':'+String(m).padStart(2,'0'):'');}
function tick(){
  if(tick._inflight) return;
  tick._inflight = true;
  fetch('/api/time').then(r=>{if(!r.ok) throw new Error('HTTP '+r.status);return r.json();}).then(d=>{tick._inflight=false;document.getElementById('clk').textContent=d.time||'--:--:--';const de=document.getElementById('date');if(de)de.textContent=(d.weekday?d.weekday+' ':'')+(d.date||'--/--/----');const w=document.querySelector('.wd'),t=document.querySelector('.td');if(w)w.className='dot '+(d.wifi?'g':'r');if(t){let tc='y';const auth=(typeof d.authority==='string'&&d.authority)?d.authority:d.timeSource;if(auth==='ntp'){tc=(d.authorityStale===true)?'y':'g';}else if(auth==='browser')tc='y';else if(auth==='ds3231')tc='g';else if(auth==='internal_rtc')tc='y';else if(auth==='rtc')tc=(d.rtcPresent===true)?'g':'y';else tc='y';t.className='dot '+tc;}if(typeof d.ntpSyncAge === 'number' && d.ntpSyncAge !== 4294967295 && d.ntpSyncAge >= 0)lastNtpSyncAge=d.ntpSyncAge;updateTimeStatus(d);}).catch(()=>{tick._inflight=false;});}
function updateTimeStatus(d){
  const s=document.getElementById('timeStatus');
  s.style.display='block';
  let icon='',msg='',cls='ai';
  const auth = (typeof d.authority === 'string' && d.authority) ? d.authority : d.timeSource;
  const isStale = (d.authorityStale === true);
  if(auth==='ntp'){
    if(isStale){
      icon='&#x26A0;&#xFE0F;';
      msg='Time source: <strong>NTP Server</strong> — Stale, awaiting resync';
      cls='aw';
    }else{
      icon='&#x2705;';msg='Time source: <strong>NTP Server</strong> — High Accuracy';
      cls='ai';
    }
  }else if(auth==='browser'){
    icon='&#x1F310;';msg='Time source: <strong>Browser Sync</strong> — Moderate Accuracy';
    cls='aw';
  }else if(auth==='ds3231'){
    icon='&#x1F4BF;';msg='Time source: <strong>DS3231 Real Time Clock</strong> — High Accuracy';
    cls='ai';
  }else if(auth==='internal_rtc'){
    icon='&#x1F4BF;';msg='Time source: <strong>Internal RTC (NVS)</strong> — Moderate Accuracy';
    cls='aw';
  }else if(auth==='rtc'){
    if(d.rtcPresent){
      icon='&#x1F4BF;';msg='Time source: <strong>DS3231 Real Time Clock</strong> — High Accuracy';
      cls='ai';
    }else{
      icon='&#x1F4BF;';msg='Time source: <strong>Internal RTC (NVS)</strong> — Moderate Accuracy';
      cls='aw';
    }
  }else{
    icon='&#x26A0;&#xFE0F;';msg='Time source: <strong>None</strong> — Please sync time';
    cls='aw';
  }
  let rtcInfo = '';
  if(d.rtcPresent){
    rtcInfo = '<br><small>✅ DS3231 RTC detected on GPIO1/2';
    if(d.rtcSynced){
      const age = (typeof d.rtcSyncAge === 'number') ? d.rtcSyncAge : -1;
      if(age < 0 || age === 4294967295){
        rtcInfo += ' | Last sync: Never';
      } else {
        rtcInfo += ' | Last sync: ' + age + 's ago';
      }
    }
    rtcInfo += '</small>';
  } else {
    rtcInfo = '<br><small>⚠️ DS3231 RTC not detected</small>';
  }
  let dstInfo = '';
  if(d.tzName){
    const tzSafe = String(d.tzName).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
    dstInfo = '<br><small>🌍 Timezone: <strong>' + tzSafe + '</strong>';
    if(d.dstActive){
      dstInfo += ' — <span style="color:#E65100;font-weight:700">DST ACTIVE</span>';
    } else {
      dstInfo += ' — Standard Time';
    }
    dstInfo += '</small>';
  }
  s.innerHTML=icon+' '+msg+rtcInfo+dstInfo;
  s.className='alert '+cls;
}
setInterval(tick,1000);tick();

let tzList = [];
function loadTZ(){
  fetch('/api/timezones').then(r=>r.json()).then(d=>{
    tzList = d.timezones || [];
    const sel = document.getElementById('tz');
    sel.innerHTML = '';
    tzList.forEach(z=>{
      const o = document.createElement('option');
      o.value = z.name;
      o.textContent = z.name + ' (UTC' + fmtOff(z.offset) + (z.dst ? ' +DST' : '') + ')';
      sel.appendChild(o);
    });
    const manualOpt = document.createElement('option');
    manualOpt.value = 'Manual';
    manualOpt.textContent = 'Manual Offset (custom GMT)';
    sel.appendChild(manualOpt);
    fetch('/api/ntp').then(r=>r.json()).then(cfg=>{
      if (cfg.tzName && cfg.tzName !== 'Manual' && !tzList.some(z => z.name === cfg.tzName)) {
        const o = document.createElement('option');
        o.value = cfg.tzName;
        o.textContent = cfg.tzName + ' (' + fmtOff(cfg.gmtOffset || 0) + ')';
        sel.appendChild(o);
      }
      sel.value = cfg.tzName || 'UTC';
      const gmtEl = document.getElementById('gmt');
      if(gmtEl && typeof cfg.gmtOffset === 'number') gmtEl.value = cfg.gmtOffset;
      const srvEl = document.getElementById('srv');
      if(srvEl) srvEl.value = (typeof cfg.ntpServer === 'string' && cfg.ntpServer) ? cfg.ntpServer : 'time.google.com';
      const shiEl = document.getElementById('shi');
      if(shiEl) shiEl.value = (typeof cfg.syncHours === 'number' && cfg.syncHours >= 1 && cfg.syncHours <= 24) ? cfg.syncHours : 1;
      updateTzInfo(cfg);
      toggleGmtField();
    }).catch(()=>{});
  }).catch(()=>{
    document.getElementById('tz').innerHTML = '<option value="UTC">UTC</option>';
  });
  const selEl = document.getElementById('tz');
  if(selEl && !selEl._hasTzListener) {
    selEl.addEventListener('change', toggleGmtField);
    selEl._hasTzListener = true;
  }
}
function updateTzInfo(cfg){
  const info = document.getElementById('tzInfo');
  if(cfg.tzAutoDst){
    const dstH = (typeof cfg.dstOffset === 'number') ? (cfg.dstOffset/3600) : 0;
    info.textContent = 'Auto-DST enabled. Current DST: ' +
      (cfg.dstActive ? 'ACTIVE (+' + dstH + 'h)' : 'inactive') +
      '. Transitions detected within 5 seconds.';
  } else {
    info.textContent = 'Manual offset mode. DST not applied automatically.';
  }
  const gmtEl = document.getElementById('gmt');
  if(gmtEl && typeof cfg.gmtOffset === 'number') gmtEl.value = cfg.gmtOffset;
}

function toggleGmtField(){
  const tzEl = document.getElementById('tz');
  const gmtEl = document.getElementById('gmt');
  const info = document.getElementById('tzInfo');
  if(!tzEl || !gmtEl) return;
  const tzVal = tzEl.value;
  const isManual = (tzVal === 'Manual' || tzVal === '');
  gmtEl.readOnly = !isManual;
  gmtEl.style.background = isManual ? '#fff' : '#ECEFF1';
  gmtEl.style.color = isManual ? '#1A1A2E' : '#607D8B';
  if(isManual && info){
    info.textContent = 'Manual offset mode. Enter GMT offset in seconds (e.g. 20700 = UTC+5:45). DST not applied automatically.';
  }
}
function save(){
  const h=parseInt(document.getElementById('shi').value);
  if(isNaN(h)||h<1||h>24){toast('Sync interval must be 1\u201324 h',false);return;}
  const srvVal = document.getElementById('srv').value.trim();
  if(srvVal.length === 0){toast('NTP server cannot be empty', false); return;}
  if(srvVal.length >= 48){toast('NTP server must be 47 characters or less', false); return;}
  const body = {
    ntpServer: srvVal,
    syncHours: h
  };
  const tzVal = document.getElementById('tz').value;
  if(tzVal === 'Manual' || tzVal === ''){
    const gmtVal = parseInt(document.getElementById('gmt').value);
    if(isNaN(gmtVal) || gmtVal < -50400 || gmtVal > 50400){
      toast('GMT offset must be between -50400 and 50400 seconds', false);
      return;
    }
    body.gmtOffset = gmtVal;
  } else if(tzVal && tzVal.length > 0){
    body.tzName = tzVal;
  }
  fetch('/api/ntp',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)})
    .then(r=>r.json()).then(d=>{
      if(d.success){
        toast('NTP settings saved!');
        loadTZ();
        tick();
      } else {
        toast('Failed: '+d.error,false);
      }
    }).catch(()=>toast('Error',false));
}
function sync(){
  const b=document.getElementById('sbtn');
  b.disabled=true;b.textContent='Syncing\u2026';
  const preAge = lastNtpSyncAge;
  const startTs = Date.now();
  fetch('/api/ntp/sync',{method:'POST'}).then(r=>r.json()).then(d=>{
    if(!d.success){
      b.disabled=false;b.innerHTML='&#x1F504; Sync NTP';
      toast('Sync failed \u2014 ' + (d.error || 'check WiFi/NTP'), false);
      return;
    }
    toast('NTP sync initiated\u2026');
    let attempts = 0;
    const poll = setInterval(()=>{
      attempts++;
      fetch('/api/time').then(r=>r.json()).then(t=>{
        const age = (typeof t.ntpSyncAge !== 'number' || t.ntpSyncAge === 4294967295 || t.ntpSyncAge < 0) ? -1 : t.ntpSyncAge;
        const preAgeSafe = (typeof preAge === 'number' && preAge >= 0) ? preAge : -1;
        const auth = (typeof t.authority === 'string' && t.authority) ? t.authority : t.timeSource;
        const isFresh = (auth === 'ntp') && (age >= 0) && (age < 15);
        const isNewer = (preAgeSafe < 0) || (age >= 0 && age < preAgeSafe);
        if(isFresh && isNewer){
          clearInterval(poll);
          b.disabled=false;b.innerHTML='&#x1F504; Sync NTP';
          toast('Time synced via NTP!');
          tick();
        } else if(attempts >= 20 || (Date.now() - startTs) > 35000){
          clearInterval(poll);
          b.disabled=false;b.innerHTML='&#x1F504; Sync NTP';
          toast('NTP sync did not complete \u2014 check network', false);
        }
      }).catch(()=>{});
    }, 1000);
  }).catch(()=>{
    b.disabled=false;b.innerHTML='&#x1F504; Sync NTP';
    toast('Error',false);
  });
}
function syncFromBrowser(){
  const b=document.getElementById('bsbtn');
  b.disabled=true;
  b.textContent='Syncing from browser\u2026';
  const utcEpoch = Math.floor(Date.now() / 1000);
  fetch('/api/time/browser-sync', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({utc_epoch: utcEpoch})
  })
  .then(r => r.json())
  .then(d => {
    b.disabled = false;
    b.innerHTML = '&#x1F310; Sync Browser';
    if (d.success) {
      const clkEl = document.getElementById('clk');
      const dateEl = document.getElementById('date');
      const safeTime = (typeof d.local_time === 'string' && d.local_time) ? d.local_time : '--:--:--';
      const safeDate = (typeof d.local_date === 'string' && d.local_date) ? d.local_date : '--/--/----';
      const safeWday = (typeof d.weekday === 'string' && d.weekday) ? d.weekday : '';
      if(clkEl) clkEl.textContent = safeTime;
      if(dateEl) dateEl.textContent = (safeWday ? safeWday + ' ' : '') + safeDate;
      let msg = 'Time synced from browser! Local time: ' + safeTime + (safeDate !== '--/--/----' ? ' ' + safeDate : '');
      if(d.rtc_synced) msg += ' | DS3231 updated';
      toast(msg);
      tick();
    } else {
      toast('Sync failed: ' + (d.error || 'Unknown error'), false);
    }
  })
  .catch(() => {
    b.disabled = false;
    b.innerHTML = '&#x1F310; Sync Browser';
    toast('Error syncing time from browser', false);
  });
}
loadTZ();
</script></body></html>)raw";

// =============================================================================
//  AP PAGE
// =============================================================================
const char ap_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>AP</title>
<link rel="stylesheet" href="/style.css"></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap" class="cur">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle">Access Point Settings</p>
<div class="card fcrd">
<form onsubmit="return false" autocomplete="off">
<div class="alert aw">&#x26A0;&#xFE0F; Changing SSID, Password, Channel or Visibility will restart the AP and disconnect all clients. Reconnect to the new SSID afterward.</div>
<div style="background:#E3F2FD;padding:10px 12px;border-radius:6px;border-left:3px solid #1565C0;font-size:12px;color:#0D47A1;margin-bottom:12px;line-height:1.7">
<strong>Factory Default Credentials</strong> (restored after Factory Reset):<br>
AP SSID: <code style="background:#fff;padding:1px 5px;border-radius:3px;font-family:monospace">ESP32S3_16CH_Timer_Switch</code><br>
AP Password: <code style="background:#fff;padding:1px 5px;border-radius:3px;font-family:monospace">12345678</code><br>
<small style="color:#1565C0">Forgot your current password? Factory reset (System page, or hold BOOT 5s) restores these.</small>
</div>
<div class="fg"><label>AP SSID</label><input type="text" id="ssid" maxlength="31" required></div>
<div class="fg"><label>AP Password</label><input type="password" id="pw" minlength="8" maxlength="31" placeholder="Leave blank to keep current password"></div>
<div class="fg" style="margin-top:-6px"><label style="display:flex;align-items:center;gap:8px;cursor:pointer;text-transform:none;font-size:13px;font-weight:500;color:#1A1A2E"><input type="checkbox" id="clearPw" style="width:auto;margin:0"> Remove password (make AP open)</label></div>
<div class="fg">
<label>Channel (1&ndash;13)</label>
<select id="ch">
<option value="1">1</option><option value="2">2</option><option value="3">3</option>
<option value="4">4</option><option value="5">5</option><option value="6">6 (default)</option>
<option value="7">7</option><option value="8">8</option><option value="9">9</option>
<option value="10">10</option><option value="11">11</option><option value="12">12</option>
<option value="13">13</option>
</select>
<small>Lower interference: pick a channel not used by nearby networks.</small>
</div>
<div class="fg">
<label>SSID Visibility</label>
<select id="hidden">
<option value="0">Visible (broadcast SSID)</option>
<option value="1">Hidden (do not broadcast)</option>
</select>
</div>
<button type="button" class="btn bsave" onclick="save()" id="apSaveBtn">&#x1F4BE; Save Settings</button>
</form>
</div>
</main>
<div id="toast"></div>
<script>
function toast(m,ok=true){
  const t=document.getElementById('toast');
  if(!t) return;
  t.textContent = (typeof m === 'string') ? m : String(m == null ? '' : m);
  t.className='show '+(ok?'ok':'er');
  clearTimeout(t._t);
  t._t=setTimeout(()=>t.className='',3000);
}
function escapeHtml(text){const d=document.createElement('div');d.textContent=String(text==null?'':text);return d.innerHTML;}

function fetchWithTimeout(url, options, timeout){
  options = options || {};
  timeout = timeout || 10000;
  const controller = new AbortController();
  const timer = setTimeout(()=>controller.abort(), timeout);
  const opts = Object.assign({}, options, {signal: controller.signal});
  return fetch(url, opts).then(
    r => { clearTimeout(timer); return r; },
    e => { clearTimeout(timer); throw e; }
  );
}

let savingAP = false;
let tickIntervalId = null;

function tick(){
  if(tick._inflight) return;
  tick._inflight = true;
  fetchWithTimeout('/api/time', {}, 8000).then(r=>{
    if(!r.ok) throw new Error('HTTP '+r.status);
    return r.json();
  }).then(d=>{
    tick._inflight = false;
    if(!d || typeof d !== 'object' || Array.isArray(d)) return;
    const clkEl = document.getElementById('clk');
    if(clkEl) clkEl.textContent = d.time || '--:--:--';
    const de = document.getElementById('date');
    if(de) de.textContent = (d.weekday?d.weekday+' ':'')+(d.date||'--/--/----');
    const w = document.querySelector('.wd'), t = document.querySelector('.td');
    if(w) w.className='dot '+(d.wifi?'g':'r');
    if(t){
      let tc='y';
      const auth = (typeof d.authority === 'string' && d.authority) ? d.authority : d.timeSource;
      if(auth==='ntp'){
        tc = (d.authorityStale === true) ? 'y' : 'g';
      }
      else if(auth==='browser')tc='y';
      else if(auth==='ds3231')tc='g';
      else if(auth==='internal_rtc')tc='y';
      else if(auth==='rtc')tc=(d.rtcPresent === true) ? 'g' : 'y';
      else tc='y';
      t.className='dot '+tc;
    }
  }).catch(()=>{ tick._inflight = false; });
}
tickIntervalId = setInterval(tick,1000);
tick();

fetchWithTimeout('/api/ap', {}, 8000).then(r=>{
  if(!r.ok) throw new Error('HTTP '+r.status);
  return r.json();
}).then(d=>{
  if(!d || typeof d !== 'object' || Array.isArray(d)) return;
  const ssidEl = document.getElementById('ssid');
  if(ssidEl) ssidEl.value = d.ap_ssid || '';
  const chEl = document.getElementById('ch');
  if(chEl) chEl.value = d.ap_channel || 6;
  const hiddenEl = document.getElementById('hidden');
  if(hiddenEl) hiddenEl.value = d.ap_hidden ? '1' : '0';
  const pwEl = document.getElementById('pw');
  const clearEl = document.getElementById('clearPw');
  if(pwEl) pwEl.addEventListener('input', function(){ if(this.value.length > 0 && clearEl) clearEl.checked = false; });
  if(clearEl) clearEl.addEventListener('change', function(){ if(this.checked && pwEl) pwEl.value = ''; });
}).catch(()=>{
  toast('Could not load AP settings \u2014 check connection', false);
});

function save(){
  if(savingAP) return;
  const btn = document.getElementById('apSaveBtn') || document.querySelector('.bsave');

  const ssidEl = document.getElementById('ssid');
  if(!ssidEl){ toast('SSID field not found', false); return; }
  const ssid = (ssidEl.value || '').trim();
  if(!ssid){ toast('SSID cannot be empty', false); return; }
  if(ssid.length > 31){ toast('SSID must be 31 characters or less', false); return; }
  try {
    if(new TextEncoder().encode(ssid).length > 31){ toast('SSID too long (max 31 bytes)', false); return; }
  } catch(e) {}

  const pwEl = document.getElementById('pw');
  const pw = pwEl ? (pwEl.value || '') : '';
  const clearPwEl = document.getElementById('clearPw');
  const shouldClear = !!(clearPwEl && clearPwEl.checked);

  let pwBytes = pw.length;
  try { pwBytes = new TextEncoder().encode(pw).length; } catch(e) {}

  if(!shouldClear && pw.length > 0 && pw.length < 8){
    toast('Password must be 8+ characters or blank', false);
    return;
  }
  if(pwBytes > 31){
    toast('Password must be 31 bytes or less', false);
    return;
  }
  if(shouldClear && pw.length > 0){
    toast('Uncheck "Remove password" or clear the password field', false);
    return;
  }

  const chEl = document.getElementById('ch');
  const hiddenEl = document.getElementById('hidden');
  const body = {
    ap_ssid: ssid,
    ap_channel: chEl ? (parseInt(chEl.value) || 6) : 6,
    ap_hidden: hiddenEl ? (hiddenEl.value === '1') : false
  };

  if(shouldClear){
    body.ap_password = '';
  } else if(pw.length > 0){
    body.ap_password = pw;
  }

  savingAP = true;
  if(btn){ btn.disabled = true; btn.textContent = 'Saving...'; }

  let controller;
  let timeoutId;
  try {
    controller = new AbortController();
    timeoutId = setTimeout(() => controller.abort(), 15000);
  } catch(err) {
    savingAP = false;
    if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save Settings'; }
    toast('Error: browser does not support required features', false);
    return;
  }

  fetch('/api/ap', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify(body),
    signal: controller.signal
  })
  .then(r => {
    if(timeoutId !== undefined) clearTimeout(timeoutId);
    if(!r.ok){
      return r.json().then(e => Promise.reject(e)).catch(() => Promise.reject({error:'HTTP '+r.status}));
    }
    return r.json();
  })
  .then(d => {
    savingAP = false;
    if(!d || typeof d !== 'object' || Array.isArray(d)){
      toast('Error: invalid response from device', false);
      if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save Settings'; }
      return;
    }
    if(d.success){
      if(d.restarted){
        if(tickIntervalId !== null){ clearInterval(tickIntervalId); tickIntervalId = null; }
        toast('AP restarted \u2014 reconnect to new network', false);
        document.body.innerHTML = '<div style="text-align:center;padding:60px 20px;font-family:-apple-system,BlinkMacSystemFont,sans-serif;background:#EEF2F7;min-height:100vh;box-sizing:border-box">'
          + '<div style="background:#fff;max-width:420px;margin:0 auto;border-radius:12px;padding:32px 24px;box-shadow:0 4px 20px rgba(0,0,0,.1)">'
          + '<h2 style="color:#1565C0;margin:0 0 16px;font-size:20px">\u2705 AP Settings Saved</h2>'
          + '<p style="font-size:15px;color:#37474F;margin:0 0 20px">The Access Point has been restarted.</p>'
          + '<p style="font-size:14px;color:#607D8B;margin:0 0 8px">Reconnect to:</p>'
          + '<p style="font-size:18px;font-weight:700;color:#1565C0;margin:0 0 20px;word-break:break-word">' + escapeHtml(ssid) + '</p>'
          + '<p style="font-size:14px;color:#607D8B;margin:0 0 8px">Then open:</p>'
          + '<p style="font-size:16px;font-weight:700;margin:0"><a href="http://192.168.4.1/" style="color:#1565C0;text-decoration:none">192.168.4.1</a></p>'
          + '</div></div>';
      } else {
        toast('Settings saved!');
        if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save Settings'; }
      }
    } else {
      toast('Failed: ' + (d.error || 'Unknown error'), false);
      if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save Settings'; }
    }
  })
  .catch((e) => {
    if(timeoutId !== undefined) clearTimeout(timeoutId);
    savingAP = false;
    if(e && e.name === 'AbortError'){
      toast('Request timed out \u2014 AP may have restarted. Check your network.', false);
    } else if(e && (e.error || e.message)){
      const msg = e.error || e.message || 'request failed';
      if(typeof msg === 'string' && (msg.indexOf('Failed to fetch') >= 0 || msg.indexOf('NetworkError') >= 0)){
        toast('Network error \u2014 AP may have restarted. Check your network.', false);
      } else {
        toast('Error: ' + msg, false);
      }
    } else {
      toast('Error: request failed \u2014 AP may have restarted.', false);
    }
    if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save Settings'; }
  });
}
</script></body></html>)raw";

// =============================================================================
//  GPIO PAGE
// =============================================================================
const char gpio_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>GPIO</title>
<link rel="stylesheet" href="/style.css"></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio" class="cur">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle">GPIO Pin Configuration</p>

<div class="card fcrd">
<div class="alert ai">Configure which GPIO pins control your relays and set active level. Changes take effect immediately.</div>

<div class="fg">
<label>Global Active Level Mode</label>
<select id="globalMode" onchange="saveGlobalMode()">
<option value="0">Per-Relay Configuration (Individual)</option>
<option value="1">Global: All Relays Active LOW</option>
<option value="2">Global: All Relays Active HIGH</option>
</select>
<small>Global mode overrides individual relay active level settings. Active LOW means relay activates when pin is LOW. Active HIGH means relay activates when pin is HIGH.</small>
</div>

<div id="pinList">
<h3 style="margin-bottom:10px">Configured Relays (<span id="relayCount">0</span>)</h3>
<label style="display:flex;align-items:center;gap:8px;margin-bottom:10px;font-size:13px;font-weight:600;color:#607D8B;cursor:pointer"><input type="checkbox" id="showHiddenRelays" onchange="if(gpioData)renderGPIOPins(gpioData)" style="width:auto"> Show hidden relays</label>
<div id="pins"></div>
</div>

<hr>
<h3 style="margin-bottom:10px">Override Buttons (MCP1 @ 0x20)</h3>
<div id="btnInfo"></div>

</div>
</main>
<div id="toast"></div>
<script>
function toast(m,ok=true){const t=document.getElementById('toast');t.textContent=m;t.className='show '+(ok?'ok':'er');clearTimeout(t._t);t._t=setTimeout(()=>t.className='',3000);}
function tick(){if(tick._inflight)return;tick._inflight=true;fetch('/api/time').then(r=>{if(!r.ok) throw new Error('HTTP '+r.status);return r.json();}).then(d=>{tick._inflight=false;document.getElementById('clk').textContent=d.time||'--:--:--';const de=document.getElementById('date');if(de)de.textContent=(d.weekday?d.weekday+' ':'')+(d.date||'--/--/----');const w=document.querySelector('.wd'),t=document.querySelector('.td');if(w)w.className='dot '+(d.wifi?'g':'r');if(t){let tc='y';const auth=(typeof d.authority==='string'&&d.authority)?d.authority:d.timeSource;if(auth==='ntp'){tc=(d.authorityStale===true)?'y':'g';}else if(auth==='browser')tc='y';else if(auth==='ds3231')tc='g';else if(auth==='internal_rtc')tc='y';else if(auth==='rtc')tc=(d.rtcPresent===true)?'g':'y';else tc='y';t.className='dot '+tc;}}).catch(()=>{tick._inflight=false;});}
setInterval(tick,1000);tick();
// change gpio
const DEFAULT_PINS = [100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115];
function escapeHtml(text){const d=document.createElement('div');d.textContent=String(text==null?'':text);return d.innerHTML;}
function pinLabel(p){if(p>=100){const i=p-100;return 'MCP2 '+(i<8?'A':'B')+(i&7);}return 'GPIO '+p;}
let gpioData = null;
function saveGlobalMode() {
    const mode = parseInt(document.getElementById('globalMode').value);
    fetch('/api/gpio/global-mode', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify({mode: mode})
    }).then(r=>r.json()).then(d=>{
        if(d.success) {
            toast('Global active mode updated!');
            loadGPIO(); 
        } else {
            toast('Failed: '+d.error, false);
        }
    }).catch(()=>toast('Error', false));
}

function renderGPIOPins(d) {
    const globalMode = parseInt(document.getElementById('globalMode').value);
    const isGlobalMode = (globalMode === 1 || globalMode === 2);
    const globalModeText = (globalMode === 1) ? 'GLOBAL ACTIVE LOW' : (globalMode === 2) ? 'GLOBAL ACTIVE HIGH' : null;
    
    let pinsHtml = '';
    if(isGlobalMode) {
        pinsHtml = `<div style="background:#FFF3E0;padding:10px;border-radius:7px;margin-bottom:12px;border-left:4px solid #F9A825">
            <strong style="color:#E65100">⚠️ Global Mode Active:</strong> ${globalModeText}<br>
            <small style="color:#BF360C">Individual active level settings are currently overridden. Switch to "Per-Relay Configuration" to use individual settings.</small>
        </div>`;
    }
    
    const showHidden = !!(document.getElementById('showHiddenRelays') && document.getElementById('showHiddenRelays').checked);
    for(let i=0; i<d.count; i++) {
        const activeLow = d.activeLow ? d.activeLow[i] : true;
        const isHidden = (d.hidden && d.hidden[i]) ? true : false;
        if(isHidden && !showHidden) continue;
        const dimStyle = isHidden ? 'opacity:0.4;' : '';
        const hideBtnLabel = isHidden ? 'Show' : 'Hide';
        const hideBtnClass = isHidden ? 'bon-b' : 'boff-b';
        const displayName = escapeHtml((d.names && d.names[i]) ? d.names[i] : ('Relay ' + (i+1)));
        pinsHtml += `<div style="display:flex;align-items:center;gap:10px;padding:10px;border:1px solid #E3E8EF;border-radius:7px;margin-bottom:6px;background:#FAFAFA">
            <span style="font-weight:700;min-width:60px;${dimStyle}">${displayName}</span>
            <span style="flex:1;${dimStyle}"><strong>${pinLabel(d.pins[i])}</strong></span>
            <span style="flex:1;font-size:12px;${dimStyle}">Active: <strong>${activeLow ? 'LOW' : 'HIGH'}</strong></span>
            <button class="btn ${activeLow ? 'bon-b' : 'boff-b'}" 
                onclick="toggleActiveLow(${i})" 
                style="padding:5px 10px;font-size:11px" 
                title="Toggle active level"
                ${isGlobalMode ? 'disabled' : ''}>
                ${activeLow ? 'Set HIGH' : 'Set LOW'}
            </button>
            <button class="btn ${hideBtnClass}" onclick="toggleHide(${i})" style="padding:5px 10px;font-size:11px" title="${isHidden ? 'Show' : 'Hide'} this relay">${hideBtnLabel}</button>
        </div>`;
    }
    if(d.count === 0) pinsHtml += '<div style="color:#90A4AE;text-align:center;padding:20px">No relays configured.</div>';
    document.getElementById('pins').innerHTML = pinsHtml;

    renderButtonInfo(d);
}

function renderButtonInfo(d) {
    const showHidden = !!(document.getElementById('showHiddenRelays') && document.getElementById('showHiddenRelays').checked);
    let html = '';
    for(let i = 0; i < 16; i++) {
        if((d.hidden && d.hidden[i]) && !showHidden) continue;
        const pinChar = i < 8 ? 'A' : 'B';
        const pinBit = i & 7;
        const relayName = escapeHtml((d.names && d.names[i]) ? d.names[i] : ('Relay ' + (i+1)));
        const isHiddenBtn = (d.hidden && d.hidden[i]) ? true : false;
        const hiddenTag = isHiddenBtn ? ' <span style="color:#C62828;font-weight:700">(hidden)</span>' : '';
        const relayStatus = (d.count > i) ? ('→ Relay ' + (i+1) + ': ' + relayName + hiddenTag) : '→ no relay configured';
        html += `<div style="display:flex;align-items:center;gap:10px;padding:8px;border:1px solid #E3E8EF;border-radius:7px;margin-bottom:6px;background:#FAFAFA">
            <span style="font-weight:700;min-width:60px">Button ${i+1}</span>
            <span style="flex:1">MCP1 <strong>${pinChar}${pinBit}</strong></span>
            <span style="flex:1;font-size:12px">${relayStatus}</span>
        </div>`;
    }
    document.getElementById('btnInfo').innerHTML = html;
}

function loadGPIO() {
    fetch('/api/gpio').then(r=>r.json()).then(d=>{
        gpioData = d;
        document.getElementById('relayCount').textContent = d.count;
        
        fetch('/api/gpio/global-mode').then(r=>r.json()).then(data=>{
            if(data.mode !== undefined) {
                document.getElementById('globalMode').value = data.mode;
            }
            renderGPIOPins(d);
        }).catch(()=>{
            renderGPIOPins(d);
        });
    }).catch(()=>toast('Error loading GPIO config',false));
}

function toggleActiveLow(index) {
    fetch('/api/gpio/toggle-active-low', {
        method:'POST',
        headers:{'Content-Type':'application/json'},
        body:JSON.stringify({index:index})
    }).then(r=>r.json()).then(d=>{
        if(d.success) {
            toast('Active level: ' + (d.activeLow ? 'LOW' : 'HIGH'));
            loadGPIO();
        } else {
            toast('Failed: '+d.error, false);
        }
    }).catch(()=>toast('Error',false));
}

function toggleHide(index) {
    const current = (gpioData && gpioData.hidden && gpioData.hidden[index]) ? true : false;
    fetch('/api/gpio/hide', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify({index: index, hidden: !current})
    }).then(r=>r.json()).then(d=>{
        if(d.success) {
            toast(!current ? 'Relay hidden' : 'Relay shown');
            loadGPIO();
        } else {
            toast('Failed: '+d.error, false);
        }
    }).catch(()=>toast('Error', false));
}

loadGPIO();
</script></body></html>)raw";

// =============================================================================
//  CONDITIONS PAGE
// =============================================================================
const char condition_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Conditions</title>
<link rel="stylesheet" href="/style.css"></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a>
<a href="/sensors">Sensors</a>
<a href="/system">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle">Conditions — <span id="relayName">&hellip;</span> <a href="/" style="font-size:12px;color:#1565C0;text-decoration:none;margin-left:10px">&larr; back</a></p>
<div class="card" style="max-width:960px">
<div id="slotTabs" style="display:flex;gap:4px;margin-bottom:14px;flex-wrap:wrap"></div>
<div style="margin-bottom:12px">
<label style="display:flex;align-items:center;gap:8px;cursor:pointer;font-size:13px">
<input type="checkbox" id="applyAll" style="width:auto"> Apply to all 8 slots
</label>
</div>
<p style="font-weight:600;margin-bottom:10px;font-size:14px">Switch relay if the following conditions are met:</p>
<div id="conditionList" style="min-height:60px"></div>
<button type="button" class="btn bsave" id="saveBtn" onclick="saveAll()" style="margin-top:16px">&#x1F4BE; Save</button>
<small style="display:block;margin-top:12px;color:#90A4AE;font-size:11px">Conditions are evaluated continuously while the slot's timer is active (AUTO mode only). If any enabled condition is false, the relay won't switch on. Manual and button override ignore conditions.</small>
</div>
</main>
<div id="toast"></div>
<script>
function toast(m,ok=true){const t=document.getElementById('toast');t.textContent=m;t.className='show '+(ok?'ok':'er');clearTimeout(t._t);t._t=setTimeout(()=>t.className='',3000);}
function esc(s){const d=document.createElement('div');d.textContent=String(s==null?'':s);return d.innerHTML;}
const SRC_RELAY=0, SRC_BTN_OVR=16, SRC_SENSOR=32, SRC_RELAY_CYCLES=80, SRC_RELAY_DAYS_ON=96, SRC_CONSTANT=112;
let relayIdx=0, allSlots=[], savedSlots=[], currentSlot=0, dirtySlot=false, sourcesList=[];

function getRelayIdx(){const p=new URLSearchParams(window.location.search);const v=parseInt(p.get('relay'));return (isNaN(v)||v<0||v>=16)?0:v;}

async function buildSources(usedIds){
    const [relays,buttons,sensors]=await Promise.all([
        fetch('/api/relays').then(r=>r.json()).catch(()=>[]),
        fetch('/api/buttons').then(r=>r.json()).catch(()=>[]),
        fetch('/api/sensors').then(r=>r.json()).catch(()=>[])
    ]);
    const keep=id=>usedIds&&usedIds.has(id);
    const rVis=i=>(!relays.length||(i<relays.length&&!(relays[i]&&relays[i].hidden)));
    const sVis=i=>(!sensors.length||(i<sensors.length&&!(sensors[i]&&sensors[i].hidden)));
    const src=[];
    for(let i=0;i<16;i++) if(rVis(i)||keep(SRC_RELAY+i)) src.push({id:SRC_RELAY+i, name:(relays[i]&&relays[i].name)||('Relay '+(i+1)), group:'Relays'});
    for(let i=0;i<16;i++) if(rVis(i)||keep(SRC_BTN_OVR+i)) src.push({id:SRC_BTN_OVR+i, name:((buttons[i]&&buttons[i].name)||('Button '+(i+1)))+' override', group:'Buttons (Override)'});
    for(let i=0;i<48;i++) if(sVis(i)||keep(SRC_SENSOR+i)) src.push({id:SRC_SENSOR+i, name:(sensors[i]&&sensors[i].name)||('Sensor '+(i+1)), group:'Sensors'});
    for(let i=0;i<16;i++) if(rVis(i)||keep(SRC_RELAY_CYCLES+i)) src.push({id:SRC_RELAY_CYCLES+i, name:((relays[i]&&relays[i].name)||('Relay '+(i+1)))+' cycles', group:'Counters'});
    for(let i=0;i<16;i++) if(rVis(i)||keep(SRC_RELAY_DAYS_ON+i)) src.push({id:SRC_RELAY_DAYS_ON+i, name:((relays[i]&&relays[i].name)||('Relay '+(i+1)))+' days since ON', group:'Counters'});
    src.push({id:SRC_CONSTANT, name:'Constant (value)', group:''});
    return src;
}

function srcOptions(selected, withConstant){
    let html='', lastGroup=null;
    sourcesList.forEach(s=>{
        if(!withConstant && s.id===SRC_CONSTANT) return;
        if(s.group !== lastGroup){
            if(lastGroup!==null && lastGroup!=='') html+='</optgroup>';
            if(s.group) html+='<optgroup label="'+esc(s.group)+'">';
            lastGroup=s.group;
        }
        html+='<option value="'+s.id+'"'+(s.id===selected?' selected':'')+'>'+esc(s.name)+'</option>';
    });
    if(lastGroup!==null && lastGroup!=='') html+='</optgroup>';
    return html;
}

function renderLine(line, idx){
    const op=line.op;
    let rightHtml='';
    if(op===0 || op===1){
        rightHtml='<span style="flex:1;color:#90A4AE;font-size:11px;padding:6px 8px">(no value)</span>';
    } else if(op===8){
        rightHtml=`<input type="number" step="any" class="cond-val" data-idx="${idx}" data-field="rightVal1" value="${line.rightVal1}" placeholder="low" onchange="onValChange(${idx},'rightVal1',this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;min-width:70px">
                   <span style="color:#607D8B;font-size:12px">and</span>
                   <input type="number" step="any" class="cond-val" data-idx="${idx}" data-field="rightVal2" value="${line.rightVal2}" placeholder="high" onchange="onValChange(${idx},'rightVal2',this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;min-width:70px">`;
    } else {
        const isConst=(line.rightSource===SRC_CONSTANT);
        rightHtml=`<select class="cond-right" data-idx="${idx}" onchange="onRightChange(${idx},this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px">${srcOptions(line.rightSource, true)}</select>`;
        if(isConst) rightHtml+=`<input type="number" step="any" class="cond-val" data-idx="${idx}" data-field="rightVal1" value="${line.rightVal1}" placeholder="value" onchange="onValChange(${idx},'rightVal1',this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;min-width:70px">`;
    }
    const dim=line.enabled?'':'opacity:0.45;';
    return `<div style="display:flex;align-items:center;gap:6px;padding:6px;border:1px solid #E3E8EF;border-radius:6px;margin-bottom:5px;background:#FAFAFA;${dim}">
        <input type="checkbox" ${line.enabled?'checked':''} onchange="onEnableChange(${idx},this.checked)" title="Enable / disable this condition" style="width:auto">
        <select class="cond-left" data-idx="${idx}" onchange="onLeftChange(${idx},this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px">${srcOptions(line.leftSource, false)}</select>
        <select class="cond-op" data-idx="${idx}" onchange="onOpChange(${idx},this.value)" style="width:150px;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px">
            <option value="0"${op===0?' selected':''}>is HIGH</option>
            <option value="1"${op===1?' selected':''}>is LOW</option>
            <option value="2"${op===2?' selected':''}>is equal to</option>
            <option value="3"${op===3?' selected':''}>is not equal to</option>
            <option value="4"${op===4?' selected':''}>is less than</option>
            <option value="5"${op===5?' selected':''}>is less or equal</option>
            <option value="6"${op===6?' selected':''}>is greater than</option>
            <option value="7"${op===7?' selected':''}>is greater or equal</option>
            <option value="8"${op===8?' selected':''}>is between</option>
        </select>
        ${rightHtml}
        <button type="button" onclick="deleteLine(${idx})" title="Delete this condition" style="background:#E53935;color:#fff;border:none;width:26px;height:26px;border-radius:5px;cursor:pointer;font-size:14px;line-height:1">&#x00D7;</button>
    </div>`;
}

function renderSlotTabs(){
    const c=document.getElementById('slotTabs');
    let h='';
    for(let s=0;s<8;s++){
        const act=(s===currentSlot);
        const n=(allSlots[s]&&allSlots[s].lines)?allSlots[s].lines.length:0;
        h+=`<button type="button" onclick="selectSlot(${s})" style="padding:6px 12px;border:1px solid #CFD8DC;border-radius:6px;background:${act?'#1565C0':'#FAFAFA'};color:${act?'#fff':'#1A1A2E'};font-weight:600;font-size:13px;cursor:pointer">Slot ${s+1}${n?' ('+n+')':''}</button>`;
    }
    c.innerHTML=h;
}

function renderCurrentSlot(){
    const slot=allSlots[currentSlot];
    const c=document.getElementById('conditionList');
    if(!slot || !slot.lines || slot.lines.length===0){
        c.innerHTML='<div style="text-align:center;padding:20px;color:#90A4AE;font-size:13px">No conditions for this slot. Click "+ Add condition" to start.</div>';
        c.innerHTML+='<div style="text-align:center;margin-top:8px"><button type="button" class="btn bon-b" onclick="addLine()">+ Add condition</button></div>';
        return;
    }
    let h='';
    slot.lines.forEach((line,i)=>{h+=renderLine(line,i);});
    if(slot.lines.length<10) h+='<div style="text-align:center;margin-top:8px"><button type="button" class="btn bon-b" onclick="addLine()">+ Add condition</button></div>';
    else h+='<div style="text-align:center;padding:8px;color:#90A4AE;font-size:11px">Maximum 10 conditions reached</div>';
    c.innerHTML=h;
}

function askSaveSlot(nextSlot){
    let ov=document.getElementById('slotPrompt');
    if(!ov){
        ov=document.createElement('div'); ov.id='slotPrompt';
        ov.style.cssText='position:fixed;inset:0;background:rgba(0,0,0,.45);display:flex;align-items:center;justify-content:center;z-index:1000;padding:16px';
        ov.innerHTML='<div style="background:#fff;border-radius:10px;padding:18px;max-width:340px;width:100%;box-shadow:0 8px 28px rgba(0,0,0,.25)"><p id="spMsg" style="font-weight:600;margin-bottom:14px;color:#1A1A2E"></p><div style="display:flex;gap:8px;justify-content:flex-end"><button type="button" id="spNo" class="btn boff-b">No</button><button type="button" id="spYes" class="btn bon-b">Yes</button></div></div>';
        document.body.appendChild(ov);
    }
    document.getElementById('spMsg').textContent='Do you want to save changes to Slot '+(currentSlot+1)+'?';
    ov.style.display='flex';
    const yes=document.getElementById('spYes'), no=document.getElementById('spNo');
    yes.disabled=false; no.disabled=false;
    yes.onclick=async ()=>{
        yes.disabled=true; no.disabled=true;
        const ok=await saveAll(); ov.style.display='none';
        if(ok){currentSlot=nextSlot;renderSlotTabs();renderCurrentSlot();}
    };
    no.onclick=()=>{
        allSlots[currentSlot]=JSON.parse(JSON.stringify(savedSlots[currentSlot]||{lines:[]}));
        dirtySlot=false; ov.style.display='none';
        currentSlot=nextSlot;renderSlotTabs();renderCurrentSlot();
    };
}
function selectSlot(s){
    if(s===currentSlot) return;
    if(dirtySlot){askSaveSlot(s);return;}
    currentSlot=s;renderSlotTabs();renderCurrentSlot();
}
function onEnableChange(i,v){allSlots[currentSlot].lines[i].enabled=!!v;dirtySlot=true;renderCurrentSlot();}
function onLeftChange(i,v){allSlots[currentSlot].lines[i].leftSource=parseInt(v);dirtySlot=true;}
function onOpChange(i,v){allSlots[currentSlot].lines[i].op=parseInt(v);dirtySlot=true;renderCurrentSlot();}
function onRightChange(i,v){allSlots[currentSlot].lines[i].rightSource=parseInt(v);dirtySlot=true;renderCurrentSlot();}
function onValChange(i,f,v){const n=parseFloat(v);allSlots[currentSlot].lines[i][f]=isNaN(n)?0:n;dirtySlot=true;}
function addLine(){
    const slot=allSlots[currentSlot];
    if(!slot.lines) slot.lines=[];
    if(slot.lines.length>=10){toast('Max 10 conditions',false);return;}
    const defSrc=(sourcesList.find(s=>s.id>=SRC_SENSOR&&s.id<SRC_RELAY_CYCLES)||sourcesList.find(s=>s.id!==SRC_CONSTANT)||{id:SRC_SENSOR}).id;
    slot.lines.push({enabled:true,leftSource:defSrc,op:0,rightSource:SRC_CONSTANT,rightVal1:0,rightVal2:0});
    dirtySlot=true;renderSlotTabs();renderCurrentSlot();
}
function deleteLine(i){
    if(!confirm('Delete this condition?')) return;
    allSlots[currentSlot].lines.splice(i,1);
    dirtySlot=true;renderSlotTabs();renderCurrentSlot();
}

async function saveAll(){
    const btn=document.getElementById('saveBtn');
    if(btn){btn.disabled=true;btn.textContent='Saving...';}
    const applyAll=document.getElementById('applyAll').checked;
    const payload={
        relay:relayIdx,
        slot:currentSlot,
        applyToAll:applyAll,
        lines:(allSlots[currentSlot]&&allSlots[currentSlot].lines)?allSlots[currentSlot].lines:[]
    };
    try{
        const r=await fetch('/api/conditions/save',{
            method:'POST',
            headers:{'Content-Type':'application/json'},
            body:JSON.stringify(payload)
        });
        const d=await r.json();
        let ok=false;
        if(d.success){
            ok=true; dirtySlot=false;
            toast(applyAll?'Saved to all 8 slots':'Saved');
            if(applyAll){
                const lines=allSlots[currentSlot].lines||[];
                for(let s=0;s<8;s++) allSlots[s]={lines:JSON.parse(JSON.stringify(lines))};
                savedSlots=JSON.parse(JSON.stringify(allSlots));
                renderSlotTabs();
            }else{
                savedSlots[currentSlot]=JSON.parse(JSON.stringify(allSlots[currentSlot]||{lines:[]}));
            }
        }else toast('Failed: '+(d.error||''),false);
        if(btn){btn.disabled=false;btn.textContent='\u{1F4BE} Save';}
        return ok;
    }catch(e){toast('Error saving',false);}
    if(btn){btn.disabled=false;btn.textContent='\u{1F4BE} Save';}
    return false;
}

async function loadPage(){
    relayIdx=getRelayIdx();
    try{
        const relays=await fetch('/api/relays').then(r=>r.json()).catch(()=>[]);
        const name=(relays[relayIdx]&&relays[relayIdx].name)?relays[relayIdx].name:('Relay '+(relayIdx+1));
        document.getElementById('relayName').textContent=name;
    }catch(e){}
    try{
        const d=await fetch('/api/conditions?relay='+relayIdx).then(r=>r.json());
        allSlots=[];
        for(let s=0;s<8;s++){
            const slot=(d.slots&&d.slots[s])?d.slots[s]:{lines:[]};
            allSlots.push({lines:slot.lines||[]});
        }
    }catch(e){
        allSlots=[];
        for(let s=0;s<8;s++) allSlots.push({lines:[]});
    }
    const usedIds=new Set();
    allSlots.forEach(sl=>(sl.lines||[]).forEach(l=>{usedIds.add(l.leftSource);usedIds.add(l.rightSource);}));
    sourcesList=await buildSources(usedIds);
    savedSlots=JSON.parse(JSON.stringify(allSlots));
    dirtySlot=false;
    currentSlot=0;
    renderSlotTabs();
    renderCurrentSlot();
}

function tick(){
    if(tick._inflight) return;
    tick._inflight = true;
    fetch('/api/time').then(r=>r.json()).then(d=>{
        tick._inflight = false;
        document.getElementById('clk').textContent=d.time||'--:--:--';
        const de=document.getElementById('date');
        if(de) de.textContent=(d.weekday?d.weekday+' ':'')+(d.date||'--/--/----');
        const w=document.querySelector('.wd'), t=document.querySelector('.td');
        if(w) w.className='dot '+(d.wifi?'g':'r');
        if(t){
            let tc='y';
            const auth=(typeof d.authority==='string'&&d.authority)?d.authority:d.timeSource;
            if(auth==='ntp') tc=(d.authorityStale===true)?'y':'g';
            else if(auth==='browser') tc='y';
            else if(auth==='ds3231') tc='g';
            else if(auth==='internal_rtc') tc='y';
            else if(auth==='rtc') tc=(d.rtcPresent===true)?'g':'y';
            else tc='y';
            t.className='dot '+tc;
        }
    }).catch(()=>{ tick._inflight = false; });
}
setInterval(tick,1000);tick();
loadPage();

</script></body></html>)raw";

const char system_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>System</title>
<link rel="stylesheet" href="/style.css"></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system" class="cur">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle">System Information &amp; Settings</p>
<div class="ibar" id="ibar">
<div class="ibox"><div class="l">STA IP</div><div class="v" id="sip">&hellip;</div></div>
<div class="ibox"><div class="l">AP IP</div><div class="v" id="sap">&hellip;</div></div>
<div class="ibox"><div class="l">Free Heap</div><div class="v" id="shp">&hellip;</div></div>
<div class="ibox"><div class="l">Uptime</div><div class="v" id="sup">&hellip;</div></div>
<div class="ibox"><div class="l">WiFi RSSI</div><div class="v" id="srs">&hellip;</div></div>
<div class="ibox"><div class="l">Last Sync Source</div><div class="v" id="stsrc" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l">Current Authority</div><div class="v" id="sauth" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l">Timezone</div><div class="v" id="stz" style="font-size:13px;word-break:break-word">&hellip;</div></div>
<div class="ibox"><div class="l">DST Status</div><div class="v" id="sdst" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l">UTC Epoch</div><div class="v" id="sutc" style="font-size:11px">&hellip;</div></div>
<div class="ibox"><div class="l">NTP Last Sync</div><div class="v" id="snt">&hellip;</div></div>
<div class="ibox"><div class="l">Last Browser Sync</div><div class="v" id="sbs">&hellip;</div></div>
<div class="ibox"><div class="l">NTP Server</div><div class="v" id="sns" style="font-size:12px;word-break:break-all">&hellip;</div></div>
<div class="ibox"><div class="l">Chip Model</div><div class="v" id="sch">&hellip;</div></div>
<div class="ibox"><div class="l">mDNS Hostname</div><div class="v" id="smdns">&hellip;</div></div>
<div class="ibox"><div class="l">Relay Count</div><div class="v" id="src">&hellip;</div></div>
<div class="ibox"><div class="l">GMT Offset</div><div class="v" id="sgmt" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l">Drift Comp</div><div class="v" id="sdrift" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l">GPIO Mode</div><div class="v" id="sactmode" style="font-size:12px">&hellip;</div></div>
<div class="ibox"><div class="l">DS3231 RTC</div><div class="v" id="srtc">&hellip;</div></div>
<div class="ibox"><div class="l">DS3231 Last Sync</div><div class="v" id="srtcsync">&hellip;</div></div>
<div class="ibox"><div class="l">DS3231 Temp</div><div class="v" id="srtctemp">&hellip;</div></div>
<div class="ibox"><div class="l">Sync Direction</div><div class="v" id="ssyncdir" style="font-size:12px;color:#7B1FA2;word-break:break-word">&hellip;</div></div>
<div class="ibox"><div class="l">WiFi Station</div><div class="v" id="stawifi">&hellip;</div></div>
</div>

<div class="card fcrd">
<p style="font-weight:700;margin-bottom:12px">Web password</p>
<p style="color:#90A4AE;font-size:12px;margin-bottom:10px">
Optional. When set, the browser asks once for access (username <strong>admin</strong> + your password).
Refresh stays logged in. Leave empty to disable. 4–16 letters or numbers.
</p>
<div class="fg"><label>New password</label>
<input type="password" id="webPass" maxlength="16" placeholder="e.g. 1234" autocomplete="new-password" style="max-width:50%;width:50%">
</div>
<div class="fg"><label>Confirm</label>
<input type="password" id="webPass2" maxlength="16" placeholder="repeat password" autocomplete="new-password" style="max-width:50%;width:50%">
</div>
<p id="authState" style="font-size:12px;margin-bottom:8px;color:#607D8B">Status: …</p>
<div style="display:flex;gap:8px;flex-wrap:wrap">
<button type="button" class="btn bsave" style="width:auto;margin:0" onclick="saveWebPass()">Save password</button>
<button type="button" class="btn baut" style="width:auto;margin:0" onclick="clearWebPass()">Clear (disable)</button>
</div>
</div>

<div class="card fcrd">
<p style="font-weight:700;margin-bottom:12px">Device Control</p>
<div style="display:flex;gap:8px;flex-wrap:wrap;justify-content:center">
<button class="btn bwarn" onclick="rst()" style="padding:9px 18px;border-radius:6px;font-size:13px;font-weight:600">&#x1F504; Verify Services</button>
<button class="btn bdanger" onclick="fct()" style="padding:9px 18px;border-radius:6px;font-size:13px;font-weight:600">&#x26A0; Factory Reset</button>
</div>
<p style="color:#90A4AE;font-size:12px;margin-top:10px">Factory reset clears all the settings.<br>Alternatively, hold the <strong>BOOT button</strong> for 5 seconds to trigger a hardware factory reset.</p>
</div>
</main>
<div id="toast"></div>
<script>
function toast(m,ok=true){const t=document.getElementById('toast');t.textContent=m;t.className='show '+(ok?'ok':'er');clearTimeout(t._t);t._t=setTimeout(()=>t.className='',3000);}

function tick(){
  if(tick._inflight) return;
  tick._inflight = true;
  fetch('/api/time').then(r=>{
    if(!r.ok) throw new Error('HTTP '+r.status);
    return r.json();
  }).then(d=>{
    tick._inflight = false;
    if(!d || typeof d !== 'object') return;
    const clkEl = document.getElementById('clk');
    if(clkEl) clkEl.textContent = (typeof d.time === 'string' && d.time) ? d.time : '--:--:--';
    const de = document.getElementById('date');
    if(de){
      const wk = (typeof d.weekday === 'string' && d.weekday) ? d.weekday + ' ' : '';
      const dt = (typeof d.date === 'string' && d.date) ? d.date : '--/--/----';
      de.textContent = wk + dt;
    }
    const w = document.querySelector('.wd');
    const t = document.querySelector('.td');
    if(w) w.className = 'dot ' + (d.wifi ? 'g' : 'r');
    if(t){
      let tc = 'y';
      const auth = (typeof d.authority === 'string' && d.authority) ? d.authority : d.timeSource;
      if(auth === 'ntp'){
        tc = (d.authorityStale === true) ? 'y' : 'g';
      }
      else if(auth === 'browser') tc = 'y';
      else if(auth === 'ds3231') tc = 'g';
      else if(auth === 'internal_rtc') tc = 'y';
      else if(auth === 'rtc') tc = (d.rtcPresent === true) ? 'g' : 'y';
      else tc = 'y';
      t.className = 'dot ' + tc;
    }
  }).catch(()=>{ tick._inflight = false; });
}
setInterval(tick,1000);tick();

function fmtUp(s){
  if(typeof s !== 'number' || !isFinite(s) || s < 0) s = 0;
  s = Math.floor(s);
  const d = Math.floor(s / 86400);
  const h = Math.floor((s % 86400) / 3600);
  const m = Math.floor((s % 3600) / 60);
  const ss = s % 60;
  if (d > 0) return d + 'd ' + h + 'h ' + m + 'm';
  if (h > 0) return h + 'h ' + m + 'm ' + ss + 's';
  if (m > 0) return m + 'm ' + ss + 's';
  return ss + 's';
}

function fmtAge(s){
  if(typeof s !== 'number' || !isFinite(s) || s < 0 || s === 4294967295) return 'Never';
  s = Math.floor(s);
  if(s < 60) return 'Just now';
  if(s < 3600) return Math.floor(s/60) + ' min ago';
  const h = Math.floor(s/3600);
  return h + 'h ' + Math.floor((s%3600)/60) + 'm ago';
}

function rssiDesc(r){
  if(typeof r !== 'number' || !isFinite(r) || r === 0) return '\u2014';
  return r + 'dBm (' + (r>=-50?'Excellent':r>=-60?'Good':r>=-70?'Fair':'Weak') + ')';
}

function formatGmtOffset(sec){
  if(typeof sec !== 'number' || !isFinite(sec)) sec = 0;
  const sign = sec >= 0 ? '+' : '-';
  const absG = Math.abs(sec);
  const gh = Math.floor(absG / 3600);
  const gmn = Math.floor((absG % 3600) / 60);
  const gss = absG % 60;
  let s = 'UTC' + sign + gh;
  if(gmn !== 0 || gss !== 0){
    s += ':' + String(gmn).padStart(2, '0');
    if(gss !== 0) s += ':' + String(gss).padStart(2, '0');
  }
  return s;
}

function safeAge(v){
  return (typeof v === 'number' && isFinite(v) && v >= 0 && v !== 4294967295) ? Math.floor(v) : -1;
}

function loadSys(){
  if(loadSys._inflight) return;
  loadSys._inflight = true;
  fetch('/api/system').then(r=>{
    if(!r.ok) throw new Error('HTTP '+r.status);
    return r.json();
  }).then(d=>{
    loadSys._inflight = false;
    if(!d || typeof d !== 'object' || Array.isArray(d) || Object.keys(d).length === 0) return;
    const as = document.getElementById('authState');
    if (as) {
      as.textContent = d.authEnabled
        ? 'Status: protection ON (username: admin)'
        : 'Status: protection OFF (open access)';
      as.style.color = d.authEnabled ? '#2E7D32' : '#607D8B';
    }

    const sipEl = document.getElementById('sip');
    if(sipEl) sipEl.textContent = (d.wifiConnected && typeof d.ip === 'string' && d.ip && d.ip !== '0.0.0.0') ? d.ip : '(not connected)';

    const sapEl = document.getElementById('sap');
    if(sapEl) sapEl.textContent = (typeof d.ap_ip === 'string' && d.ap_ip && d.ap_ip !== '0.0.0.0') ? d.ap_ip : '\u2014';

    const shpEl = document.getElementById('shp');
    if(shpEl){
      const fh = (typeof d.freeHeap === 'number' && isFinite(d.freeHeap)) ? d.freeHeap : 0;
      shpEl.textContent = (fh/1024).toFixed(1) + ' KB';
    }

    const supEl = document.getElementById('sup');
    if(supEl) supEl.textContent = fmtUp(d.uptime);

    const srsEl = document.getElementById('srs');
    if(srsEl) srsEl.textContent = d.wifiConnected ? rssiDesc(d.rssi) : '\u2014';

    const tsrcEl = document.getElementById('stsrc');
    if(tsrcEl){
      const tsrc = (typeof d.timeSource === 'string' && d.timeSource) ? d.timeSource : 'None';
      let tsrcStyle = 'color:#C62828';
      if(tsrc === 'NTP') tsrcStyle = 'color:#2E7D32';
      else if(tsrc === 'Browser') tsrcStyle = 'color:#1565C0';
      else if(tsrc === 'DS3231') tsrcStyle = 'color:#7B1FA2';
      else if(tsrc === 'Internal RTC') tsrcStyle = 'color:#7B1FA2';
      tsrcEl.style.cssText = 'font-size:13px;font-weight:700;' + tsrcStyle;
      tsrcEl.textContent = tsrc;
    }

    const sauthEl = document.getElementById('sauth');
    if(sauthEl){
      const auth = (typeof d.authority === 'string' && d.authority) ? d.authority : '';
      let authLabel = '—';
      let authStyle = 'color:#C62828';
      if(auth === 'ntp'){
        authLabel = (d.authorityStale === true) ? 'NTP (stale)' : 'NTP';
        authStyle = (d.authorityStale === true) ? 'color:#F9A825' : 'color:#2E7D32';
      } else if(auth === 'browser'){
        authLabel = 'Browser';
        authStyle = 'color:#1565C0';
      } else if(auth === 'ds3231'){
        authLabel = 'DS3231';
        authStyle = 'color:#7B1FA2';
      } else if(auth === 'internal_rtc'){
        authLabel = 'Internal RTC';
        authStyle = 'color:#F9A825';
      } else if(auth === 'none'){
        authLabel = 'None';
        authStyle = 'color:#C62828';
      }
      sauthEl.style.cssText = 'font-size:13px;font-weight:700;' + authStyle;
      sauthEl.textContent = authLabel;
    }

    const stzEl = document.getElementById('stz');
    if(stzEl) stzEl.textContent = (typeof d.tzName === 'string' && d.tzName) ? d.tzName : '\u2014';

    const dstEl = document.getElementById('sdst');
    if(dstEl){
      const dstSec = (typeof d.dstOffset === 'number' && isFinite(d.dstOffset)) ? d.dstOffset : 0;
      if(d.dstActive){
        const dstH = Math.round(dstSec/3600*100)/100;
        dstEl.textContent = '\u{1F31E} ACTIVE (+' + dstH + 'h)';
        dstEl.style.color = '#E65100';
      } else {
        dstEl.textContent = '\u2744\uFE0F Standard';
        dstEl.style.color = '#1565C0';
      }
    }

    const sutcEl = document.getElementById('sutc');
    if(sutcEl){
      const utcStr = (typeof d.utcEpoch === 'string') ? d.utcEpoch : String(d.utcEpoch || '');
      sutcEl.textContent = (utcStr && utcStr !== '0') ? utcStr : '\u2014';
    }

    const sntEl = document.getElementById('snt');
    if(sntEl){
      const ntpAge = safeAge(d.ntpSyncAge);
      sntEl.textContent = ntpAge >= 0 ? fmtAge(ntpAge) : 'Never';
    }

    const sbsEl = document.getElementById('sbs');
    if(sbsEl){
      const bsAge = safeAge(d.browserSyncAge);
      sbsEl.textContent = bsAge >= 0 ? fmtAge(bsAge) : 'Never';
    }

    const snsEl = document.getElementById('sns');
    if(snsEl) snsEl.textContent = (typeof d.ntpServer === 'string' && d.ntpServer) ? d.ntpServer : '\u2014';

    const schEl = document.getElementById('sch');
    if(schEl) schEl.textContent = (typeof d.chipModel === 'string' && d.chipModel) ? d.chipModel : 'ESP32S3';

    const smdnsEl = document.getElementById('smdns');
    if(smdnsEl){
      if(d.mdnsStarted){
        smdnsEl.textContent = (typeof d.mdnsHostname === 'string' && d.mdnsHostname) ? d.mdnsHostname + '.local' : '\u2014';
      } else {
        smdnsEl.textContent = 'Not running';
      }
    }

    const srcEl = document.getElementById('src');
    if(srcEl){
      const rc = (typeof d.relayCount === 'number' && isFinite(d.relayCount)) ? d.relayCount : 0;
      const mr = (typeof d.maxRelays === 'number' && isFinite(d.maxRelays)) ? d.maxRelays : 16;
      srcEl.textContent = rc + ' / ' + mr;
    }

    const sgmtEl = document.getElementById('sgmt');
    if(sgmtEl) sgmtEl.textContent = formatGmtOffset(d.gmtOffset);

    const sdriftEl = document.getElementById('sdrift');
    if(sdriftEl){
      const dc = (typeof d.driftComp === 'number' && isFinite(d.driftComp) && d.driftComp > 0) ? d.driftComp : 1.0;
      sdriftEl.textContent = dc.toFixed(4);
    }

    const sactEl = document.getElementById('sactmode');
    if(sactEl){
      let modeText = '\u{1F527} Per-Relay';
      if(d.globalActiveMode === 1) modeText = '\u{1F30D} Global LOW';
      else if(d.globalActiveMode === 2) modeText = '\u{1F30D} Global HIGH';
      sactEl.textContent = modeText;
    }

    const srtcEl = document.getElementById('srtc');
    if(srtcEl){
      srtcEl.textContent = d.rtcPresent ? '\u2705 Present' : '\u274C Not detected';
      srtcEl.style.color = d.rtcPresent ? '#2E7D32' : '#C62828';
    }

    const srtcsyncEl = document.getElementById('srtcsync');
    if(srtcsyncEl){
      const rtcAge = safeAge(d.rtcSyncAge);
      srtcsyncEl.textContent = rtcAge >= 0 ? fmtAge(rtcAge) : 'Never';
    }

    const tEl = document.getElementById('srtctemp');
    if(tEl){
      if(d.rtcTemp === null || d.rtcTemp === undefined || typeof d.rtcTemp !== 'number' || !isFinite(d.rtcTemp)){
        tEl.textContent = '\u2014';
        tEl.style.color = '#90A4AE';
      } else {
        tEl.textContent = d.rtcTemp.toFixed(2) + ' \u00B0C';
        if(d.rtcTemp < 0)        tEl.style.color = '#0D47A1';
        else if(d.rtcTemp < 10)  tEl.style.color = '#1565C0';
        else if(d.rtcTemp < 20)  tEl.style.color = '#0288D1';
        else if(d.rtcTemp < 30)  tEl.style.color = '#2E7D32';
        else if(d.rtcTemp < 40)  tEl.style.color = '#F9A825';
        else if(d.rtcTemp < 50)  tEl.style.color = '#EF6C00';
        else                     tEl.style.color = '#C62828';
      }
    }

    const ssyncEl = document.getElementById('ssyncdir');
    if(ssyncEl){
      ssyncEl.textContent = (typeof d.syncDirection === 'string' && d.syncDirection) ? d.syncDirection : 'Not available';
    }

    const stawifiEl = document.getElementById('stawifi');
    if(stawifiEl){
      const staStatus = d.staEnabled ? (d.wifiConnected ? '\u2705 Connected' : '\u26A0\uFE0F Enabled but disconnected') : '\u274C Disabled';
      stawifiEl.textContent = staStatus;
      if(d.staEnabled && d.wifiConnected) stawifiEl.style.color = '#2E7D32';
      else if(d.staEnabled) stawifiEl.style.color = '#F9A825';
      else stawifiEl.style.color = '#C62828';
    }
  }).catch(()=>{
    loadSys._inflight = false;
    ['sip','sap','shp','sup','srs','stsrc','sauth','stz','sdst','sutc','snt','sbs','sns','sch','smdns','src','sgmt','sdrift','sactmode','srtc','srtcsync','srtctemp','ssyncdir','stawifi'].forEach(id=>{
      const el = document.getElementById(id);
      if(el && el.textContent === '\u2026') el.textContent = '\u2014';
    });
    const el = document.getElementById('stsrc');
    if(el && !el.textContent) el.textContent = '\u2014';
  });
}
function saveWebPass(){
  const a = (document.getElementById('webPass') || {}).value || '';
  const b = (document.getElementById('webPass2') || {}).value || '';
  if (a.length < 4 || a.length > 16) { toast('Password must be 4-16 characters', false); return; }
  if (a !== b) { toast('Passwords do not match', false); return; }
  if (!/^[A-Za-z0-9]+$/.test(a)) { toast('Letters and numbers only', false); return; }
  fetch('/api/password', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({password: a})
  }).then(r=>r.json()).then(d=>{
    if (d && d.success) {
      toast('Password saved — use username admin');
      const el = document.getElementById('webPass'); if (el) el.value='';
      const el2 = document.getElementById('webPass2'); if (el2) el2.value='';
      loadSys();
    } else toast((d && d.error) || 'Failed', false);
  }).catch(()=>toast('Error', false));
}
function clearWebPass(){
  if (!confirm('Disable web password protection?')) return;
  fetch('/api/password', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({password: ''})
  }).then(r=>r.json()).then(d=>{
    if (d && d.success) { toast('Password cleared — UI is open'); loadSys(); }
    else toast('Failed', false);
  }).catch(()=>toast('Error', false));
}

loadSys();
setInterval(loadSys, 5000);

function rst(){
  if(!confirm('Verify all services without restarting? This will check WiFi, web server, DNS, and mDNS.'))return;
  fetch('/api/reset',{method:'POST'}).then(r=>r.json()).then(d=>{
    if(d && d.success)toast('Services verified!');
    else toast('Verification failed',false);
  }).catch(()=>toast('Error',false));
}

function fct(){
  if(!confirm('FACTORY RESET \u2014 ALL settings will be erased. Continue?'))return;
  fetch('/api/factory-reset',{method:'POST'}).then(r=>r.json()).then(d=>{
    if(d && d.success)toast('Factory reset complete');
    else toast('Reset failed',false);
  }).catch(()=>{});
  setTimeout(()=>window.location.reload(),15000);
}
</script></body></html>)raw";

// =============================================================================
//  SENSORS PAGE
// =============================================================================
const char sensor_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Sensors</title>
<link rel="stylesheet" href="/style.css"></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a>
<a href="/sensors" class="cur">Sensors</a><a href="/system">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle">Sensors</p>
<div class="card fcrd" style="max-width:900px">
<label style="display:flex;align-items:center;gap:8px;margin-bottom:10px;font-size:13px;font-weight:600;color:#607D8B;cursor:pointer"><input type="checkbox" id="showHiddenSensors" onchange="render()" style="width:auto"> Show hidden sensors</label>
<div id="sensorList"></div>
</div>
</main>
<div id="toast"></div>
<script>
function toast(m,ok=true){const t=document.getElementById('toast');t.textContent=m;t.className='show '+(ok?'ok':'er');clearTimeout(t._t);t._t=setTimeout(()=>t.className='',3000);}
function escapeHtml(text){const d=document.createElement('div');d.textContent=String(text==null?'':text);return d.innerHTML;}
function clampUtf8(str,maxBytes){let b=0,out='';for(let i=0;i<str.length;i++){const c=str.charCodeAt(i);let s=c<0x80?1:c<0x800?2:(c>=0xD800&&c<=0xDBFF&&i+1<str.length&&str.charCodeAt(i+1)>=0xDC00&&str.charCodeAt(i+1)<=0xDFFF)?4:3;if(b+s>maxBytes)break;b+=s;out+=s===4?(str[i]+str[++i]):str[i];}return out;}

let sensors = [];
let editingSensor = -1;
let editingInput = null;
let editSuppressBlur = false;
let calOpen = -1;

function loadSensors() {
    if(editingSensor !== -1) return;
    if(calOpen !== -1) { updateValues(); return; }
    fetch('/api/sensors').then(r=>r.json()).then(d=>{
        if(!Array.isArray(d)) return;
        sensors = d;
        render();
    }).catch(()=>{});
}

function updateValues() {
    fetch('/api/sensors').then(r=>r.json()).then(d=>{
        if(!Array.isArray(d)) return;
        d.forEach((s, i) => {
            const span = document.getElementById('val_' + i);
            if (!span) return;
            const color = s.value === 'HIGH' ? '#2E7D32' : (s.value === 'LOW' ? '#C62828' : '#607D8B');
            span.style.color = color;
            span.textContent = s.valueDisplay || s.value || '?';
        });
    }).catch(()=>{});
}

function render() {
    const list = document.getElementById('sensorList');
    if(!list) return;
    const showHidden = !!(document.getElementById('showHiddenSensors') && document.getElementById('showHiddenSensors').checked);
    let html = '';
    sensors.forEach((s, i) => {
        const isHidden = s.hidden;
        if(isHidden && !showHidden) return;
        const dimStyle = isHidden ? 'opacity:0.4;' : '';
        const hideLabel = isHidden ? 'Show' : 'Hide';
        const hideBtnClass = isHidden ? 'bon-b' : 'boff-b';
        const valueColor = s.value === 'HIGH' ? '#2E7D32' : (s.value === 'LOW' ? '#C62828' : '#607D8B');
        const displayVal = s.valueDisplay || s.value || '?';
        const rawLowVal     = (typeof s.rawLow     === 'number') ? s.rawLow     : 0;
        const rawHighVal    = (typeof s.rawHigh    === 'number') ? s.rawHigh    : 1;
        const scaledLowVal  = (typeof s.scaledLow  === 'number') ? s.scaledLow  : 0;
        const scaledHighVal = (typeof s.scaledHigh === 'number') ? s.scaledHigh : 1;
        const unitVal = s.unit || '';
        html += '<div style="display:flex;align-items:center;gap:10px;padding:10px;border:1px solid #E3E8EF;border-radius:7px;margin-bottom:6px;background:#FAFAFA">'
            + '<span style="font-weight:700;min-width:140px;cursor:pointer;padding:2px 4px;border-radius:4px;' + dimStyle + '" ondblclick="editName(' + i + ')" id="name_' + i + '" title="Double-click to rename">' + escapeHtml(s.name) + '</span>'
            + '<span style="flex:1;font-size:12px;color:#607D8B;' + dimStyle + '">' + s.typeStr + ' <strong>' + s.pinLabel + '</strong></span>'
            + '<span id="val_' + i + '" style="flex:1;font-size:14px;font-weight:700;color:' + valueColor + ';' + dimStyle + '">' + escapeHtml(displayVal) + '</span>'
            + '<label style="font-size:11px;white-space:nowrap"><input type="checkbox" style="width:auto" ' + (disp[i] === '1' ? 'checked' : '') + ' onchange="setDisp(' + i + ',this.checked)"> Display</label>'
            + '<button class="btn baut" onclick="toggleCal(' + i + ')" style="padding:5px 10px;font-size:11px" title="Calibrate">&#x2699;</button>'
            + '<button class="btn ' + hideBtnClass + '" onclick="toggleHide(' + i + ')" style="padding:5px 10px;font-size:11px">' + hideLabel + '</button>'
            + '</div>'
            + '<div id="cal_' + i + '" style="display:' + (calOpen === i ? 'block' : 'none') + ';padding:12px;background:#F0F7FF;border:1px solid #90CAF9;border-radius:7px;margin-bottom:8px">'
            + '<div style="display:grid;grid-template-columns:1fr 1fr 1fr;gap:10px;margin-bottom:8px">'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">RAW LOW'
            + '<input id="rl_' + i + '" type="number" step="any" value="' + rawLowVal + '" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">RAW HIGH'
            + '<input id="rh_' + i + '" type="number" step="any" value="' + rawHighVal + '" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">UNIT'
            + '<input id="un_' + i + '" type="text" maxlength="7" value="' + escapeHtml(unitVal) + '" placeholder="%" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">SCALED LOW'
            + '<input id="sl_' + i + '" type="number" step="any" value="' + scaledLowVal + '" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">SCALED HIGH'
            + '<input id="sh_' + i + '" type="number" step="any" value="' + scaledHighVal + '" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<div style="display:flex;align-items:flex-end;gap:6px">'
            + '<button class="btn bon-b" onclick="saveCal(' + i + ')" style="padding:8px 14px;font-size:12px;flex:1">Save</button>'
            + '<button class="btn baut" onclick="closeCal(' + i + ')" style="padding:8px 14px;font-size:12px;flex:1">Close</button>'
            + '</div>'
            + '</div>'
            + '<small style="display:block;color:#607D8B;font-size:11px">Maps raw LOW to scaled low, raw HIGH to scaled high. Invert by making scaled low greater than scaled high. Unit is display-only.</small>'
            + '</div>';
    });
    if (!html) html = '<div style="text-align:center;padding:20px;color:#90A4AE">No visible sensors.</div>';
    list.innerHTML = html;
}

var disp = '';
fetch('/api/display-sensors').then(r => r.text()).then(t => { disp = t; render(); });
function setDisp(i, on) {
    disp = disp.substring(0, i) + (on ? '1' : '0') + disp.substring(i + 1);
    fetch('/api/display-sensors', { method: 'POST', body: new URLSearchParams({ i: i, v: on ? 1 : 0 }) });
}
function toggleCal(i) {
    calOpen = (calOpen === i) ? -1 : i;
    render();
}

function closeCal(i) {
    if (calOpen === i) {
        calOpen = -1;
        render();
    }
}

function saveCal(i) {
    const rl = document.getElementById('rl_' + i);
    const rh = document.getElementById('rh_' + i);
    const sl = document.getElementById('sl_' + i);
    const sh = document.getElementById('sh_' + i);
    const un = document.getElementById('un_' + i);
    if (!rl || !rh || !sl || !sh || !un) return;
    const payload = {
        index: i,
        rawLow: parseFloat(rl.value),
        rawHigh: parseFloat(rh.value),
        scaledLow: parseFloat(sl.value),
        scaledHigh: parseFloat(sh.value),
        unit: un.value.trim()
    };
    if (isNaN(payload.rawLow) || isNaN(payload.rawHigh) ||
        isNaN(payload.scaledLow) || isNaN(payload.scaledHigh)) {
        toast('All numeric fields must be valid numbers', false);
        return;
    }
    if (Math.abs(payload.rawHigh - payload.rawLow) < 1e-6) {
        toast('Raw high must differ from raw low', false);
        return;
    }
    fetch('/api/sensor/calibrate', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify(payload)
    }).then(r => r.json()).then(d => {
        if (d.success) {
            toast('Calibration saved');
            calOpen = -1;
            fetch('/api/sensors').then(r=>r.json()).then(d2=>{
                if (Array.isArray(d2)) sensors = d2;
                render();
            }).catch(()=>render());
        } else {
            toast('Failed: ' + (d.error || ''), false);
        }
    }).catch(() => toast('Error saving calibration', false));
}

function toggleHide(i) {
    if(editingSensor !== -1) return;
    const cur = sensors[i].hidden;
    fetch('/api/sensor/hide', {
        method:'POST',
        headers:{'Content-Type':'application/json'},
        body: JSON.stringify({index: i, hidden: !cur})
    }).then(r=>r.json()).then(d=>{
        if(d.success) {
            toast(!cur ? 'Sensor hidden' : 'Sensor shown');
            loadSensors();
        } else {
            toast('Failed: '+(d.error||''), false);
        }
    }).catch(()=>toast('Error', false));
}

function editName(i) {
    if(editingSensor === i) return;
    if(editingSensor !== -1) cancelEdit();
    const nameSpan = document.getElementById('name_' + i);
    if(!nameSpan) return;
    const cur = sensors[i].name;
    const input = document.createElement('input');
    input.type = 'text';
    input.value = cur;
    input.maxLength = 15;
    input.addEventListener('input', () => { input.value = clampUtf8(input.value, 15); });
    input.style.cssText = 'font-size:14px;font-weight:700;padding:2px 6px;border:1px solid #1565C0;border-radius:5px;width:140px;background:#fff;color:#1A1A2E;';
    input.onblur = () => { if (editSuppressBlur) return; saveName(i, input.value); };
    input.onkeydown = (e) => {
        if (e.key === 'Enter') {
            e.preventDefault();
            editSuppressBlur = true;
            saveName(i, input.value);
            editSuppressBlur = false;
        } else if (e.key === 'Escape') {
            e.preventDefault();
            editSuppressBlur = true;
            cancelEdit();
            editSuppressBlur = false;
        }
    };
    nameSpan.style.display = 'none';
    nameSpan.parentNode.insertBefore(input, nameSpan.nextSibling);
    editingSensor = i;
    editingInput = input;
    input.focus();
    input.select();
}

function cancelEdit() {
    if (editingSensor !== -1) {
        const s = document.getElementById('name_' + editingSensor);
        if (s) s.style.display = '';
        if (editingInput) editingInput.remove();
        editingSensor = -1;
        editingInput = null;
    }
}

function saveName(i, newName) {
    newName = clampUtf8(newName.trim(), 15).trim();
    if (!newName) { cancelEdit(); return; }
    fetch('/api/sensor/name', {
        method:'POST',
        headers:{'Content-Type':'application/json'},
        body: JSON.stringify({index: i, name: newName})
    }).then(r=>r.json()).then(d=>{
        if(d.success) {
            sensors[i].name = newName;
            const span = document.getElementById('name_' + i);
            if (span) { span.textContent = newName; span.style.display = ''; }
            editSuppressBlur = true;
            if (editingInput) editingInput.remove();
            editSuppressBlur = false;
            editingSensor = -1;
            editingInput = null;
            toast('Name saved');
        } else {
            toast('Failed: '+(d.error||''), false);
            cancelEdit();
        }
    }).catch(()=>{ toast('Error', false); cancelEdit(); });
}

function tick(){
  if(tick._inflight) return;
  tick._inflight = true;
  fetch('/api/time').then(r=>r.json()).then(d=>{
    tick._inflight = false;
    document.getElementById('clk').textContent=d.time||'--:--:--';
    const de=document.getElementById('date');
    if(de) de.textContent=(d.weekday?d.weekday+' ':'')+(d.date||'--/--/----');
    const w=document.querySelector('.wd'),t=document.querySelector('.td');
    if(w) w.className='dot '+(d.wifi?'g':'r');
    if(t){let tc='y';const auth=(typeof d.authority==='string'&&d.authority)?d.authority:d.timeSource;
      if(auth==='ntp'){tc=(d.authorityStale===true)?'y':'g';}
      else if(auth==='browser')tc='y';else if(auth==='ds3231')tc='g';
      else if(auth==='internal_rtc')tc='y';else if(auth==='rtc')tc=(d.rtcPresent===true)?'g':'y';
      else tc='y';t.className='dot '+tc;}
  }).catch(()=>{ tick._inflight = false; });
}
setInterval(tick,1000);tick();

loadSensors();
setInterval(loadSensors, 2000);
</script></body></html>)raw";

// =============================================================================
//  RENAME PAGE
// =============================================================================
const char rename_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Rename Relays</title>
<link rel="stylesheet" href="/style.css"></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename" class="cur">Rename</a>
<a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle">Rename Relays</p>
<div class="card fcrd">
<table style="width:100%;border-collapse:collapse">
<thead>
<tr>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase">Original Name</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase">Current Name</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase">New Name</th>
</tr>
</thead>
<tbody id="rows"></tbody>
</table>
<button type="button" class="btn bsave" id="saveBtn" onclick="saveAll()" style="margin-top:14px">&#x1F4BE; Save All Names</button>
</div>

<p class="ptitle" style="margin-top:24px">Rename Buttons</p>
<div class="card fcrd">
<table style="width:100%;border-collapse:collapse">
<thead>
<tr>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase">Button</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase">Current Name</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase">New Name</th>
</tr>
</thead>
<tbody id="buttonRows"></tbody>
</table>
<button type="button" class="btn bsave" id="saveButtonBtn" onclick="saveAllButtons()" style="margin-top:14px">&#x1F4BE; Save All Button Names</button>
</div>

<p class="ptitle" style="margin-top:24px">Rename Sensors</p>
<div class="card fcrd">
<table style="width:100%;border-collapse:collapse">
<thead>
<tr>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase">Sensor</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase">Current Name</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase">New Name</th>
</tr>
</thead>
<tbody id="sensorRows"></tbody>
</table>
<button type="button" class="btn bsave" id="saveSensorBtn" onclick="saveAllSensors()" style="margin-top:14px">&#x1F4BE; Save All Sensor Names</button>
</div>
</main>
<div id="toast"></div>
<script>
function toast(m,ok=true){const t=document.getElementById('toast');t.textContent=m;t.className='show '+(ok?'ok':'er');clearTimeout(t._t);t._t=setTimeout(()=>t.className='',3000);}
function tick(){if(tick._inflight)return;tick._inflight=true;fetch('/api/time').then(r=>r.json()).then(d=>{tick._inflight=false;document.getElementById('clk').textContent=d.time||'--:--:--';const de=document.getElementById('date');if(de)de.textContent=(d.weekday?d.weekday+' ':'')+(d.date||'--/--/----');const w=document.querySelector('.wd'),t=document.querySelector('.td');if(w)w.className='dot '+(d.wifi?'g':'r');if(t){let tc='y';const auth=(typeof d.authority==='string'&&d.authority)?d.authority:d.timeSource;if(auth==='ntp'){tc=(d.authorityStale===true)?'y':'g';}else if(auth==='browser')tc='y';else if(auth==='ds3231')tc='g';else if(auth==='internal_rtc')tc='y';else if(auth==='rtc')tc=(d.rtcPresent===true)?'g':'y';else tc='y';t.className='dot '+tc;}}).catch(()=>{tick._inflight=false;});}
setInterval(tick,1000);tick();

function clampUtf8(str,maxBytes){let b=0,out='';for(let i=0;i<str.length;i++){const c=str.charCodeAt(i);let s=c<0x80?1:c<0x800?2:(c>=0xD800&&c<=0xDBFF&&i+1<str.length&&str.charCodeAt(i+1)>=0xDC00&&str.charCodeAt(i+1)<=0xDFFF)?4:3;if(b+s>maxBytes)break;b+=s;out+=s===4?(str[i]+str[++i]):str[i];}return out;}
let currentNames = [];
function load(){
  fetch('/api/relays').then(r=>r.json()).then(d=>{
    if(!Array.isArray(d)) return;
    currentNames = d.map(r=>(r && r.name) || '');
    const tbody = document.getElementById('rows');
    tbody.innerHTML = '';
        if(d.length === 0){
      tbody.innerHTML = '<tr><td colspan="3" style="text-align:center;padding:20px;color:#90A4AE">No relays configured</td></tr>';
      return;
    }
    d.forEach((r, i) => {
      if(r && r.hidden) return;
      const tr = document.createElement('tr');
      const tdOrig = document.createElement('td');
      tdOrig.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;color:#607D8B;font-size:12px';
      tdOrig.textContent = 'Relay ' + (i + 1);
      const tdCur = document.createElement('td');
      tdCur.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;font-weight:600';
      tdCur.textContent = (r && r.name) || ('Relay ' + (i + 1));
      const tdNew = document.createElement('td');
      tdNew.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1';
      const input = document.createElement('input');
      input.type = 'text';
      input.id = 'name_' + i;
      input.maxLength = 15;
      input.placeholder = 'New name...';
      input.addEventListener('input', () => { input.value = clampUtf8(input.value, 15); });
      input.style.cssText = 'width:100%;padding:7px 10px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;box-sizing:border-box';
      tdNew.appendChild(input);
      tr.appendChild(tdOrig);
      tr.appendChild(tdCur);
      tr.appendChild(tdNew);
      tbody.appendChild(tr);
    });
  }).catch(()=>toast('Load error', false));
}

function saveAll(){
  const updates = [];
  currentNames.forEach((oldName, i) => {
    const inp = document.getElementById('name_' + i);
    if(!inp) return;
    const v = clampUtf8(inp.value.trim(), 15).trim();
    if(v.length > 0 && v !== oldName){
      updates.push({relay: i, name: v});
    }
  });
  if(updates.length === 0){
    toast('No changes to save');
    return;
  }
  const btn = document.getElementById('saveBtn');
  if(btn){ btn.disabled = true; btn.textContent = 'Saving...'; }
  Promise.all(updates.map(u =>
    fetch('/api/relay/name', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify(u)
    }).then(r => r.json())
  )).then(results => {
    if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save All Names'; }
    const ok = results.every(r => r && r.success);
    if(ok){
      toast(updates.length + ' name' + (updates.length>1?'s':'') + ' saved!');
      load();
    } else {
      toast('Some names failed to save', false);
    }
  }).catch(() => {
    if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save All Names'; }
    toast('Error saving', false);
  });
}

let sensorData = [];
function loadSensorTable() {
  fetch('/api/sensors').then(r=>r.json()).then(d=>{
    if(!Array.isArray(d)) return;
    sensorData = d;
    const tbody = document.getElementById('sensorRows');
    if(!tbody) return;
    tbody.innerHTML = '';
    if(d.length === 0){
      tbody.innerHTML = '<tr><td colspan="3" style="text-align:center;padding:20px;color:#90A4AE">No sensors configured</td></tr>';
      return;
    }
    d.forEach((s, i) => {
      if(s && s.hidden) return;
      const tr = document.createElement('tr');
      const td1 = document.createElement('td');
      td1.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;color:#607D8B;font-size:12px';
      td1.textContent = s.typeStr + ' ' + s.pinLabel;
      const td2 = document.createElement('td');
      td2.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;font-weight:600';
      td2.textContent = s.name || ('Sensor ' + (i + 1));
      const td3 = document.createElement('td');
      td3.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1';
      const input = document.createElement('input');
      input.type = 'text';
      input.id = 'sname_' + i;
      input.maxLength = 15;
      input.placeholder = 'New name...';
      input.addEventListener('input', () => { input.value = clampUtf8(input.value, 15); });
      input.style.cssText = 'width:100%;padding:7px 10px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;box-sizing:border-box';
      td3.appendChild(input);
      tr.appendChild(td1);
      tr.appendChild(td2);
      tr.appendChild(td3);
      tbody.appendChild(tr);
    });
  }).catch(()=>toast('Sensor load error', false));
}

function saveAllSensors() {
  const updates = [];
  sensorData.forEach((s, i) => {
    const inp = document.getElementById('sname_' + i);
    if(!inp) return;
    const v = clampUtf8(inp.value.trim(), 15).trim();
    if(v.length > 0 && v !== s.name){
      updates.push({index: i, name: v});
    }
  });
  if(updates.length === 0){ toast('No sensor changes to save'); return; }
  const btn = document.getElementById('saveSensorBtn');
  if(btn){ btn.disabled = true; btn.textContent = 'Saving...'; }
  Promise.all(updates.map(u =>
    fetch('/api/sensor/name', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify(u)
    }).then(r => r.json())
  )).then(results => {
    if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save All Sensor Names'; }
    const ok = results.every(r => r && r.success);
    if(ok){
      toast(updates.length + ' sensor name' + (updates.length>1?'s':'') + ' saved!');
      loadSensorTable();
    } else {
      toast('Some sensor names failed', false);
    }
  }).catch(() => {
    if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save All Sensor Names'; }
    toast('Error saving sensor names', false);
  });
}

let buttonData = [];
function loadButtonTable() {
  Promise.all([
    fetch('/api/buttons').then(r=>r.json()),
    fetch('/api/relays').then(r=>r.json()).catch(()=>[])
  ]).then(([d, rels])=>{
    if(!Array.isArray(d)) return;
    buttonData = d;
    const tbody = document.getElementById('buttonRows');
    if(!tbody) return;
    tbody.innerHTML = '';
    d.forEach((b, i) => {
      if(Array.isArray(rels) && rels[i] && rels[i].hidden) return;
      const tr = document.createElement('tr');
      const td1 = document.createElement('td');
      td1.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;color:#607D8B;font-size:12px';
      td1.textContent = 'Button ' + (i + 1) + ' (MCP1 ' + b.pin + ')';
      const td2 = document.createElement('td');
      td2.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;font-weight:600';
      td2.textContent = b.name;
      const td3 = document.createElement('td');
      td3.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1';
      const input = document.createElement('input');
      input.type = 'text';
      input.id = 'bname_' + i;
      input.maxLength = 15;
      input.placeholder = 'New name...';
      input.addEventListener('input', () => { input.value = clampUtf8(input.value, 15); });
      input.style.cssText = 'width:100%;padding:7px 10px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;box-sizing:border-box';
      td3.appendChild(input);
      tr.appendChild(td1);
      tr.appendChild(td2);
      tr.appendChild(td3);
      tbody.appendChild(tr);
    });
  }).catch(()=>toast('Button load error', false));
}

function saveAllButtons() {
  const updates = [];
  buttonData.forEach((b, i) => {
    const inp = document.getElementById('bname_' + i);
    if(!inp) return;
    const v = clampUtf8(inp.value.trim(), 15).trim();
    if(v.length > 0 && v !== b.name){
      updates.push({index: i, name: v});
    }
  });
  if(updates.length === 0){ toast('No button changes to save'); return; }
  const btn = document.getElementById('saveButtonBtn');
  if(btn){ btn.disabled = true; btn.textContent = 'Saving...'; }
  Promise.all(updates.map(u =>
    fetch('/api/button/name', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify(u)
    }).then(r => r.json())
  )).then(results => {
    if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save All Button Names'; }
    const ok = results.every(r => r && r.success);
    if(ok){
      toast(updates.length + ' button name' + (updates.length>1?'s':'') + ' saved!');
      loadButtonTable();
    } else {
      toast('Some button names failed', false);
    }
  }).catch(() => {
    if(btn){ btn.disabled = false; btn.innerHTML = '&#x1F4BE; Save All Button Names'; }
    toast('Error saving button names', false);
  });
}

load();
loadButtonTable();
loadSensorTable();
</script></body></html>)raw";

// =============================================================================
//  HELP PAGE
// =============================================================================
const char help_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Help</title>
<link rel="stylesheet" href="/style.css">
<style>
.help-grid{display:grid;grid-template-columns:repeat(3,1fr);gap:14px}
@media(max-width:900px){.help-grid{grid-template-columns:1fr}}
.help-card h2{font-size:15px;color:#1565C0;margin-bottom:10px;padding-bottom:8px;border-bottom:1px solid #E3E8EF}
.help-card ul{margin:0 0 10px 18px;padding:0}
.help-card li{margin-bottom:6px;font-size:13px;line-height:1.45}
.help-card p{font-size:13px;line-height:1.5;margin-bottom:8px;color:#37474F}
.help-card .tag{display:inline-block;font-size:10px;font-weight:700;text-transform:uppercase;letter-spacing:.4px;color:#1565C0;background:#E3F2FD;padding:2px 8px;border-radius:10px;margin-bottom:8px}
</style>
</head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a>
<a href="/sensors">Sensors</a>
<a href="/system">System</a>
<a href="/help#quickstart">Intro</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<div id="pg-quickstart">
<div id="quickstart" style="background:linear-gradient(135deg,#1565C0,#42A5F5);color:#fff;border-radius:12px;padding:26px 22px;margin-bottom:16px">
<h1 style="font-size:26px;margin:0 0 10px">Meet your magic switchboard</h1>
<p style="font-size:15px;line-height:1.6;margin:0">Imagine a helper that never forgets. Your switchboard can switch on your fairy lights when it gets dark, water your plants while you are still asleep, or keep a cosy corner warm for your pet. <strong>You tell your switchboard what to do, and you don’t need to know any programming.</strong></p>
</div>

<div class="help-grid">

<div class="card help-card">
<span class="tag">Chapter 1</span>
<h2>Give your switchboard hands</h2>
<p>Your switchboard is the brain, and <strong>relays</strong> are its hands. A relay is a switch that the brain can flip by itself. You can have up to 16.</p>
<ul>
<li><strong>Plug in the hands.</strong> A little cable with four wires connects your switchboard to the relay board.</li>
<li><strong>Wake your switchboard up.</strong> Plug in a USB cable, like charging a phone.</li>
<li><strong>Name your relays.</strong> Give them names like “Fairy light”, “Plant shower” or “Steam engine”.</li>
<li><strong>Choose the moment.</strong> Pick a time to start and a time to stop, choose the days and months, and press <strong>Save</strong>. That’s it! Each relay can have up to 8 timers.</li>
</ul>
</div>

<div class="card help-card">
<span class="tag">Chapter 2</span>
<h2>Let’s get connected</h2>
<p>Your switchboard can make its <strong>own WiFi</strong>, a tiny private network just for saying hello.</p>
<ul>
<li><strong>Find your switchboard.</strong> Open the WiFi list on your phone and tap your switchboard’s name.</li>
<li><strong>Open the front door.</strong> Type <strong>192.168.4.1</strong> into your web browser. This number works like a house number that leads you to your switchboard.</li>
<li><strong>Bring your switchboard home.</strong> On the <strong>WiFi</strong> page, choose your family’s WiFi and type the password. Then pick your time zone on the <strong>Time</strong> page.</li>
<li><strong>Give a permanent address.</strong> This is called a <strong>static IP</strong>. Your switchboard then keeps the same house number, so you can always find your way back.</li>
<li><strong>Add real buttons.</strong> A board for up to 16 push buttons stacks right on top. Press once to switch something, press again to go back to how things were set before.</li>
</ul>
</div>

<div class="card help-card">
<span class="tag">Chapter 3</span>
<h2>Give your switchboard senses</h2>
<p>You see, hear and feel. With up to 41 <strong>sensors</strong>, your switchboard can notice things too.</p>
<ul>
<li><strong>Notice things.</strong> Is the door open? Is the water tank full?</li>
<li><strong>Feel the world.</strong> Is it warm, damp or bright?</li>
<li><strong>Teach accuracy.</strong> If your switchboard says 21° but your good thermometer says 20°, you can correct the reading. This is called <strong>calibrating</strong>.</li>
<li><strong>Make clever rules.</strong> “Switch on the fan, but only if it is too warm.” Now your switchboard isn’t just following the clock. <strong>Your switchboard is making decisions with your rules.</strong></li>
</ul>
<p><em>And that is how inventors begin: with one little idea and a switch that obeys.</em></p>
</div>

</div>
</div>

<div id="pg-info" style="display:none">
<style>
#pg-info .card{margin-bottom:14px}
#pg-info table{width:100%;border-collapse:collapse;font-size:13px}
#pg-info td,#pg-info th{border-bottom:1px solid #E3E8EF;padding:6px;text-align:left}
.dg{display:flex;flex-wrap:wrap;align-items:center;gap:6px;margin:12px 0}
.bx{border:2px solid #1565C0;border-radius:10px;background:#E3F2FD;color:#0D47A1;padding:10px;text-align:center;font-size:12px;line-height:1.5}
.bx b{display:block;font-size:14px}
.ln{font-size:13px;font-weight:700;color:#607D8B;text-align:center}
</style>

<div class="card help-card">
<h2>Meet the parts</h2>
<figure style="text-align:center;margin:12px 0"><img src="/img/lilygo.webp" alt="LilyGO T-Display-S3" style="max-width:100%;width:320px"><figcaption>LilyGO T-Display-S3 · about €15–25</figcaption></figure>
<p>The <strong>LilyGO</strong> is the brain of your switchboard. It is a small board with its own colour screen and WiFi. It remembers your timers, watches the clock, decides what to switch and serves the web pages you are reading now.</p>
<p>The brain has only a few pins, so it gets helpers. Each helper is an <strong>MCP23017</strong> board, called MCP for short, which adds 16 connections. <strong>MCP1</strong> listens to your push buttons, <strong>MCP2</strong> switches the relays and <strong>MCP3</strong> listens to simple ON/OFF sensors.</p>
<p>A <strong>relay</strong> is a switch that the brain can flip. A <strong>solid state relay (SSR)</strong> does this electronically, so it is silent and has no moving parts. It keeps the small brain side separate from the thing you switch.</p>
<p>The <strong>DS3231 real time clock</strong> is optional. It is a tiny clock with its own battery, so your switchboard still knows the time after a power cut, even without internet.</p>
<p><strong>Sensors</strong> are the senses of your switchboard. They report things such as temperature, light or whether a door is open.</p>
</div>

<div class="card help-card">
<h2>Addresses: every part has its own door number</h2>
<p>Several parts share the same two wires. This shared road is called <strong>I2C</strong>. Like houses in one street, each part needs its own number, called an address, so the brain knows whom it is speaking to. Two parts must never have the same number.</p>
<p>An MCP board has three small settings named A0, A1 and A2. A <strong>0</strong> means connected to GND and a <strong>1</strong> means connected to 3V. You make the connection with a small <strong>solder blob</strong> across the pads, or with a jumper. Boards look different, so follow the printing on yours, and always unplug power first.</p>
<div style="overflow-x:auto"><table>
<tr><th>Part</th><th>Job</th><th>Address</th><th>Setting A2 A1 A0</th></tr>
<tr><td>MCP1</td><td>Push buttons</td><td>0x20</td><td>0 0 0</td></tr>
<tr><td>MCP2</td><td>Relays</td><td>0x21</td><td>0 0 1</td></tr>
<tr><td>MCP3</td><td>Simple sensors</td><td>0x22</td><td>0 1 0</td></tr>
<tr><td>DS3231</td><td>Clock</td><td>0x68</td><td>Fixed</td></tr>
<tr><td>BME280</td><td>Climate</td><td>0x76 or 0x77</td><td>Set on its board</td></tr>
<tr><td>BH1750</td><td>Light</td><td>0x23</td><td>ADDR to GND</td></tr>
<tr><td>ADS1115 (up to 3)</td><td>Voltages</td><td>0x48, 0x49, 0x4A</td><td>ADDR to GND, 3V, SDA</td></tr>
</table></div>
</div>

<div class="card help-card">
<h2>Step 1: the brain, MCP2 and your first relay</h2>
<div style="display:flex;flex-wrap:wrap;gap:14px;justify-content:center;text-align:center">
<figure style="margin:0"><img src="/img/mcp23017.webp" alt="MCP23017 board" style="max-width:100%;width:260px"><figcaption>MCP23017 board · about €3–10</figcaption></figure>
<figure style="margin:0"><img src="/img/ssr4.webp" alt="4 channel solid state relay board" style="max-width:100%;width:248px"><figcaption>4 channel SSR board · about €8–25</figcaption></figure>
</div>
<p><strong>The 4 channel relay board</strong> carries four solid state relays. Each has two screw terminals for the thing you switch, and the small green terminals take the signals from MCP2. Boards of this type are usually powered with 5 to 12 V DC and switch 24 to 380 V <strong>AC only</strong>, so they are not for DC model railways. The sellers’ 8 A rating is a maximum, so stay well below it.</p>
<p><strong>High or low:</strong> small solder pads on the back choose whether a HIGH or a LOW signal switches a relay ON. They are usually set to LOW, so choose Active LOW on the <strong>GPIO</strong> page. MCP2 gives 3.3 V signals, so test that every relay also switches fully OFF. Check your seller’s data sheet for the input current.</p>
<div class="dg">
<div class="bx"><b>USB power</b>5 V supply</div><div class="ln">① →</div>
<div class="bx"><b>LilyGO</b>3V · GND<br>pin 1 · pin 2</div><div class="ln">②③④⑤ →</div>
<div class="bx"><b>MCP2 (0x21)</b>VCC · GND<br>SDA · SCL<br>A0</div><div class="ln">⑥⑦ →</div>
<div class="bx"><b>SSR 1</b>input +<br>input −</div>
</div>
<p><strong>① USB cable:</strong> brings 5 V power from a USB supply or computer to the LilyGO.</p>
<p><strong>② Power:</strong> LilyGO <strong>3V</strong> to MCP2 <strong>VCC</strong>. This feeds the helper board.</p>
<p><strong>③ Ground:</strong> LilyGO <strong>GND</strong> to MCP2 <strong>GND</strong>. This is the common return path.</p>
<p><strong>④ Data:</strong> LilyGO <strong>pin 1</strong> to MCP2 <strong>SDA</strong>. The messages travel here.</p>
<p><strong>⑤ Clock:</strong> LilyGO <strong>pin 2</strong> to MCP2 <strong>SCL</strong>. This sets the rhythm of the messages.</p>
<p><strong>⑥ Switch signal:</strong> MCP2 <strong>A0</strong> to the SSR <strong>input +</strong>. This tells relay 1 to switch.</p>
<p><strong>⑦ Signal return:</strong> SSR <strong>input −</strong> to <strong>GND</strong>.</p>
<p>Pins A0 to A7 are relays 1 to 8, and B0 to B7 are relays 9 to 16. Check that your SSR works with a 3.3 V signal. A ready made SSR board also needs its own supply. If a relay is ON when it should be OFF, change Active HIGH/LOW on the <strong>GPIO</strong> page. Use a DC SSR for DC things, such as a model railway, and an AC SSR for AC things.</p>
</div>

<div class="card help-card">
<h2>Step 2: add your push buttons</h2>
<div class="dg">
<div class="bx"><b>LilyGO</b>brain</div><div class="ln">②③④⑤ →</div>
<div class="bx"><b>MCP2 (0x21)</b>relays</div><div class="ln">⑧ →</div>
<div class="bx"><b>MCP1 (0x20)</b>A0<br>GND</div><div class="ln">⑨⑩ →</div>
<div class="bx"><b>Button 1</b>two contacts</div>
</div>
<p><strong>②③④⑤:</strong> the same four wires as in step 1.</p>
<p><strong>⑧ Stack:</strong> before stacking, set MCP1 to 0x20. Then stack it on MCP2, so VCC, GND, SDA and SCL are passed on. Unplug power while you do this.</p>
<p><strong>⑨ Button wire:</strong> one contact of the button to MCP1 <strong>A0</strong>.</p>
<p><strong>⑩ Return wire:</strong> the other contact to <strong>GND</strong>. No resistor is needed.</p>
<p>A0 to A7 are buttons 1 to 8, and B0 to B7 are buttons 9 to 16. Button 1 belongs to relay 1. Press once and the relay switches the other way. Press again and it returns to Auto or Manual, as set on the Relays page. A timer that starts or stops also ends button mode.</p>
</div>

<div class="card help-card">
<h2>Step 3: give your switchboard senses</h2>
<figure style="text-align:center;margin:12px 0"><img src="/img/bme280.webp" alt="BME280 sensor board" style="max-width:100%;width:220px"><figcaption>BME280 sensor board · about €5–12</figcaption></figure>
<div style="overflow-x:auto">
<div style="display:grid;grid-template-columns:repeat(5,max-content);gap:8px;align-items:center;margin:12px 0">
<div class="bx"><b>LilyGO</b>3V · GND<br>pin 1 · pin 2</div><div class="ln">⑪⑫⑬⑭ →</div>
<div class="bx"><b>MCP3 (0x22)</b>VCC · GND<br>SDA · SCL<br>A0 · GND</div><div class="ln">⑮⑯ →</div>
<div class="bx"><b>Door contact</b>two wires</div>
<div class="ln" style="grid-column:1">⑰⑱⑲⑳ ↓</div>
<div class="bx" style="grid-column:1"><b>BME280 (0x76)</b>VCC · GND<br>SDA · SCL</div>
</div>
</div>
<p><strong>⑪ Power:</strong> LilyGO <strong>3V</strong> to MCP3 <strong>VCC</strong>. This feeds the sensor helper.</p>
<p><strong>⑫ Ground:</strong> LilyGO <strong>GND</strong> to MCP3 <strong>GND</strong>. This is the common return path.</p>
<p><strong>⑬ Data:</strong> LilyGO <strong>pin 1</strong> to MCP3 <strong>SDA</strong>. MCP3 reports here what it senses.</p>
<p><strong>⑭ Clock:</strong> LilyGO <strong>pin 2</strong> to MCP3 <strong>SCL</strong>. This keeps both in step.</p>
<p><strong>⑮ Sensor wire:</strong> MCP3 <strong>A0</strong> to one side of the door contact.</p>
<p><strong>⑯ Return wire:</strong> the other side of the contact to MCP3 <strong>GND</strong>. Open reads HIGH, closed reads LOW.</p>
<p><strong>⑰ Power:</strong> LilyGO <strong>3V</strong> to BME280 <strong>VCC</strong>.</p>
<p><strong>⑱ Ground:</strong> LilyGO <strong>GND</strong> to BME280 <strong>GND</strong>.</p>
<p><strong>⑲ Data:</strong> LilyGO <strong>pin 1</strong> to BME280 <strong>SDA</strong>.</p>
<p><strong>⑳ Clock:</strong> LilyGO <strong>pin 2</strong> to BME280 <strong>SCL</strong>.</p>
<p>Wires ⑲ and ⑳ share pins 1 and 2 with the MCP boards. That is how I2C works: everyone uses the same road and answers to its own address. The BME280 measures temperature, humidity and air pressure. The similar looking BMP280 does not work with this software. Restart the switchboard after adding parts.</p>
<p><strong>Calibration</strong> means teaching a sensor to be accurate. On the <strong>Sensors</strong> page, press ⚙. “Raw” is what the sensor reports and “scaled” is what you see. If your switchboard shows 21° but a trusted thermometer shows 20°, keep raw low at −40 and raw high at 85, then set scaled low to −41 and scaled high to 84. Every reading is now 1° lower.</p>
<p><strong>Conditions</strong> are your own rules. On the <strong>Relays</strong> page, press <strong>Cond</strong> in a timer and choose, for example, temperature “is less than” 18. The heater then runs only when the timer is active and it is cold. You can add up to 10 rules to a timer, and all must be true.</p>
</div>

<div class="card help-card">
<h2>More senses to choose from</h2>
<p>I2C parts use the same four wires as above. SPI parts use pin 12 (clock), pin 11 (to the sensor), pin 13 (from the sensor) and one extra CS wire each.</p>
<div style="overflow-x:auto"><table>
<tr><th>Board or sensor</th><th>What it does</th><th>Connection</th></tr>
<tr><td>MCP3</td><td>16 ON/OFF contacts, such as doors and level switches</td><td>I2C</td></tr>
<tr><td>BME280</td><td>Temperature, humidity, air pressure</td><td>I2C</td></tr>
<tr><td>BH1750</td><td>Brightness, for lights at dusk</td><td>I2C</td></tr>
<tr><td>ADS1115</td><td>4 voltage inputs per board, 12 in total</td><td>I2C</td></tr>
<tr><td>MAX31865 + PT100 (3-wire)</td><td>Precise temperature</td><td>SPI, CS pin 10</td></tr>
<tr><td>MCP3008</td><td>8 voltage inputs</td><td>SPI, CS pin 21</td></tr>
</table></div>
<p>Voltage inputs must stay between 0 and 3.3 V. Pin 21 is meant for the LilyGO without touchscreen.</p>
</div>

<div class="card help-card">
<h2>All pinouts</h2>
<p><strong>LilyGO side pins</strong>, listed in order along each side. Always compare with the printing on your board.</p>
<div style="overflow-x:auto"><table>
<tr><th>No.</th><th>Side P2</th><th>Used for</th><th>Side P1</th><th>Used for</th></tr>
<tr><td>1</td><td>3V</td><td>Power for helpers</td><td>GND</td><td>Ground</td></tr>
<tr><td>2</td><td>1</td><td>I2C data (SDA)</td><td>GND</td><td>Ground</td></tr>
<tr><td>3</td><td>2</td><td>I2C clock (SCL)</td><td>43</td><td>Free (serial TX)</td></tr>
<tr><td>4</td><td>3</td><td>Free, special at start-up</td><td>44</td><td>Free (serial RX)</td></tr>
<tr><td>5</td><td>10</td><td>MAX31865 CS</td><td>18</td><td>Free</td></tr>
<tr><td>6</td><td>11</td><td>SPI to sensor</td><td>17</td><td>Free</td></tr>
<tr><td>7</td><td>12</td><td>SPI clock</td><td>21</td><td>MCP3008 CS</td></tr>
<tr><td>8</td><td>13</td><td>SPI from sensor</td><td>16</td><td>Free</td></tr>
<tr><td>9</td><td>NC</td><td>Not connected</td><td>NC</td><td>Not connected</td></tr>
<tr><td>10</td><td>NC</td><td>Not connected</td><td>GND</td><td>Ground</td></tr>
<tr><td>11</td><td>GND</td><td>Ground</td><td>GND</td><td>Ground</td></tr>
<tr><td>12</td><td>5V</td><td>USB power</td><td>3V</td><td>Power for helpers</td></tr>
</table></div>
<p><strong>On the LilyGO itself:</strong> pin 0 is the BOOT button, pin 14 the second button and pin 15 powers the screen. You do not wire these.</p>
<p><strong>MCP boards</strong> (pins printed along the board edges):</p>
<div style="overflow-x:auto"><table>
<tr><th>MCP pins</th><th>MCP1 (0x20)</th><th>MCP2 (0x21)</th><th>MCP3 (0x22)</th></tr>
<tr><td>A0 to A7</td><td>Buttons 1–8</td><td>Relays 1–8</td><td>Sensors 1–8</td></tr>
<tr><td>B0 to B7</td><td>Buttons 9–16</td><td>Relays 9–16</td><td>Sensors 9–16</td></tr>
<tr><td>VCC, GND</td><td colspan="3">LilyGO 3V and GND</td></tr>
<tr><td>SDA, SCL</td><td colspan="3">LilyGO pin 1 and pin 2</td></tr>
</table></div>
<p><strong>SPI boards</strong> (names can differ a little between makers):</p>
<div style="overflow-x:auto"><table>
<tr><th>LilyGO</th><th>MAX31865</th><th>MCP3008</th></tr>
<tr><td>3V</td><td>VIN</td><td>VDD and VREF</td></tr>
<tr><td>GND</td><td>GND</td><td>AGND and DGND</td></tr>
<tr><td>12</td><td>CLK</td><td>CLK</td></tr>
<tr><td>11</td><td>SDI</td><td>DIN</td></tr>
<tr><td>13</td><td>SDO</td><td>DOUT</td></tr>
<tr><td>10</td><td>CS</td><td>—</td></tr>
<tr><td>21</td><td>—</td><td>CS</td></tr>
</table></div>
<p><strong>Inputs on the sensor boards:</strong> ADS1115 pins A0 to A3 appear as “Sensor I2C 21” to “32” across three boards. MCP3008 pins CH0 to CH7 appear as “Sensor SPI 2” to “9”. The PT100 is “Sensor SPI 1”. BH1750, BME280 and the clock use only VCC, GND, SDA and SCL.</p>
</div>

<div class="card help-card">
<h2>Power: enough for everyone</h2>
<p>A good 5 V USB supply powers the LilyGO. Its <strong>3V pin</strong> then shares a little of that power with the helpers. Treat it as <strong>100 mA at most</strong>. That is fine for the MCP boards and a few small sensors, but not for relay boards, motors or lamps.</p>
<p>Give a relay board its own supply, with the voltage printed on it. Add up what all SSR inputs need when they are ON together, and keep each MCP below 125 mA in total. Join the GND of a separate supply to the LilyGO GND, unless the board’s instructions say its inputs are fully isolated.</p>
</div>

<div class="card help-card">
<h2>Good to know</h2>
<p>Keep the I2C wires short and away from mains cables. Without the clock module or internet, set the time again after a power cut. The two dots at the top right show WiFi (left) and time (right), and green is good. Holding the BOOT button for 5 seconds resets to factory settings and erases your settings.</p>
<p style="margin-top:24px">⚡ <strong>Warning:</strong> mains electricity is dangerous and can kill. Always ask a qualified electrician to connect anything that uses it, and put everything in a closed box.</p>
</div>
</div>

<div id="pg-about" style="display:none">
<div class="card help-card">
<h2>About your switchboard</h2>
<p style="font-size:16px">A small board, a little colour screen, and a lot of possibilities.</p>
<p>This switchboard began as a timer and grew into a helper that can <strong>keep time, sense and decide</strong>. It can light a room, water a plant, run a model railway or keep a corner warm, and you set it all up in your web browser.</p>
<p><strong>What makes it special</strong></p>
<ul>
<li>Up to 16 relays, each with 8 timers.</li>
<li>Push buttons for when you want to decide by hand.</li>
<li>Sensors and conditions, so it reacts to the world around it.</li>
<li>Duration and pulsing, for gentle regulation and extra safety.</li>
<li>Its own web pages, with no cloud account needed.</li>
</ul>
<p><em>It is made to be explored. Try an idea, watch what happens, and make it better.</em></p>

<h2 style="margin-top:22px">Who made it</h2>
<p>By <strong>Lisa Price</strong>, building on the 16-channel timer by <strong>Raff Alds</strong>.</p>
<p>This is free software under the <strong>GPLv3</strong> licence: you may use, study, change and share it. If you pass it on, pass on the same freedoms and the source code too.</p>

<h2 style="margin-top:22px">Support this project</h2>
<p>You can download the code from Github: https://github.com/Tinkermaid/Timer-Relay-16-Channel</p>
<p>This program is large, nearly 10.000 Lines of code. Despite AI it was still weeks of work. If you like my Universal switch board or use it, a small donation would be very much appreciated.</p>
<p>Please donate via Paypal to:</p>
<p style="font-size:18px"><a href="https://www.paypal.com/donate/?business=Lisas4%40hotmail.com" target="_blank" rel="noopener">Lisas4@hotmail.com</a></p>
<p>If you want to write me, you can send E-mail to :</p>
<p><a href="mailto:LisaLP@gmx.net">LisaLP[at]gmx[dot]net</a></</p>

<p style="font-size:12px;color:#90A4AE">It comes without any warranty. Mains wiring belongs in the hands of a qualified electrician.</p>
</div>
</div>

<script>
function showHelpPage(){
  const h = location.hash.slice(1);
  const page = (h === 'info' || h === 'about') ? h : 'quickstart';
  ['quickstart','info','about'].forEach(n => {
    document.getElementById('pg-' + n).style.display = (n === page) ? '' : 'none';
  });
  window.scrollTo(0, 0);
}
window.addEventListener('hashchange', showHelpPage);
showHelpPage();
</script>
</main>
<script>
function tick(){
  if(tick._inflight) return;
  tick._inflight = true;
  fetch('/api/time').then(r=>r.json()).then(d=>{
    tick._inflight = false;
    const c=document.getElementById('clk'); if(c) c.textContent=d.time||'--:--:--';
    const de=document.getElementById('date');
    if(de) de.textContent=(d.weekday?d.weekday+' ':'')+(d.date||'--/--/----');
    const w=document.querySelector('.wd'), t=document.querySelector('.td');
    if(w) w.className='dot '+(d.wifi?'g':'r');
    if(t){
      let tc='y';
      const auth=(typeof d.authority==='string'&&d.authority)?d.authority:d.timeSource;
      if(auth==='ntp') tc=(d.authorityStale===true)?'y':'g';
      else if(auth==='browser') tc='y';
      else if(auth==='ds3231') tc='g';
      else if(auth==='internal_rtc') tc='y';
      else if(auth==='rtc') tc=(d.rtcPresent===true)?'g':'y';
      else tc='y';
      t.className='dot '+tc;
    }
  }).catch(()=>{ tick._inflight=false; });
}
setInterval(tick,1000); tick();
</script>
</body></html>)raw";