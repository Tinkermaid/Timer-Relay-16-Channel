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
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
<header>
<nav>
<a href="/" class="cur">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle" data-i18n="rel_title">Relay Controls &amp; Schedules</p>
<div class="grid" id="grid"></div>
</main>
<div id="toast"></div>
<script>
const D=window.I18N_D||['Sun','Mon','Tue','Wed','Thu','Fri','Sat'];
const M=window.I18N_M||['Jan','Feb','Mar','Apr','May','Jun','Jul','Aug','Sep','Oct','Nov','Dec'];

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
  toast(tr('t_pat_ok'));
  if (typeof render === 'function') render();
}

function badgeFor(r){
  if (r.maxTime) return {sl:tr('b_max'), sc:'bman-off'};
  if (r.override) return {sl:tr('b_bon'), sc:'bman-on'};
  if (r.forceOff) return {sl:tr('b_boff'), sc:'bman-off'};
  if (r.manual) return r.state ? {sl:tr('b_mon'), sc:'bman-on'} : {sl:tr('b_moff'), sc:'bman-off'};
  return r.state ? {sl:tr('b_aon'), sc:'bon'} : {sl:tr('b_aoff'), sc:'boff'};
}
function updateStatusInPlace(){
  relays.forEach((r,i)=>{
    if(!r || r.hidden) return;
    const b = document.getElementById('badge_'+i);
    if(b){ const st=badgeFor(r); if(b.textContent!==st.sl) b.textContent=st.sl; if(b.className!=='badge '+st.sc) b.className='badge '+st.sc; }
    if(editingRelay !== i){
      const dn = r.name || tr('relay_n', i+1);
      const nm = document.getElementById('name_'+i);
      if(nm && nm.textContent!==dn) nm.textContent=dn;
      const sb = document.querySelector('#card_'+i+' .bsave');
      if(sb && !savingRelays[i]){ const w='\uD83D\uDCBE '+tr('save_x', dn); if(sb.textContent!==w) sb.textContent=w; }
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
    if(!Array.isArray(d)){toast(tr('t_load_err'),false);if(g && (!Array.isArray(relays) || relays.length === 0))g.innerHTML='';return;}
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
    toast(tr('t_load_err'),false);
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
  if(d===0x7F) return tr('everyday');
  if(d===0) return tr('none');
  let s='';
  for(let i=0;i<7;i++) if(d&(1<<i)) s+=D[i]+' ';
  return s.trim()||tr('none');
}

function monthDayMaskToStr(md){
  let v = (md === undefined || md === null) ? 0x7FFFFFFF : md;
  v = v & 0x7FFFFFFF;
  if(v === 0) return tr('none');
  if(v === 0x7FFFFFFF) return tr('all_mdays');
  let s='';
  for(let i=0;i<31;i++) if(v&(1<<i)) s+=(i+1)+',';
  return s.replace(/,$/,'')||tr('none');
}

function monthMaskToStr(mm) {
  if (mm === undefined || mm === null) return '';
  mm = mm & 0x0FFF;
  if (mm === 0x0FFF) return tr('all_mon');
  if (mm === 0) return tr('none');
  let s='';
  for(let i=0;i<12;i++) if(mm&(1<<i)) s+=M[i]+' ';
  return s.trim()||tr('none');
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
    info = tr('no_months');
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
    if(dtBits && dtBits !== 0x7FFFFFFF) dParts.push(tr('days_lbl') + ': ' + ms);
    if(!wdBits && dtBits === 0x7FFFFFFF) dParts.push(tr('all_mdays'));
    if(!anyAct) parts.push(tr('no_days'));
    else if(same) parts.push(...dParts);
    else parts.push(M[refM] + ': ' + (dParts.length ? dParts.join(' | ') : tr('no_days')));
    if(mMask !== 0x0FFF) parts.push(tr('months_lbl') + ': ' + mm + (same ? '' : ' ' + tr('varies')));
    else if(!same) parts.push(tr('months_lbl') + ': ' + tr('all_var'));
    info = parts.join(' | ') || tr('always');
  }
  if(a===b) return '<span class="night always">&#x25CF; '+tr('always_on')+' ('+info+')</span>';
  if(a>b) return '<span class="night">&#x1F319; '+tr('overnight')+' ('+info+')</span>';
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
      toast(tr('t_name_ok'));
    } else {
      relays[relayIdx].name = oldName;
      const span = document.getElementById('name_' + relayIdx);
      if (span) span.textContent = oldName;
      toast(tr('t_name_fail'), false);
    }
  })
  .catch(() => {
    busyCount--;
    if (busyCount === 0 && pendingLoad) { pendingLoad = false; load(); }
    if (nameEditSeq[relayIdx] !== mySeq) return;
    relays[relayIdx].name = oldName;
    const span = document.getElementById('name_' + relayIdx);
    if (span) span.textContent = oldName;
    toast(tr('t_name_err'), false);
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
  const keepY = window.scrollY;
  const keepTop = {};
  g.querySelectorAll('.card[id^="card_"] .slist').forEach(l=>{ keepTop[l.parentNode.id] = l.scrollTop; });
  g.innerHTML='';
  if (!Array.isArray(relays) || relays.length === 0) {
    g.innerHTML = '<div class="card" style="text-align:center;padding:40px"><p style="color:#90A4AE">' + escapeHtml(tr('rel_none')) + ' <a href="/gpio" style="color:#1565C0">' + escapeHtml(tr('rel_cfg_gpio')) + '</a></p></div>';
    return;
  }
  relays.forEach((r,i)=>{
    if(!r || typeof r !== 'object'){
      r = {state:false, manual:false, name:'Relay '+(i+1), schedules:[]};
      relays[i] = r;
    }
    if(r.hidden) return;
    const st = badgeFor(r);
    const sl = st.sl, sc = st.sc;
    const displayName = r.name || tr('relay_n', i+1);
    let html = `<div class="card" id="card_${i}">
<div class="card-hdr">
<span class="ctitle" id="name_${i}" ondblclick="startEditName(${i})" title="${escapeHtml(tr('rel_dbl'))}">${escapeHtml(displayName)}</span>
<span class="badge ${sc}" id="badge_${i}">${sl}</span>
</div>
<div class="brow">
<button type="button" class="btn bon-b" onclick="mc(${i},true)">${escapeHtml(tr('on'))}</button>
<button type="button" class="btn boff-b" onclick="mc(${i},false)">${escapeHtml(tr('off'))}</button>
<button type="button" class="btn baut" onclick="ra(${i})">${escapeHtml(tr('auto'))}</button>
<a class="btn baut" href="/conditions?relay=${i}" style="text-decoration:none;display:inline-block">${escapeHtml(tr('rel_cond'))}</a>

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
<label><input type="checkbox" id="en_${i}_${s}" ${sc2.enabled?'checked':''} onchange="uf(${i},${s},'en',this.checked)"> ${escapeHtml(tr('sched'))} ${s+1}</label>
<span id="nb_${i}_${s}">${nightBadge(sc2)}</span>
</div>
<div class="trow"><span class="l" style="width:auto;min-width:32px">${escapeHtml(tr('start'))}</span>
<input type="text" inputmode="numeric" maxlength="8" placeholder="--:--:--" id="st_${i}_${s}" style="opacity:${sc2.allDay?0.4:1}" value="${noTime?'':toTS(sc2.startHour,sc2.startMinute,sc2.startSecond)}" onclick="pickPart(this)" onchange="uf(${i},${s},'start',this.value)">
<span class="tfmt">hh:mm:ss</span>
</div>
<div class="trow"><span class="l" style="width:auto;min-width:32px">${escapeHtml(tr('stop'))}</span>
<input type="text" inputmode="numeric" maxlength="8" placeholder="--:--:--" id="et_${i}_${s}" style="opacity:${sc2.allDay?0.4:1}" value="${noTime?'':toTS(sc2.stopHour,sc2.stopMinute,sc2.stopSecond)}" onclick="pickPart(this)" onchange="uf(${i},${s},'stop',this.value)">
<span class="tfmt">hh:mm:ss</span>
</div>
<label style="display:flex;align-items:center;gap:6px;font-size:12px;margin:0 0 6px"><input type="checkbox" style="width:auto" ${sc2.allDay?'checked':''} onchange="setAllDay(${i},${s},this.checked)"> ${escapeHtml(tr('all_day'))}</label>
<div class="sched-section" style="display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap">
  <span>${escapeHtml(tr('months'))}</span>
  <button type="button" class="btn" style="padding:4px 10px;font-size:11px;background:${allMonths?'#1565C0':'#90A4AE'};color:#fff;margin:0" onclick="toggleAllMonths(${i},${s})">${escapeHtml(tr(allMonths?'all_mon_on':'all_mon'))}</button>
</div>
<div class="months" id="mon_${i}_${s}">`;
      if (allMonths) {
        html+=`<div style="font-size:13px;font-weight:700;color:#1565C0;padding:6px 2px">${escapeHtml(tr('all_mon_hint'))}</div>`;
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
  <div style="font-size:12px;font-weight:700;color:#1565C0">${escapeHtml(tr('editing_m', M[em]))}</div>
  <button type="button" class="btn" style="padding:4px 10px;font-size:11px;background:#FF6F00;color:#fff;margin:0" onclick="applyPatternToAllSelectedMonths(${i},${s})">${escapeHtml(tr('apply_mon'))}</button>
</div>
<div class="sched-section" style="display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap">
  <span>${escapeHtml(tr('dow'))} <span style="font-weight:400;color:#78909C;font-size:11px">${escapeHtml(tr('dow_hint', M[em]))}</span></span>
  <button type="button" class="btn" style="padding:4px 10px;font-size:11px;background:${(dayBits&0x7F)===0x7F?'#1565C0':'#90A4AE'};color:#fff;margin:0" onclick="toggleAllWeekdays(${i},${s})">${escapeHtml(tr((dayBits&0x7F)===0x7F?'all_wd_on':'all_wd'))}</button>
</div>
<div class="days" id="day_${i}_${s}">`;
      for(let d=0;d<7;d++){
        const mask = 1<<d;
        html+=`<button type="button" class="day${(dayBits&mask)?' on':''}" onclick="toggleDay(${i},${s},${d})" aria-pressed="${(dayBits&mask)?'true':'false'}" aria-label="${D[d]}">${D[d]}</button>`;
      }
      html+=`</div>
<div class="sched-section" style="display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap">
  <span>${escapeHtml(tr('dom'))} <span style="font-weight:400;color:#78909C;font-size:11px">${escapeHtml(tr('dom_hint', M[em]))}</span></span>
  <button type="button" class="btn" style="padding:4px 10px;font-size:11px;background:${(monthDayBits&0x7FFFFFFF)===0x7FFFFFFF?'#1565C0':'#90A4AE'};color:#fff;margin:0" onclick="toggleAllMonthDays(${i},${s})">${escapeHtml(tr((monthDayBits&0x7FFFFFFF)===0x7FFFFFFF?'all_md_on':'all_md'))}</button>
</div>
<div class="mdays" id="mday_${i}_${s}">`;
      for(let d=0;d<31;d++){
        const mask = 1<<d;
        const dn = escapeHtml(tr('day_n', d+1));
        html+=`<button type="button" class="mday${(monthDayBits&mask)?' on':''}" onclick="toggleMonthDay(${i},${s},${d})" title="${dn}" aria-pressed="${(monthDayBits&mask)?'true':'false'}" aria-label="${dn}">${d+1}</button>`;
      }
      html+=`</div>
<div style="font-size:11px;color:#607D8B;line-height:1.35;padding:6px 2px 2px">${escapeHtml(tr('sched_help'))}</div>
</div>`;
    }
    html+=`</div><div style="display:flex;gap:8px;margin-top:8px;align-items:stretch">
<button type="button" class="btn bsave" onclick="save(${i})" style="flex:1;width:auto;margin-top:0;padding:9px 12px;font-size:13px;line-height:1.2;height:auto;box-sizing:border-box">&#x1F4BE; ${escapeHtml(tr('save_x', displayName))}</button>
<button type="button" class="btn" onclick="discardSchedules(${i})" style="flex:1;width:auto;margin-top:0;padding:9px 12px;font-size:13px;line-height:1.2;height:auto;box-sizing:border-box;background:#78909C;color:#fff;border-radius:6px;font-weight:600">&#x2715; ${escapeHtml(tr('cancel'))}</button>
</div></div>`;
    const el=document.createElement('div');
    el.innerHTML=html;
    while (el.firstChild) g.appendChild(el.firstChild);
  });
  Object.keys(keepTop).forEach(id=>{
    const l = document.querySelector('#'+id+' .slist');
    if(l) l.scrollTop = keepTop[id];
  });
  window.scrollTo(0, keepY);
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
      toast(tr('t_time_fmt'), false);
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
    if(d && d.success){toast((relays[ri].name||tr('relay_n',ri+1))+' '+tr(state?'on':'off'));requestLoad();}
    else toast(tr('failed'),false);
  }).catch(()=>{
    busyCount--;
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    toast(tr('error'),false);
  });
}

function ra(ri){
  if(!relays[ri]) return;
  busyCount++;
  fetchWithTimeout('/api/relay/reset',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({relay:ri})})
  .then(r=>r.json()).then(d=>{
    busyCount--;
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    if(d && d.success){toast(tr('t_to_auto', relays[ri].name||tr('relay_n',ri+1)));requestLoad();}
    else toast(tr('failed'),false);
  }).catch(()=>{
    busyCount--;
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    toast(tr('error'),false);
  });
}

function discardSchedules(ri){
  if(!relays[ri]) return;
  relays[ri]._dirty = false;
  const list = document.querySelector('#card_'+ri+' .slist');
  if(list) list.scrollTop = 0;
  load(true);  // reload schedules from ESP
  toast(tr('t_disc'));
}

function save(ri){
  if(!relays[ri]) return;
  if(savingRelays[ri]) return;
  savingRelays[ri] = true;
  busyCount++;
  const btn = document.querySelector(`button[onclick="save(${ri})"]`);
  if(btn){ btn.disabled = true; btn.textContent = tr('saving'); }
  const rawName = (relays[ri] && relays[ri].name) || tr('relay_n', ri+1);
  const safeSaveLbl = '&#x1F4BE; ' + escapeHtml(tr('save_x', rawName));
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
      btn.innerHTML = safeSaveLbl;
    }
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    if(d && d.success){
      if(relays[ri]) relays[ri]._dirty = false;
      const list = document.querySelector('#card_'+ri+' .slist');
      if(list) list.scrollTop = 0;
      toast(tr('t_saved', rawName));
    }
    else toast(tr('t_save_fail'),false);
  })
  .catch(()=>{
    savingRelays[ri] = false;
    if(busyCount > 0) busyCount--;
    if(btn){
      btn.disabled = false;
      btn.innerHTML = safeSaveLbl;
    }
    if(busyCount === 0 && pendingLoad){ pendingLoad = false; load(); }
    toast(tr('error'),false);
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
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi" class="cur">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle" data-i18n="wifi_title">WiFi Station Settings</p>
<div class="card fcrd">
<div id="status" class="alert ai" style="display:none"></div>

<div class="fg">
<label style="display:flex;align-items:center;justify-content:space-between;cursor:pointer;margin-bottom:8px">
<span style="font-size:14px;font-weight:600" data-i18n="wifi_sta">WiFi Station Mode</span>
<button id="staToggleBtn" class="btn" style="min-width:90px;padding:8px 16px;font-weight:700;transition:all 0.2s" onclick="toggleStation()"></button>
</label>
<small data-i18n="wifi_sta_h">When disabled, ESP32S3 runs in AP-only mode (no internet/NTP). Relay schedules using internal RTC/DS3231 will still work. You can still access this UI via the AP.</small>
</div>

<hr>

<div id="stationConfig">
<div class="fg">
<label data-i18n="wifi_ssid">Network SSID</label>
<div class="input-row">
<input type="text" id="ssid" placeholder="Enter wifi name or scan" data-i18n-ph="wifi_ssid_ph" required>
<button class="btn bscan" id="scanBtn" onclick="startScan()" style="white-space:nowrap">&#x1F4F6; <span data-i18n="wifi_scan">Scan</span></button>
</div>
</div>
<div class="netlist" id="netlist"></div>
<div class="fg"><label data-i18n="wifi_pw">Password</label><input type="password" id="pw" placeholder="Enter password" data-i18n-ph="wifi_pw_ph"></div>
<hr>
<div class="fg">
<label data-i18n="wifi_ipmode">IP mode</label>
<select id="ipMode" onchange="toggleStaticFields()">
<option value="dhcp" data-i18n="wifi_dhcp">DHCP (automatic)</option>
<option value="static" data-i18n="wifi_static">Static IP</option>
</select>
<small data-i18n="wifi_ip_h">DHCP = router assigns IP. Static = ESP uses the address below. Prefer one method only (do not also reserve a different IP on the router).</small>
</div>
<div id="staticFields" style="display:none">
<div class="fg"><label data-i18n="wifi_sip">Static IP</label>
<input type="text" id="staticIp" placeholder="e.g. 192.168.2.49" autocomplete="off"></div>
<div class="fg"><label data-i18n="wifi_gw">Gateway</label>
<input type="text" id="gateway" placeholder="e.g. 192.168.2.1" autocomplete="off"></div>
<div class="fg"><label data-i18n="wifi_sn">Subnet mask</label>
<input type="text" id="subnet" placeholder="255.255.255.0" autocomplete="off"></div>
<div class="fg"><label data-i18n="wifi_dns">DNS</label>
<input type="text" id="dns" placeholder="e.g. 192.168.2.1 or 8.8.8.8" autocomplete="off"></div>
<small style="display:block;margin-top:4px;color:#90A4AE" data-i18n="wifi_st_h">Grey example text is only a hint — type over it. Subnet defaults to 255.255.255.0 when you choose Static.</small>
</div>
<button class="btn bsave" onclick="saveWiFi()">&#x1F4BE; <span data-i18n="wifi_save">Save &amp; Connect</span></button>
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
        btn.textContent = '\u2713 ' + tr('on');
        btn.className = 'btn btn-sta-on';
    } else {
        btn.textContent = '\u2717 ' + tr('off');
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
            span1.textContent = '\u2713 ' + tr('wifi_conn');
            s.appendChild(span1);
            s.appendChild(document.createTextNode(' ' + tr('wifi_to') + ' '));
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
            b1.textContent = '\u26A0 ' + tr('wifi_not_conn');
            s.appendChild(b1);
            s.appendChild(document.createElement('br'));
            s.appendChild(document.createTextNode(tr('wifi_not_conn_m')));
            s.className = 'alert aw';
        } else {
            const b1 = document.createElement('span');
            b1.style.fontWeight = '700';
            b1.textContent = '\u26D4 ' + tr('wifi_dis');
            s.appendChild(b1);
            s.appendChild(document.createElement('br'));
            s.appendChild(document.createTextNode(tr('wifi_dis_m')));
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
            b1.textContent = '\u26A0 ' + tr('wifi_ref_err');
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
            toast(tr('failed'), false);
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
                toast(tr('wifi_sta_off'), false);
            } else {
                window._staDisabled = false;
                toast(tr('wifi_sta_on'), true);
            }
            const stationDiv = document.getElementById('stationConfig');
            if(stationDiv) {
                stationDiv.style.opacity = willEnable ? '1' : '0.5';
                const inputs = stationDiv.querySelectorAll('input, button, select');
                inputs.forEach(inp => inp.disabled = !willEnable);
            }
            loadWiFiStatus();
        } else {
            toast(tr('failed'), false);
            updateStaButton(wasEnabled);
        }
    }).catch(()=>{
        btn.disabled = false;
        toast(tr('error'), false);
        updateStaButton(wasEnabled);
        setTimeout(loadWiFiStatus, 1000);
    });
}

let scanTimer=null,scanning=false;
function startScan(){
    if(!isStaEnabled()) {
        toast(tr('wifi_en_first'), false);
        return;
    }
    window._staDisabled = false;
    if(scanning)return;
    scanning=true;
    const scanBtn = document.getElementById('scanBtn');
    if(scanBtn){
        scanBtn.textContent = '\u23F3 ' + tr('wifi_scanning');
        scanBtn.disabled = true;
    }
    const nl = document.getElementById('netlist');
    if(nl){
        nl.style.display = 'block';
        nl.innerHTML = '<div style="text-align:center;color:#90A4AE;padding:12px;font-size:13px">\uD83D\uDCE1 ' + tr('wifi_scanning_msg') + '</div>';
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
        toast(tr('wifi_scan_fail'), false);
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
        toast(tr('wifi_poll_fail'), false);
    });
}
function endScan(){
    scanning = false;
    const btn = document.getElementById('scanBtn');
    if(btn){
        btn.textContent = '\uD83D\uDCF6 ' + tr('wifi_scan');
        btn.disabled = false;
    }
}
function renderNets(nets){
    const nl = document.getElementById('netlist');
    if(!nl) return;
    if(!Array.isArray(nets) || nets.length === 0){
        nl.innerHTML = '<div style="color:#90A4AE;text-align:center;padding:8px;font-size:13px">' + tr('wifi_none') + '</div>';
        return;
    }
    const frag=document.createDocumentFragment();
    const hdr=document.createElement('div');hdr.className='net-hdr';hdr.textContent=tr('wifi_avail');frag.appendChild(hdr);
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
        toast(tr('wifi_en_first'), false);
        return;
    }
    const ssidEl = document.getElementById('ssid');
    if(!ssidEl){ toast(tr('error'), false); return; }
    const ssid = ssidEl.value.trim();
    if(!ssid){ toast(tr('wifi_ssid_req'), false); return; }
    try {
        if(new TextEncoder().encode(ssid).length > 31){ toast(tr('wifi_ssid_len'), false); return; }
    } catch(e) {
        if(ssid.length > 31){ toast(tr('wifi_ssid_len'), false); return; }
    }
    const btn = document.querySelector('.bsave');
    if(!btn || btn.disabled) return;
    btn.disabled = true;
    btn.textContent = tr('saving');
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
            btn.textContent = '\uD83D\uDCBE ' + tr('wifi_save');
            toast(tr('wifi_ip_req'), false);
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
        btn.textContent = '\uD83D\uDCBE ' + tr('wifi_save');
        if(!d || typeof d !== 'object' || Array.isArray(d)){
            toast(tr('error'), false);
            return;
        }
        if(d.success){
            if(ssidChanged){
                toast(tr('wifi_reconn'));
                setTimeout(()=>{ window.location.href='/'; }, 3000);
            } else {
                toast(tr('wifi_saved'));
            }
        } else {
            toast(tr('failed') + ': ' + (d.error||''), false);
        }
    }).catch((e)=>{
        btn.disabled = false;
        btn.textContent = '\uD83D\uDCBE ' + tr('wifi_save');
        toast(tr('error') + ': ' + ((e && e.error) || ''), false);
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
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp" class="cur">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle" data-i18n="ntp_title">Time &amp; NTP Settings</p>
<div class="card fcrd">
<div id="timeStatus" class="alert ai" style="display:none;margin-bottom:12px"></div>
<div class="fg">
<label data-i18n="ntp_tz">Timezone</label>
<select id="tz">
<option value="" data-i18n="loading">Loading&hellip;</option>
</select>
<small id="tzInfo" data-i18n="ntp_dst_auto">Auto-DST handled by firmware. Transitions detected within 5 seconds.</small>
</div>
<div class="fg">
<label data-i18n="ntp_gmt">Manual GMT Offset (seconds)</label>
<input type="number" id="gmt" readonly style="background:#ECEFF1;color:#607D8B">
<small data-i18n="ntp_gmt_h">Read-only when a named timezone is selected. Select &quot;Manual Offset (custom GMT)&quot; and enter manual offset to override.</small>
</div>
<div class="fg">
<label data-i18n="ntp_srv">NTP Server</label>
<input type="text" id="srv" placeholder="time.google.com" required>
<small data-i18n="ntp_fb">Fallbacks: time.google.com &rarr; time.windows.com &rarr; time.cloudflare.com &rarr; time.facebook.com</small>
</div>
<div class="fg"><label data-i18n="ntp_int">Auto Sync (hours, 1&ndash;24)</label><input type="number" id="shi" min="1" max="24" value="1"></div>
<div style="display:flex;gap:8px;flex-wrap:wrap;align-items:stretch">
<button class="btn bsave" style="flex:1;min-width:140px;margin-top:0;height:40px;padding:0 12px;background:#1565C0;color:#fff;border-radius:6px;font-size:13px;font-weight:600" onclick="save()">&#x1F4BE; <span data-i18n="ntp_save">Save Settings</span></button>
<button class="btn bsync" id="sbtn" style="flex:1;min-width:120px;margin-top:0;height:40px;padding:0 12px;background:#1565C0;color:#fff;border-radius:6px;font-size:13px;font-weight:600;white-space:nowrap" onclick="sync()">&#x1F504; <span data-i18n="ntp_sync">Sync NTP</span></button>
<button class="btn bwarn" id="bsbtn" style="flex:1;min-width:130px;margin-top:0;height:40px;padding:0 12px;background:#1565C0;color:#fff;border-radius:6px;font-size:13px;font-weight:600;white-space:nowrap" onclick="syncFromBrowser()">&#x1F310; <span data-i18n="ntp_bsync">Sync Browser</span></button>
</div>
<small style="display:block;margin-top:12px;color:#90A4AE" data-i18n="ntp_foot">Use Sync Browser when NTP servers are unreachable. NTP will automatically override browser time when available. DS3231 RTC Module is the primary time authority and maintains time across power cycles.</small>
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
  const srcL = tr('ts_src');
  if(auth==='ntp'){
    icon=isStale?'&#x26A0;&#xFE0F;':'&#x2705;';
    msg=srcL+' <strong>'+tr('ts_ntp')+'</strong> \u2014 '+tr(isStale?'ts_stale':'ts_hi');
    cls=isStale?'aw':'ai';
  }else if(auth==='browser'){
    icon='&#x1F310;';msg=srcL+' <strong>'+tr('ts_br')+'</strong> \u2014 '+tr('ts_mod');cls='aw';
  }else if(auth==='ds3231'){
    icon='&#x1F4BF;';msg=srcL+' <strong>'+tr('ts_ds')+'</strong> \u2014 '+tr('ts_hi');cls='ai';
  }else if(auth==='internal_rtc'){
    icon='&#x1F4BF;';msg=srcL+' <strong>'+tr('ts_in')+'</strong> \u2014 '+tr('ts_mod');cls='aw';
  }else if(auth==='rtc'){
    icon='&#x1F4BF;';
    msg=srcL+' <strong>'+tr(d.rtcPresent?'ts_ds':'ts_in')+'</strong> \u2014 '+tr(d.rtcPresent?'ts_hi':'ts_mod');
    cls=d.rtcPresent?'ai':'aw';
  }else{
    icon='&#x26A0;&#xFE0F;';msg=srcL+' <strong>'+tr('ts_none')+'</strong> \u2014 '+tr('ts_none_m');cls='aw';
  }
  let rtcInfo = '';
  if(d.rtcPresent){
    rtcInfo = '<br><small>\u2705 ' + tr('ts_rtc_ok');
    if(d.rtcSynced){
      const age = (typeof d.rtcSyncAge === 'number') ? d.rtcSyncAge : -1;
      rtcInfo += ' | ' + tr('ts_last') + ' ' + ((age < 0 || age === 4294967295) ? tr('ts_never') : tr('ts_s_ago', age));
    }
    rtcInfo += '</small>';
  } else {
    rtcInfo = '<br><small>\u26A0\uFE0F ' + tr('ts_rtc_no') + '</small>';
  }
  let dstInfo = '';
  if(d.tzName){
    const tzSafe = String(d.tzName).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
    dstInfo = '<br><small>\uD83C\uDF0D ' + tr('ts_tz') + ' <strong>' + tzSafe + '</strong> \u2014 ' +
      (d.dstActive ? '<span style="color:#E65100;font-weight:700">' + tr('ts_dst_on') + '</span>' : tr('ts_dst_off')) + '</small>';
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
    manualOpt.textContent = tr('ntp_man_opt');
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
    info.textContent = tr('ntp_dst_auto', cfg.dstActive ? tr('ntp_dst_act', dstH) : tr('ntp_dst_inact'));
  } else {
    info.textContent = tr('ntp_man_info0');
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
    info.textContent = tr('ntp_man_info');
  }
}
function save(){
  const h=parseInt(document.getElementById('shi').value);
  if(isNaN(h)||h<1||h>24){toast(tr('ntp_int_err'),false);return;}
  const srvVal = document.getElementById('srv').value.trim();
  if(srvVal.length === 0){toast(tr('ntp_srv_empty'), false); return;}
  if(srvVal.length >= 48){toast(tr('ntp_srv_len'), false); return;}
  const body = { ntpServer: srvVal, syncHours: h };
  const tzVal = document.getElementById('tz').value;
  if(tzVal === 'Manual' || tzVal === ''){
    const gmtVal = parseInt(document.getElementById('gmt').value);
    if(isNaN(gmtVal) || gmtVal < -50400 || gmtVal > 50400){
      toast(tr('ntp_gmt_rng'), false);
      return;
    }
    body.gmtOffset = gmtVal;
  } else if(tzVal && tzVal.length > 0){
    body.tzName = tzVal;
  }
  fetch('/api/ntp',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)})
    .then(r=>r.json()).then(d=>{
      if(d.success){
        toast(tr('ntp_saved'));
        loadTZ();
        tick();
      } else {
        toast(tr('failed') + ': ' + d.error, false);
      }
    }).catch(()=>toast(tr('error'),false));
}
function sync(){
  const b=document.getElementById('sbtn');
  b.disabled=true;b.textContent=tr('ntp_syncing');
  const preAge = lastNtpSyncAge;
  const startTs = Date.now();
  fetch('/api/ntp/sync',{method:'POST'}).then(r=>r.json()).then(d=>{
    if(!d.success){
      b.disabled=false;b.textContent='\uD83D\uDD04 '+tr('ntp_sync');
      toast(tr('ntp_sync_fail'), false);
      return;
    }
    toast(tr('ntp_syncing'));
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
          b.disabled=false;b.textContent='\uD83D\uDD04 '+tr('ntp_sync');
          toast(tr('ntp_synced'));
          tick();
        } else if(attempts >= 20 || (Date.now() - startTs) > 35000){
          clearInterval(poll);
          b.disabled=false;b.textContent='\uD83D\uDD04 '+tr('ntp_sync');
          toast(tr('ntp_sync_to'), false);
        }
      }).catch(()=>{});
    }, 1000);
  }).catch(()=>{
    b.disabled=false;b.textContent='\uD83D\uDD04 '+tr('ntp_sync');
    toast(tr('error'),false);
  });
}
function syncFromBrowser(){
  const b=document.getElementById('bsbtn');
  b.disabled=true;
  b.textContent=tr('ntp_bsyncing');
  const utcEpoch = Math.floor(Date.now() / 1000);
  fetch('/api/time/browser-sync', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({utc_epoch: utcEpoch})
  })
  .then(r => r.json())
  .then(d => {
    b.disabled = false;
    b.textContent = '\uD83C\uDF10 ' + tr('ntp_bsync');
    if (d.success) {
      const clkEl = document.getElementById('clk');
      const dateEl = document.getElementById('date');
      const safeTime = (typeof d.local_time === 'string' && d.local_time) ? d.local_time : '--:--:--';
      const safeDate = (typeof d.local_date === 'string' && d.local_date) ? d.local_date : '--.--.----';
      const safeWday = (typeof d.weekday === 'string' && d.weekday) ? d.weekday : '';
      if(clkEl) clkEl.textContent = safeTime;
      if(dateEl) dateEl.textContent = (safeWday ? safeWday + ' ' : '') + safeDate;
      let msg = tr('ntp_bs_ok', safeTime + (safeDate !== '--.--.----' ? ' ' + safeDate : ''));
      if(d.rtc_synced) msg += ' | ' + tr('ntp_ds_upd');
      toast(msg);
      tick();
    } else {
      toast(tr('ntp_bs_fail') + ': ' + (d.error || ''), false);
    }
  })
  .catch(() => {
    b.disabled = false;
    b.textContent = '\uD83C\uDF10 ' + tr('ntp_bsync');
    toast(tr('ntp_bs_err'), false);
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
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap" class="cur">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle" data-i18n="ap_title">Access Point Settings</p>
<div class="card fcrd">
<form onsubmit="return false" autocomplete="off">
<div class="alert aw">&#x26A0;&#xFE0F; <span data-i18n="ap_warn">Changing SSID, Password, Channel or Visibility will restart the AP and disconnect all clients. Reconnect to the new SSID afterward.</span></div>
<div style="background:#E3F2FD;padding:10px 12px;border-radius:6px;border-left:3px solid #1565C0;font-size:12px;color:#0D47A1;margin-bottom:12px;line-height:1.7">
<strong data-i18n="ap_def">Factory Default Credentials</strong> <span data-i18n="ap_def_r">(restored after Factory Reset):</span><br>
<span data-i18n="ap_ssid">AP SSID</span>: <code style="background:#fff;padding:1px 5px;border-radius:3px;font-family:monospace">ESP32S3_16CH_Timer_Switch</code><br>
<span data-i18n="ap_pw">AP Password</span>: <code style="background:#fff;padding:1px 5px;border-radius:3px;font-family:monospace">12345678</code><br>
<small style="color:#1565C0" data-i18n="ap_def_h">Factory reset on the System page restores these.</small>
</div>
<div class="fg"><label data-i18n="ap_ssid">AP <label data-i18n="ap_ch">Channel (1&ndash;13)</label>
<select id="ch">
<option value="1">1</option><option value="2">2</option><option value="3">3</option>
<option value="4">4</option><option value="5">5</option><option value="6" data-i18n="ap_ch_def">6 (default)</option>
<option value="7">7</option><option value="8">8</option><option value="9">9</option>
<option value="10">10</option><option value="11">11</option><option value="12">12</option>
<option value="13">13</option>
</select>
<small data-i18n="ap_ch_h">Lower interference: pick a channel not used by nearby networks.</small>
</div>
<div class="fg">
<label data-i18n="ap_vis">SSID Visibility</label>
<select id="hidden">
<option value="0" data-i18n="ap_vis_0">Visible (broadcast SSID)</option>
<option value="1" data-i18n="ap_vis_1">Hidden (do not broadcast)</option>
</select>
</div>
<button type="button" class="btn bsave" onclick="save()" id="apSaveBtn">&#x1F4BE; <span data-i18n="ap_save">Save Settings</span></button>SSID</label><input type="text" id="ssid" maxlength="31" required></div>
<div class="fg"><label data-i18n="ap_pw">AP Password</label><input type="password" id="pw" minlength="8" maxlength="31" placeholder="Leave blank to keep current password" data-i18n-ph="ap_pw_ph"></div>
<div class="fg" style="margin-top:-6px"><label style="display:flex;align-items:center;gap:8px;cursor:pointer;text-transform:none;font-size:13px;font-weight:500;color:#1A1A2E"><input type="checkbox" id="clearPw" style="width:auto;margin:0"> <span data-i18n="ap_rm_pw">Remove password (make AP open)</span></label></div>
<div class="fg">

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
  toast(tr('t_load_err'), false);
});

function save(){
  if(savingAP) return;
  const btn = document.getElementById('apSaveBtn') || document.querySelector('.bsave');

  const ssidEl = document.getElementById('ssid');
  if(!ssidEl){ toast('SSID field not found', false); return; }
  const ssid = (ssidEl.value || '').trim();
  if(!ssid){ toast(tr('ap_ssid_e'), false); return; }
  if(ssid.length > 31){ toast(tr('ap_ssid_l'), false); return; }
  try {
    if(new TextEncoder().encode(ssid).length > 31){ toast(tr('ap_ssid_l'), false); return; }
  } catch(e) {}

  const pwEl = document.getElementById('pw');
  const pw = pwEl ? (pwEl.value || '') : '';
  const clearPwEl = document.getElementById('clearPw');
  const shouldClear = !!(clearPwEl && clearPwEl.checked);

  let pwBytes = pw.length;
  try { pwBytes = new TextEncoder().encode(pw).length; } catch(e) {}

  if(!shouldClear && pw.length > 0 && pw.length < 8){
    toast(tr('ap_pw_8'), false);
    return;
  }
  if(pwBytes > 31){
    toast(tr('ap_pw_l'), false);
    return;
  }
  if(shouldClear && pw.length > 0){
    toast(tr('ap_pw_clr'), false);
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
  if(btn){ btn.disabled = true; btn.textContent = tr('saving'); }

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
        toast(tr('ap_restarted'), false);
        document.body.innerHTML = '<div style="text-align:center;padding:60px 20px;font-family:-apple-system,BlinkMacSystemFont,sans-serif;background:#EEF2F7;min-height:100vh;box-sizing:border-box">'
          + '<div style="background:#fff;max-width:420px;margin:0 auto;border-radius:12px;padding:32px 24px;box-shadow:0 4px 20px rgba(0,0,0,.1)">'
          + '<h2 style="color:#1565C0;margin:0 0 16px;font-size:20px">\u2705 ' + escapeHtml(tr('ap_r1')) + '</h2>'
          + '<p style="font-size:15px;color:#37474F;margin:0 0 20px">' + escapeHtml(tr('ap_r2')) + '</p>'
          + '<p style="font-size:14px;color:#607D8B;margin:0 0 8px">' + escapeHtml(tr('ap_r3')) + '</p>'
          + '<p style="font-size:18px;font-weight:700;color:#1565C0;margin:0 0 20px;word-break:break-word">' + escapeHtml(ssid) + '</p>'
          + '<p style="font-size:14px;color:#607D8B;margin:0 0 8px">' + escapeHtml(tr('ap_r4')) + '</p>'
          + '<p style="font-size:16px;font-weight:700;margin:0"><a href="http://192.168.4.1/" style="color:#1565C0;text-decoration:none">192.168.4.1</a></p>'
          + '</div></div>';
      } else {
        toast(tr('saved'));
        if(btn){ btn.disabled = false; btn.textContent = '\uD83D\uDCBE ' + tr('ap_save'); }
      }
    } else {
      toast(tr('failed') + ': ' + (d.error || ''), false);
      if(btn){ btn.disabled = false; btn.textContent = '\uD83D\uDCBE ' + tr('ap_save'); }
    }
  })
  .catch((e) => {
    if(timeoutId !== undefined) clearTimeout(timeoutId);
    savingAP = false;
    toast(tr('ap_restarted') + (e && e.error ? ' (' + e.error + ')' : ''), false);
    if(btn){ btn.disabled = false; btn.textContent = '\uD83D\uDCBE ' + tr('ap_save'); }
  });
}
</script></body></html>)raw";

// =============================================================================
//  GPIO PAGE
// =============================================================================
const char gpio_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>GPIO</title>
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio" class="cur">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle" data-i18n="gpio_title">GPIO Pin Configuration</p>

<div class="card fcrd">
<div class="alert ai" data-i18n="gpio_info">Configure which GPIO pins control your relays and set active level. Changes take effect immediately.</div>

<div class="fg">
<label data-i18n="gpio_mode">Global Active Level Mode</label>
<select id="globalMode" onchange="saveGlobalMode()">
<option value="0" data-i18n="gpio_m0">Per-Relay Configuration (Individual)</option>
<option value="1" data-i18n="gpio_m1">Global: All Relays Active LOW</option>
<option value="2" data-i18n="gpio_m2">Global: All Relays Active HIGH</option>
</select>
<small data-i18n="gpio_mode_h">Global mode overrides individual relay active level settings. Active LOW means relay activates when pin is LOW. Active HIGH means relay activates when pin is HIGH.</small>
</div>

<div id="pinList">
<h3 style="margin-bottom:10px"><span data-i18n="gpio_relays">Active Relays (MCP1 @ 0x21)</span><span id="relayCount" hidden></span></h3>
<label style="display:flex;align-items:center;gap:8px;margin-bottom:10px;font-size:13px;font-weight:600;color:#607D8B;cursor:pointer"><input type="checkbox" id="showHiddenRelays" onchange="if(gpioData)renderGPIOPins(gpioData)" style="width:auto"> <span data-i18n="gpio_show_hid">Show hidden relays</span></label>
<div id="pins"></div>
</div>

<hr>
<h3 style="margin-bottom:10px" data-i18n="gpio_btns">Active Buttons (MCP2 @ 0x20)</h3>
<label style="display:flex;align-items:center;gap:8px;margin-bottom:10px;font-size:13px;font-weight:600;color:#607D8B;cursor:pointer"><input type="checkbox" id="showHiddenButtons" onchange="if(gpioData)renderButtonInfo(gpioData)" style="width:auto"> <span data-i18n="gpio_show_hidb">Show hidden buttons</span></label>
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
function pinLabel(p){if(p>=100){const i=p-100;return 'MCP1 '+(i<8?'A':'B')+(i&7);}return 'GPIO '+p;}
let gpioData = null;
function saveGlobalMode() {
    const mode = parseInt(document.getElementById('globalMode').value);
    fetch('/api/gpio/global-mode', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify({mode: mode})
    }).then(r=>r.json()).then(d=>{
        if(d.success) {
            toast(tr('gpio_mode_ok'));
            loadGPIO(); 
        } else {
            toast(tr('failed') + ': ' + d.error, false);
        }
    }).catch(()=>toast(tr('error'), false));
}

function renderGPIOPins(d) {
    const globalMode = parseInt(document.getElementById('globalMode').value);
    const isGlobalMode = (globalMode === 1 || globalMode === 2);
    const globalModeText = (globalMode === 1) ? tr('gpio_m1') : (globalMode === 2) ? tr('gpio_m2') : null;
    
    let pinsHtml = '';
    if(isGlobalMode) {
        pinsHtml = `<div style="background:#FFF3E0;padding:10px;border-radius:7px;margin-bottom:12px;border-left:4px solid #F9A825">
            <strong style="color:#E65100">\u26A0\uFE0F ${escapeHtml(tr('gpio_glob_w'))}</strong> ${escapeHtml(globalModeText)}<br>
            <small style="color:#BF360C">${escapeHtml(tr('gpio_glob_h'))}</small>
        </div>`;
    }
    
    const showHidden = !!(document.getElementById('showHiddenRelays') && document.getElementById('showHiddenRelays').checked);
    for(let i=0; i<d.count; i++) {
        const activeLow = d.activeLow ? d.activeLow[i] : true;
        const isHidden = (d.hidden && d.hidden[i]) ? true : false;
        if(isHidden && !showHidden) continue;
        const dimStyle = isHidden ? 'opacity:0.4;' : '';
        const hideBtnLabel = escapeHtml(tr(isHidden ? 'show' : 'hide'));
        const hideBtnClass = isHidden ? 'bon-b' : 'boff-b';
        const displayName = escapeHtml((d.names && d.names[i]) ? d.names[i] : tr('relay_n', i+1));
        pinsHtml += `<div style="display:flex;align-items:center;gap:10px;padding:10px;border:1px solid #E3E8EF;border-radius:7px;margin-bottom:6px;background:#FAFAFA">
            <span style="font-weight:700;min-width:60px;${dimStyle}">${displayName}</span>
            <span style="flex:1;${dimStyle}"><strong>${pinLabel(d.pins[i])}</strong></span>
            <span style="flex:1;font-size:12px;${dimStyle}">${escapeHtml(tr('gpio_act'))} <strong>${activeLow ? 'LOW' : 'HIGH'}</strong></span>
            <button class="btn ${activeLow ? 'bon-b' : 'boff-b'}" 
                onclick="toggleActiveLow(${i})" 
                style="padding:5px 10px;font-size:11px" 
                ${isGlobalMode ? 'disabled' : ''}>
                ${escapeHtml(tr(activeLow ? 'gpio_set_hi' : 'gpio_set_lo'))}
            </button>
            <button class="btn ${hideBtnClass}" onclick="toggleHide(${i})" style="padding:5px 10px;font-size:11px" title="${escapeHtml(tr(isHidden ? 'gpio_show_r' : 'gpio_hide_r'))}">${hideBtnLabel}</button>
        </div>`;
    }
    if(d.count === 0) pinsHtml += '<div style="color:#90A4AE;text-align:center;padding:20px">' + escapeHtml(tr('gpio_none')) + '</div>';
    document.getElementById('pins').innerHTML = pinsHtml;

    renderButtonInfo(d);
}

function renderButtonInfo(d) {
    const box = document.getElementById('showHiddenButtons');
    const showHidden = !!(box && box.checked);
    fetch('/api/btncfg').then(r=>r.json()).then(cfg=>{
        let html = '';
        const bs = 'padding:5px 10px;font-size:11px';
        for(let i = 0; i < 16; i++) {
            const r = cfg[i].r, hid = !!cfg[i].h, rhid = !!(d.hidden && d.hidden[r]);
            if(hid && !showHidden) continue;
            const dim = hid ? 'opacity:0.4;' : '';
            const name = escapeHtml((d.names && d.names[r]) ? d.names[r] : tr('relay_n', r+1));
            html += `<div style="display:flex;align-items:center;gap:10px;padding:8px 10px;border:1px solid #E3E8EF;border-radius:7px;margin-bottom:6px;background:#FAFAFA">
                <span style="font-weight:700;min-width:75px;${dim}">${escapeHtml(tr('btn_n', i+1))}</span>
                <span style="flex:1;${dim}">MCP2 <strong>${i<8?'A':'B'}${i&7}</strong></span>
                <span style="flex:1.6;min-width:0;font-size:12px;overflow-wrap:anywhere;${dim}">\u2192 ${name}${rhid?' '+escapeHtml(tr('gpio_hidden')):''}</span>
                <div style="display:flex;gap:10px;margin-left:auto">
                    <button class="btn baut" onclick="location.href='/button?b=${i}'" style="${bs}">${escapeHtml(tr('settings'))}</button>
                    <button class="btn ${hid?'bon-b':'boff-b'}" onclick="toggleBtnHide(${i},${hid?0:1})" style="${bs}"><span style="display:grid"><span style="grid-area:1/1">${escapeHtml(tr(hid?'show':'hide'))}</span><span style="grid-area:1/1;visibility:hidden">${escapeHtml(tr(hid?'hide':'show'))}</span></span></button>
                </div>
            </div>`;
        }
        document.getElementById('btnInfo').innerHTML = html;
    }).catch(()=>toast(tr('t_load_err'),false));
}

function toggleBtnHide(i, h) {
    fetch('/api/button/hide', {method:'POST', body:new URLSearchParams({b:i, h:h})}).then(r=>{
        if(!r.ok) throw new Error('HTTP '+r.status);
        toast(tr(h ? 'gpio_b_hid' : 'gpio_b_shn'));
        renderButtonInfo(gpioData);
    }).catch(()=>toast(tr('error'), false));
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
    }).catch(()=>toast(tr('t_load_err'),false));
}

function toggleActiveLow(index) {
    fetch('/api/gpio/toggle-active-low', {
        method:'POST',
        headers:{'Content-Type':'application/json'},
        body:JSON.stringify({index:index})
    }).then(r=>r.json()).then(d=>{
        if(d.success) {
            toast(tr('gpio_act_lvl', d.activeLow ? 'LOW' : 'HIGH'));
            loadGPIO();
        } else {
            toast(tr('failed') + ': ' + d.error, false);
        }
    }).catch(()=>toast(tr('error'),false));
}

function toggleHide(index) {
    const current = (gpioData && gpioData.hidden && gpioData.hidden[index]) ? true : false;
    fetch('/api/gpio/hide', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify({index: index, hidden: !current})
    }).then(r=>r.json()).then(d=>{
        if(d.success) {
            toast(tr(!current ? 'gpio_r_hid' : 'gpio_r_shn'));
            loadGPIO();
        } else {
            toast(tr('failed') + ': ' + d.error, false);
        }
    }).catch(()=>toast(tr('error'), false));
}

loadGPIO();
</script></body></html>)raw";

// =============================================================================
//  CONDITIONS PAGE
// =============================================================================
const char condition_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Conditions</title>
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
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
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle"><span data-i18n="cond_title">Conditions</span> — <span id="relayName">&hellip;</span> <a href="/" style="font-size:12px;color:#1565C0;text-decoration:none;margin-left:10px" data-i18n="back">&larr; back</a></p>
<div class="card" style="max-width:960px">
<div id="slotTabs" style="display:flex;gap:4px;margin-bottom:14px;flex-wrap:wrap"></div>
<div style="margin-bottom:12px">
<label style="display:flex;align-items:center;gap:8px;cursor:pointer;font-size:13px">
<input type="checkbox" id="applyAll" style="width:auto"> <span data-i18n="apply_all">Apply to all 8 slots</span>
</label>
</div>
<p style="font-weight:600;margin-bottom:10px;font-size:14px" data-i18n="cond_hdr">Switch relay if the following conditions are met:</p>
<div id="conditionList" style="min-height:60px"></div>
<p style="font-weight:600;margin:16px 0 10px;font-size:14px" data-i18n="act_hdr">Then do this:</p>
<div id="durBox" style="margin-top:14px">
<div class="durrow"><b data-i18n="act_lbl">Action</b>
<select id="act"><option value="0" data-i18n="act_0">Switch relay</option><option value="1" data-i18n="act_1">PWM by sensor</option><option value="2" data-i18n="act_2">Duration</option><option value="3" data-i18n="act_3">Duration + PWM by sensor</option></select></div>
<div id="adjLine" class="durrow" style="display:block">
<div style="margin-bottom:6px"><span data-i18n="ren_sens_c">Sensor</span> <select id="asen"></select></div>
<div class="pwmgrid">
<span></span><span data-i18n="pwm_val">Sensor value</span><span data-i18n="pwm_on">Pulse ON (s)</span><span data-i18n="pwm_off">Pulse OFF (s)</span>
<span data-i18n="pwm_lo">Lower point</span><input type="number" id="va" step="any"><input type="number" id="ona" step="0.1" min="0"><input type="number" id="ofa" step="0.1" min="0">
<span data-i18n="pwm_hi">Upper point</span><input type="number" id="vb" step="any"><input type="number" id="onb" step="0.1" min="0"><input type="number" id="ofb" step="0.1" min="0">
</div>
<small style="display:block;margin-top:6px;color:#90A4AE" data-i18n="pwm_hint">Applies to Auto only. Values between the two points are calculated, outside them the end values apply. Steps of 0.1 s.</small>
</div>
<div id="durLine" class="durrow">
<select id="mode" class="dp"><option value="0" data-i18n="dur_steady">Steady ON</option><option value="1" data-i18n="dur_pulsing">Pulsing</option></select>
<label id="nlbox" style="display:flex;align-items:center;gap:4px"><input type="checkbox" id="nolimit" style="width:auto"> <span data-i18n="all_day">All day</span></label>
<span data-i18n="dur_max">Max time</span><input type="text" id="max" placeholder="hh:mm:ss">
<span class="pu" data-i18n="dur_pon">Pulse ON</span><input type="text" id="on" class="pu" placeholder="hh:mm:ss">
<span class="pu" data-i18n="dur_poff">Pulse OFF</span><input type="text" id="off" class="pu" placeholder="hh:mm:ss">
</div>
<div id="fltMsg" style="display:none;margin-top:6px;color:#E53935;font-weight:700;font-size:13px" data-i18n="pwm_err">SENSOR FAULT: the output is off</div>
<style>.durrow{display:flex;flex-wrap:wrap;align-items:center;gap:6px;padding:6px;margin-bottom:5px;border:1px solid #E3E8EF;border-radius:6px;background:#FAFAFA;font-size:12px;color:#607D8B}.durrow select,.durrow input[type=text],.durrow input[type=number]{padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;width:90px}.durrow select{width:230px;max-width:100%;background:#fff}.pwmgrid{display:grid;grid-template-columns:auto repeat(3,minmax(0,110px));gap:6px;align-items:center;justify-content:start}.pwmgrid input[type=number]{width:100%;box-sizing:border-box}</style>
</div>
<div id="chgBox" style="margin-top:14px">
<div class="durrow"><label style="display:flex;align-items:center;gap:6px;color:#1A1A2E;font-weight:700"><input type="checkbox" id="c_on" style="width:auto"> <span data-i18n="chg_use">Use this relay as a battery charger</span></label></div>
<div id="chgBody" style="display:none">
<div class="durrow"><span data-i18n="chg_type">Battery type</span> <select id="c_type"><option value="0" data-i18n="chg_t0">Lead acid</option><option value="1">Li-ion</option><option value="2">LiFePO4</option><option value="3">NiMH</option></select>
<span data-i18n="chg_rated">Rated voltage</span> <input type="number" id="c_rated" step="0.1" min="1"> V</div>
<div class="durrow"><span data-i18n="dur_mode_l">Mode</span> <select id="c_mode"><option value="3" data-i18n="chg_m3">Automatic</option><option value="0" data-i18n="chg_m0">Full charge</option><option value="1" data-i18n="chg_m1">Trickle</option><option value="2" data-i18n="chg_m2">Maintenance</option></select>
<span data-i18n="chg_vs">Voltage sensor</span> <select id="c_vs"></select></div>
<div class="durrow" id="c_lead"><span data-i18n="chg_is">Current sensor</span> <select id="c_is"></select>
<span id="c_fib"><span data-i18n="chg_fi">Full below</span> <input type="number" id="c_fi" step="any" min="0"></span></div>
<div class="durrow"><span data-i18n="chg_ts">Temperature sensor</span> <select id="c_ts"></select></div>
<div id="c_info" style="font-size:12px;color:#607D8B;padding:4px 6px"></div>
<div id="c_now" style="font-size:12px;font-weight:700;color:#1565C0;padding:0 6px"></div>
<div id="c_warn" style="font-size:12px;font-weight:700;color:#E65100;padding:4px 6px"></div>
<small style="display:block;color:#90A4AE;font-size:11px;padding:0 6px" data-i18n="chg_hint">The resistor must limit the current. The timer plans and conditions decide when charging is allowed; Duration limits the charging time. Pulsing and PWM under Action are ignored.</small>
</div>
</div>
<button type="button" class="btn bsave" id="saveBtn" onclick="saveAll()" style="margin-top:16px">&#x1F4BE; <span data-i18n="save">Save</span></button>
<small style="display:block;margin-top:12px;color:#90A4AE;font-size:11px" data-i18n="cond_foot">Conditions are evaluated continuously while the slot's timer is active (AUTO mode only). If any enabled condition is false, the relay won't switch on. Manual and button override ignore conditions.</small>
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
    const gR=tr('grp_relays'), gB=tr('grp_btns'), gS=tr('grp_sensors'), gC=tr('grp_cnt');
    for(let i=0;i<16;i++) if(rVis(i)||keep(SRC_RELAY+i)) src.push({id:SRC_RELAY+i, name:(relays[i]&&relays[i].name)||tr('relay_n',i+1), group:gR});
    for(let i=0;i<16;i++) if(rVis(i)||keep(SRC_BTN_OVR+i)) src.push({id:SRC_BTN_OVR+i, name:tr('ovr_suf',(buttons[i]&&buttons[i].name)||tr('btn_n',i+1)), group:gB});
    for(let i=0;i<48;i++) if(sVis(i)||keep(SRC_SENSOR+i)) src.push({id:SRC_SENSOR+i, name:(sensors[i]&&sensors[i].name)||tr('ren_sensor_n',i+1), group:gS});
    for(let i=0;i<16;i++) if(rVis(i)||keep(SRC_RELAY_CYCLES+i)) src.push({id:SRC_RELAY_CYCLES+i, name:tr('cyc_suf',(relays[i]&&relays[i].name)||tr('relay_n',i+1)), group:gC});
    for(let i=0;i<16;i++) if(rVis(i)||keep(SRC_RELAY_DAYS_ON+i)) src.push({id:SRC_RELAY_DAYS_ON+i, name:tr('don_suf',(relays[i]&&relays[i].name)||tr('relay_n',i+1)), group:gC});
    src.push({id:SRC_CONSTANT, name:tr('const_val'), group:''});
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
    if(op===0 || op===1 || op===9){
        rightHtml='<span style="flex:1;color:#90A4AE;font-size:11px;padding:6px 8px">'+esc(tr('no_val'))+'</span>';
    } else if(op===8){
        rightHtml=`<input type="number" step="any" class="cond-val" data-idx="${idx}" data-field="rightVal1" value="${line.rightVal1}" placeholder="${esc(tr('ph_low'))}" onchange="onValChange(${idx},'rightVal1',this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;min-width:70px">
                   <span style="color:#607D8B;font-size:12px">${esc(tr('and_w'))}</span>
                   <input type="number" step="any" class="cond-val" data-idx="${idx}" data-field="rightVal2" value="${line.rightVal2}" placeholder="${esc(tr('ph_high'))}" onchange="onValChange(${idx},'rightVal2',this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;min-width:70px">`;
    } else {
        const isConst=(line.rightSource===SRC_CONSTANT);
        rightHtml=`<select class="cond-right" data-idx="${idx}" onchange="onRightChange(${idx},this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px">${srcOptions(line.rightSource, true)}</select>`;
        if(isConst) rightHtml+=`<input type="number" step="any" class="cond-val" data-idx="${idx}" data-field="rightVal1" value="${line.rightVal1}" placeholder="${esc(tr('ph_val'))}" onchange="onValChange(${idx},'rightVal1',this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;min-width:70px">`;
    }
    const dim=line.enabled?'':'opacity:0.45;';
    let opOpts='';
    for(let k=0;k<10;k++) opOpts+=`<option value="${k}"${op===k?' selected':''}>${esc(tr('op_'+k))}</option>`;
    return `<div style="display:flex;align-items:center;gap:6px;padding:6px;border:1px solid #E3E8EF;border-radius:6px;margin-bottom:5px;background:#FAFAFA;${dim}">
        <input type="checkbox" ${line.enabled?'checked':''} onchange="onEnableChange(${idx},this.checked)" title="${esc(tr('cond_dis_t'))}" style="width:auto">
        <select class="cond-left" data-idx="${idx}" onchange="onLeftChange(${idx},this.value)" style="flex:1;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px">${srcOptions(line.leftSource, false)}</select>
        <select class="cond-op" data-idx="${idx}" onchange="onOpChange(${idx},this.value)" style="width:150px;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px">${opOpts}</select>
        ${rightHtml}
        <button type="button" onclick="deleteLine(${idx})" title="${esc(tr('cond_del_t'))}" style="background:#E53935;color:#fff;border:none;width:26px;height:26px;border-radius:5px;cursor:pointer;font-size:14px;line-height:1">&#x00D7;</button>
    </div>`;
}

function renderSlotTabs(){
    const c=document.getElementById('slotTabs');
    let h='';
    for(let s=0;s<8;s++){
        const act=(s===currentSlot);
        const n=(allSlots[s]&&allSlots[s].lines)?allSlots[s].lines.length:0;
        h+=`<button type="button" onclick="selectSlot(${s})" style="padding:6px 12px;border:1px solid #CFD8DC;border-radius:6px;background:${act?'#1565C0':'#FAFAFA'};color:${act?'#fff':'#1A1A2E'};font-weight:600;font-size:13px;cursor:pointer">${esc(tr('slot_n',s+1))}${n?' ('+n+')':''}</button>`;
    }
    c.innerHTML=h;
}

function renderCurrentSlot(){
    durFill();
    const slot=allSlots[currentSlot];
    const c=document.getElementById('conditionList');
    if(!slot || !slot.lines || slot.lines.length===0){
        c.innerHTML='<div style="text-align:center;padding:20px;color:#90A4AE;font-size:13px">'+esc(tr('cond_none'))+'</div>';
        c.innerHTML+='<div style="text-align:center;margin-top:8px"><button type="button" class="btn bon-b" onclick="addLine()">'+esc(tr('cond_add'))+'</button></div>';
        return;
    }
    let h='';
    slot.lines.forEach((line,i)=>{h+=renderLine(line,i);});
    if(slot.lines.length<10) h+='<div style="text-align:center;margin-top:8px"><button type="button" class="btn bon-b" onclick="addLine()">'+esc(tr('cond_add'))+'</button></div>';
    else h+='<div style="text-align:center;padding:8px;color:#90A4AE;font-size:11px">'+esc(tr('cond_max'))+'</div>';
    c.innerHTML=h;
}

function askSaveSlot(nextSlot){
    let ov=document.getElementById('slotPrompt');
    if(!ov){
        ov=document.createElement('div'); ov.id='slotPrompt';
        ov.style.cssText='position:fixed;inset:0;background:rgba(0,0,0,.45);display:flex;align-items:center;justify-content:center;z-index:1000;padding:16px';
        ov.innerHTML='<div style="background:#fff;border-radius:10px;padding:18px;max-width:340px;width:100%;box-shadow:0 8px 28px rgba(0,0,0,.25)"><p id="spMsg" style="font-weight:600;margin-bottom:14px;color:#1A1A2E"></p><div style="display:flex;gap:8px;justify-content:flex-end"><button type="button" id="spNo" class="btn boff-b">'+esc(tr('no'))+'</button><button type="button" id="spYes" class="btn bon-b">'+esc(tr('yes'))+'</button></div></div>';
        document.body.appendChild(ov);
    }
    document.getElementById('spMsg').textContent=tr('cond_ask', currentSlot+1);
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
    if(slot.lines.length>=10){toast(tr('cond_max_t'),false);return;}
    const defSrc=(sourcesList.find(s=>s.id>=SRC_SENSOR&&s.id<SRC_RELAY_CYCLES)||sourcesList.find(s=>s.id!==SRC_CONSTANT)||{id:SRC_SENSOR}).id;
    slot.lines.push({enabled:true,leftSource:defSrc,op:0,rightSource:SRC_CONSTANT,rightVal1:0,rightVal2:0});
    dirtySlot=true;renderSlotTabs();renderCurrentSlot();
}
function deleteLine(i){
    if(!confirm(tr('cond_del'))) return;
    allSlots[currentSlot].lines.splice(i,1);
    dirtySlot=true;renderSlotTabs();renderCurrentSlot();
}

// ---- Action part (shares the slot tabs and the Save button) ----
const D$=i=>document.getElementById(i);
const ADJ=['asen','va','ona','ofa','vb','onb','ofb'];
let durSlots=[], durShown=-1;
const durTs=t=>[t/3600,t%3600/60,t%60].map(v=>String(Math.floor(v)).padStart(2,'0')).join(':');
function durSecs(v){const m=v.trim().match(/^(\d{1,2}):([0-5]\d):([0-5]\d)$/);return m?m[1]*3600+m[2]*60+ +m[3]:-1;}
// action 0 = switch, 1 = PWM, 2 = duration, 3 = duration + PWM
function durVis(){
    const a=+D$('act').value, p=D$('mode').value==='1';
    D$('durLine').style.display=a>=2?'':'none';
    D$('adjLine').style.display=(a&1)?'block':'none';
    document.querySelectorAll('.dp').forEach(e=>e.style.display=a===2?'':'none');
    document.querySelectorAll('.pu').forEach(e=>e.style.display=(a===2&&p)?'':'none');
    D$('nlbox').style.display=(a===2&&p)?'flex':'none';
    D$('max').disabled=a===2&&p&&D$('nolimit').checked;
}
function durFill(){
    const d=durSlots[currentSlot];
    if(!d||durShown===currentSlot) return;
    durShown=currentSlot;
    D$('act').value=(d.en?2:0)+(d.adj?1:0); D$('mode').value=d.mode; D$('nolimit').checked=!!d.nl;
    ['max','on','off'].forEach(k=>D$(k).value=durTs(d[k]));
    ADJ.forEach(k=>D$(k).value=d[k]===null?'':d[k]);
    durVis();
}
async function durLoad(){
    try{
        const sen=await fetch('/api/sensors').then(r=>r.json());
        durSlots=await fetch('/api/duration?relay='+relayIdx).then(r=>r.json());
        const used=new Set(durSlots.map(d=>d.asen));
        sen.forEach((s,i)=>{
            if(s.typeStr==='MCP3'||(s.hidden&&!used.has(i))) return;
            const o=document.createElement('option'); o.value=i; o.textContent=s.name||tr('ren_sensor_n',i+1); D$('asen').appendChild(o);
        });
        durShown=-1; durFill(); durFault();
    }catch(e){toast(tr('t_load_err'),false);}
}
async function durFault(){
    try{
        const d=await fetch('/api/duration?relay='+relayIdx).then(r=>r.json());
        D$('fltMsg').style.display=(d[0]&&d[0].fault)?'':'none';
    }catch(e){}
    setTimeout(durFault,3000);
}
async function durSave(all){
    if(!durSlots.length) return true;
    const a=+D$('act').value;
    const d={en:a>=2?1:0,adj:a&1,mode:+D$('mode').value,nl:D$('nolimit').checked?1:0,ap:1};
    for(const k of ['max','on','off']){d[k]=durSecs(D$(k).value);if(d[k]<0){toast(tr('dur_fmt'),false);return false;}}
    ADJ.forEach(k=>d[k]=D$(k).value);
    try{
        const r=await fetch('/api/duration',{method:'POST',body:new URLSearchParams({relay:relayIdx,slot:currentSlot,all:all?1:0,...d})});
        if(!r.ok){toast(tr(r.status===400?'act_bad':'failed'),false);return false;}
    }catch(e){toast(tr('error'),false);return false;}
    for(let s=0;s<8;s++) if(all||s===currentSlot) durSlots[s]={...d};
    return true;
}
['act','mode','nolimit','max','on','off'].concat(ADJ).forEach(k=>D$(k).addEventListener('change',()=>{dirtySlot=true;durVis();}));

// ---- Battery charger (one per relay, not per plan) ----
let chgLoaded=false;
function chgVis(){
    const on=D$('c_on').checked, type=+D$('c_type').value, lithium=type===1||type===2;
    D$('chgBody').style.display=on?'':'none';
    const tr1=D$('c_mode').querySelector('option[value="1"]');
    tr1.disabled=lithium;
    if(lithium&&D$('c_mode').value==='1') D$('c_mode').value='3';
    D$('c_lead').style.display=type===0?'':'none';
    D$('c_fib').style.display=D$('c_is').value==='255'?'none':'';
    const cell=[2,3.7,3.2,1.2][type], rated=+D$('c_rated').value;
    let info='';
    if(rated>=1){
        const n=Math.max(1,Math.round(rated/cell)), std=n*cell, V=p=>(std*p/100).toFixed(2);
        if(type===0) info=tr('chg_i_lead',n,V(120),V(113));
        else if(type===3) info=tr('chg_i_nimh',n,V(125));
        else info=tr('chg_i_li',n,V([0,111,108][type]),V([0,107,103][type]));
    }
    D$('c_info').textContent=info;
    const limited=durSlots.some(d=>d.en&&!(d.mode===1&&d.nl));
    D$('c_warn').textContent=(on&&!limited)?tr('chg_nolim'):'';
}
async function chgStatus(){
    try{
        const d=await fetch('/api/charger?relay='+relayIdx).then(r=>r.json());
        D$('c_now').textContent=d.on?tr('chg_now',tr('chg_s'+d.state),d.v===null?'?':d.v):'';
    }catch(e){}
    setTimeout(chgStatus,3000);
}
async function chgLoad(){
    try{
        const sen=await fetch('/api/sensors').then(r=>r.json());
        const d=await fetch('/api/charger?relay='+relayIdx).then(r=>r.json());
        const fill=(id,val,none)=>{
            const s=D$(id);
            if(none){const o=document.createElement('option');o.value=255;o.textContent=tr('chg_none');s.appendChild(o);}
            sen.forEach((x,i)=>{
                if(x.typeStr==='MCP3'||(x.hidden&&i!==val)) return;
                const o=document.createElement('option');o.value=i;o.textContent=x.name||tr('ren_sensor_n',i+1);s.appendChild(o);
            });
            if(d.on) s.value=val;
        };
        fill('c_vs',d.vs,false); fill('c_is',d.is,true); fill('c_ts',d.ts,true);
        D$('c_on').checked=!!d.on; D$('c_type').value=d.on?d.type:2; D$('c_mode').value=d.on?d.mode:3;
        D$('c_rated').value=d.on?d.rated:12.8; D$('c_fi').value=d.fi;
        chgLoaded=true; chgVis(); chgStatus();
    }catch(e){toast(tr('t_load_err'),false);}
}
async function chgSave(){
    if(!chgLoaded) return true;
    const d={relay:relayIdx,on:D$('c_on').checked?1:0,type:D$('c_type').value,mode:D$('c_mode').value,
             vs:D$('c_vs').value,is:D$('c_is').value,ts:D$('c_ts').value,rated:D$('c_rated').value,fi:D$('c_fi').value||0};
    try{
        const r=await fetch('/api/charger',{method:'POST',body:new URLSearchParams(d)});
        if(!r.ok){toast(tr(r.status===400?'chg_bad':'failed'),false);return false;}
    }catch(e){toast(tr('error'),false);return false;}
    return true;
}
['c_on','c_type','c_mode','c_rated','c_vs','c_is','c_ts','c_fi'].forEach(k=>D$(k).addEventListener('change',chgVis));

async function saveAll(){
    const btn=document.getElementById('saveBtn');
    if(btn){btn.disabled=true;btn.textContent=tr('saving');}
    const applyAll=document.getElementById('applyAll').checked;
    if(!(await durSave(applyAll)) || !(await chgSave())){if(btn){btn.disabled=false;btn.textContent='\uD83D\uDCBE ' + tr('save');}return false;}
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
            toast(tr(applyAll?'saved_all':'saved'));
            if(applyAll){
                const lines=allSlots[currentSlot].lines||[];
                for(let s=0;s<8;s++) allSlots[s]={lines:JSON.parse(JSON.stringify(lines))};
                savedSlots=JSON.parse(JSON.stringify(allSlots));
                renderSlotTabs();
            }else{
                savedSlots[currentSlot]=JSON.parse(JSON.stringify(allSlots[currentSlot]||{lines:[]}));
            }
        }else toast(tr('failed') + ': ' + (d.error||''),false);
        if(btn){btn.disabled=false;btn.textContent='\uD83D\uDCBE ' + tr('save');}
        return ok;
    }catch(e){toast(tr('error'),false);}
    if(btn){btn.disabled=false;btn.textContent='\uD83D\uDCBE ' + tr('save');}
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
    durLoad().then(chgLoad);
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

const char history_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>History</title>
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/history" class="cur">History</a><a href="/system">System</a>
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
</header>
<main>
<p class="ptitle" data-i18n="nav_history">History</p>
<div class="card" style="display:flex;gap:8px;flex-wrap:wrap;align-items:center;margin-bottom:14px">
<button type="button" class="btn baut rng" data-s="3600" data-i18n="hi_1h">1 hour</button>
<button type="button" class="btn baut rng" data-s="86400" data-i18n="hi_1d">24 hours</button>
<button type="button" class="btn baut rng" data-s="604800" data-i18n="hi_7d">7 days</button>
<button type="button" class="btn baut rng" data-s="2592000" data-i18n="hi_30d">30 days</button>
<span style="flex:1"></span>
<button type="button" class="btn baut" id="csv">&#x2B07; CSV</button>
<button type="button" class="btn bsave" id="add" style="width:auto;margin:0">+ <span data-i18n="hi_add">Add graph</span></button>
</div>
<p id="msg" style="color:#90A4AE;font-size:12px;margin-bottom:10px"></p>
<div id="graphs"></div>
</main>
<div id="toast"></div>
<script>
const $ = id=>document.getElementById(id);
function toast(m,ok=true){const t=$('toast');t.textContent=m;t.className='show '+(ok?'ok':'er');clearTimeout(t._t);t._t=setTimeout(()=>t.className='',3000);}
let items=[], byId={}, lim=[], cfg={g:[]}, days=[], now=0, range=86400, data={s:[],e:[]};
const cache={};
try{ range = +localStorage.getItem('hiRange') || 86400; }catch(e){}
let openList=[];
try{ openList = JSON.parse(localStorage.getItem('hiOpen')||'[]'); }catch(e){}
function keep(){ try{ localStorage.setItem('hiRange',range); localStorage.setItem('hiOpen',JSON.stringify(cfg.g.map(g=>!!g.open))); }catch(e){} }

const color = id=>{ const i = items.findIndex(x=>x.id===id); return 'hsl('+Math.round((211+i*137.508)%360)+',70%,'+(i%2?38:48)+'%)'; };
const onOff = it=>it.k==='r'||it.k==='b'||it.k==='d';
const NAMES={96:'hi_duty',97:'hi_freq',98:'hi_high',99:'hi_low',192:'hi_rssi',193:'hi_mem',194:'hi_rtct'};
function label(it){
  if(NAMES[it.id]) return tr(NAMES[it.id]);
  if(it.k==='q') return it.n+' ('+tr(it.id<144?'hi_pon':'hi_poff')+')';
  if(it.k==='c') return it.n+' ('+tr('hi_chg')+')';
  if(it.k==='v') return it.n+' ('+tr('hi_volt')+')';
  if(it.k==='t') return it.n+' ('+tr('hi_ctime')+')';
  return it.n;
}
const chgName = v=>{ const k=['chg_s0','chg_s1','chg_s2','chg_s3','chg_s4','chg_s5','chg_s6','chg_s7','chg_s8','chg_s9','chg_s10','chg_s11'][v]; return k&&window.I18N&&window.I18N[k] ? tr(k) : String(v); };

function mark(c,kind,x,y,on,col){
  c.beginPath();
  if(kind==='b') c.rect(x-3.5,y-3.5,7,7);
  else if(kind==='d'){ c.moveTo(x,y-4.5); c.lineTo(x+4.5,y+3.5); c.lineTo(x-4.5,y+3.5); c.closePath(); }
  else c.arc(x,y,4,0,7);
  c.fillStyle = on ? col : '#fff'; c.fill();
  c.strokeStyle = col; c.lineWidth = 1.6; c.stroke();
}
function chip(it){
  const s=document.createElement('span'); s.style.cssText='display:inline-flex;align-items:center;gap:4px';
  const cv=document.createElement('canvas'); cv.width=24; cv.height=24; cv.style.cssText='width:12px;height:12px';
  const c=cv.getContext('2d'); c.scale(2,2);
  if(onOff(it)) mark(c,it.k,6,6,true,color(it.id));
  else { c.fillStyle=color(it.id); c.fillRect(0,4.5,12,3); }
  const t=document.createElement('span'); t.textContent=label(it);
  s.append(cv,t); return s;
}

function parse(buf){
  const d=new DataView(buf), out={s:[],e:[]};
  let p=0;
  while(p<d.byteLength){
    const type=d.getUint8(p);
    if(type===69 && p+7<=d.byteLength){ out.e.push([d.getUint32(p+1,true), d.getUint8(p+5), d.getUint8(p+6)]); p+=7; }
    else if(type===83 && p+6<=d.byteLength){
      const n=d.getUint8(p+5), v={};
      if(p+6+n*5>d.byteLength) break;
      for(let i=0;i<n;i++) v[d.getUint8(p+6+i*5)] = d.getFloat32(p+7+i*5,true);
      out.s.push([d.getUint32(p+1,true), v]); p+=6+n*5;
    } else break;
  }
  return out;
}
async function loadData(){
  const from = now-range, today = Math.floor(now/86400), all={s:[],e:[]};
  const want = days.filter(d=>(d+1)*86400>from);
  for(let i=0;i<want.length;i++){
    const d=want[i];
    if(!cache[d] || d>=today){
      if(want.length>2) $('msg').textContent = tr('hi_load', i+1, want.length);
      const r = await fetch('/api/history/day?d='+d);
      cache[d] = r.ok ? parse(await r.arrayBuffer()) : {s:[],e:[]};
    }
    for(const x of cache[d].s) if(x[0]>=from) all.s.push(x);
    for(const x of cache[d].e) if(x[0]>=from) all.e.push(x);
  }
  data=all;
  $('msg').textContent = !now ? tr('hi_noclock') : !data.s.length ? tr('hi_empty') : '';
}

const fmt = (t,long)=>{ const d=new Date(t*1000), p=n=>String(n).padStart(2,'0');
  const hm=p(d.getHours())+':'+p(d.getMinutes()), dm=p(d.getDate())+'.'+p(d.getMonth()+1)+'.';
  return long ? dm+' '+hm : range>86400 ? dm : hm; };

function draw(cv, g, read){
  const list = g.i.map(id=>byId[id]).filter(Boolean);
  const lines = list.filter(it=>!onOff(it) && it.k!=='c'), tracks = list.filter(it=>onOff(it)||it.k==='c');
  const units=[...new Set(lines.map(it=>it.u))];
  const W = cv.parentNode.clientWidth, L=52, R=8, PH=130, TH=20;
  const H = units.length*(PH+14) + tracks.length*TH + 22;
  const dpr = window.devicePixelRatio||1;
  cv.width=W*dpr; cv.height=H*dpr; cv.style.width=W+'px'; cv.style.height=H+'px';
  const c=cv.getContext('2d'); c.scale(dpr,dpr); c.font='11px sans-serif';
  const from=now-range, X=t=>L+(t-from)/range*(W-L-R);
  let y=0;
  for(const u of units){
    const ls=lines.filter(it=>it.u===u);
    let lo=Infinity, hi=-Infinity;
    for(const s of data.s) for(const it of ls){ const v=s[1][it.id]; if(v!==undefined){ if(v<lo)lo=v; if(v>hi)hi=v; } }
    const marks = g.l ? lim.filter(m=>ls.some(it=>it.id===m.s)) : [];
    for(const m of marks){ if(m.v<lo)lo=m.v; if(m.v>hi)hi=m.v; }
    if(lo>hi){ lo=0; hi=1; }
    const pad=(hi-lo)*0.08||1, low=lo; lo-=pad; hi+=pad; if(low>=0 && lo<0) lo=0;
    const Y=v=>y+12+(PH-4)*(1-(v-lo)/(hi-lo));
    c.fillStyle='#607D8B'; c.textAlign='left'; c.fillText(u,2,y+10);
    c.strokeStyle='#E3E8EF'; c.lineWidth=1; c.textAlign='right';
    for(let i=0;i<=4;i++){ const v=lo+(hi-lo)*i/4, yy=Y(v);
      c.beginPath(); c.moveTo(L,yy); c.lineTo(W-R,yy); c.stroke();
      c.fillText(Math.abs(v)>=1000?v.toFixed(0):v.toFixed(1), L-5, yy+4); }
    for(const m of marks){            // limits from the conditions, dashed
      c.strokeStyle=c.fillStyle=color(m.s); c.lineWidth=1; c.setLineDash([5,4]);
      c.beginPath(); c.moveTo(L,Y(m.v)); c.lineTo(W-R,Y(m.v)); c.stroke(); c.setLineDash([]);
      c.textAlign='right'; c.fillText(m.r+' '+m.op+' '+m.v, W-R-2, Y(m.v)-3);
    }
    for(const it of ls){
      // one point per pixel column: the average of its samples
      c.strokeStyle=color(it.id); c.lineWidth=1.8; c.beginPath();
      let px=null, sum=0, n=0, last=0, tsum=0, open=false;
      const flush=()=>{ if(!n) return; const t=tsum/n, xx=X(t), yy=Y(sum/n);
        if(!open || t-last>Math.max(150, range/(W-L-R)*3)) c.moveTo(xx,yy); else c.lineTo(xx,yy);
        open=true; last=t; sum=0; n=0; tsum=0; };
      for(const s of data.s){ const v=s[1][it.id]; if(v===undefined) continue;
        const col=Math.floor(X(s[0])); if(col!==px){ flush(); px=col; }
        sum+=v; tsum+=s[0]; n++; }
      flush(); c.stroke();
    }
    y+=PH+14;
  }
  for(const it of tracks){
    const mid=y+TH/2, col=color(it.id);
    c.fillStyle='#F4F6F9'; c.fillRect(L,y+3,W-L-R,TH-6);
    c.fillStyle='#455A64'; c.textAlign='right';
    let name=it.n; while(name.length>1 && c.measureText(name).width>L-6) name=name.slice(0,-1);
    c.fillText(name, L-4, mid+4);
    c.fillStyle=col;
    for(const s of data.s){ const v=s[1][it.id]; if(v===undefined || v<=0) continue;
      const a=Math.max(L,X(s[0]-60));
      c.globalAlpha = it.k==='c' ? Math.min(0.9,0.2+v*0.07) : 0.15+v/100*0.55;
      c.fillRect(a, y+5, Math.max(1,X(s[0])-a), TH-10); }
    c.globalAlpha=1;
    const ev=data.e.filter(e=>e[1]===it.id);
    // too many switch points would only make a solid line
    if(ev.length <= (W-L-R)/5) for(const e of ev.slice().sort((a,b)=>it.k==='b'?a[2]-b[2]:0)) mark(c,it.k,X(e[0]),mid,e[2]===1,col);
    y+=TH;
  }
  c.fillStyle='#90A4AE';
  const ticks = W<450?3:6;
  for(let i=0;i<=ticks;i++){ c.textAlign = i===0?'left':i===ticks?'right':'center';
    c.fillText(fmt(from+range*i/ticks), L+(W-L-R)*i/ticks, y+15); }

  const show=ev=>{
    const x=ev.clientX-cv.getBoundingClientRect().left; if(x<L) return;
    const t=from+(x-L)/(W-L-R)*range;
    let lo=0, hi=data.s.length-1;
    while(lo<hi){ const m=(lo+hi)>>1; if(data.s[m][0]<t) lo=m+1; else hi=m; }
    const s=data.s[lo];
    if(!s || Math.abs(s[0]-t)>Math.max(120,range/100)){ read.textContent=''; return; }
    read.textContent = fmt(s[0],true)+'   '+list.filter(it=>s[1][it.id]!==undefined).map(it=>{
      const v=s[1][it.id];
      return label(it)+': '+(it.k==='c'?chgName(v):onOff(it)?Math.round(v)+' %':(+v.toFixed(2))+' '+it.u);
    }).join('   ');
  };
  cv.onpointermove=show; cv.onpointerdown=show;
}

function save(){
  keep();
  fetch('/api/history/config',{method:'POST',headers:{'Content-Type':'application/json'},
    body:JSON.stringify({g:cfg.g.map(g=>({n:g.n,i:g.i,l:g.l?1:0}))})})
  .then(r=>r.json()).then(d=>{ if(!d.success) toast(tr('failed'),false); })
  .catch(()=>toast(tr('error'),false));
}
const GROUPS=[['s','hi_g_s'],['d','hi_g_d'],['r','hi_g_r'],['b','hi_g_b'],['q','hi_g_q'],['p','hi_g_p'],['cvt','hi_g_c'],['h','hi_g_h']];
function render(){
  const box=$('graphs'); box.textContent='';
  $('add').disabled = cfg.g.length>=16;
  document.querySelectorAll('.rng').forEach(b=>b.style.background = +b.dataset.s===range ? '#1565C0' : '');
  cfg.g.forEach((g,n)=>{
    const card=document.createElement('div'); card.className='card fcrd'; card.style.cssText='margin-bottom:14px;max-width:900px';
    card.innerHTML='<label style="display:flex;align-items:center;gap:8px;font-weight:700;cursor:pointer;margin:0"><input type="checkbox" autocomplete="off" style="width:auto;margin:0"><span></span></label>';
    const cb=card.querySelector('input'), title=card.querySelector('span');
    title.textContent = g.n || tr('hi_graph', n+1);
    cb.checked=!!g.open;
    cb.onchange=()=>{ g.open=cb.checked; keep(); render(); };
    box.append(card);
    if(!g.open) return;
    const body=document.createElement('div'); body.style.marginTop='12px';
    body.innerHTML='<div style="display:flex;flex-wrap:wrap;gap:12px;font-size:12px;margin-bottom:6px"></div><div><canvas style="display:block;touch-action:pan-y"></canvas></div>'
      +'<div style="font-size:12px;color:#455A64;min-height:18px;white-space:pre-wrap"></div>'
      +'<button type="button" class="btn baut" style="margin-top:8px;padding:9px 18px;font-size:13px"></button>'
      +'<div style="margin-top:6px"></div>';
    card.append(body);
    const [legend, wrap, read, pick, det] = body.children;
    g.i.forEach(id=>{ if(byId[id]) legend.append(chip(byId[id])); });
    if(g.edit===undefined) g.edit = !g.i.length;
    const showPick=()=>{ det.style.display = g.edit ? '' : 'none'; pick.textContent = (g.edit?'\u25B2 ':'\u25BC ')+tr('hi_choose'); };
    pick.onclick=()=>{ g.edit=!g.edit; showPick(); };
    showPick();
    const name=document.createElement('input'); name.type='text'; name.maxLength=30; name.value=g.n||'';
    name.placeholder=tr('hi_name'); name.style.cssText='display:block;width:100%;max-width:300px;margin:8px 0;padding:8px 10px;font-size:13px;border:1px solid #CFD8DC;border-radius:6px;background:#fff';
    name.onchange=()=>{ g.n=name.value.trim(); title.textContent=g.n||tr('hi_graph',n+1); save(); };
    det.append(name);
    for(const [k,key] of GROUPS){
      const its=items.filter(x=>k.includes(x.k)); if(!its.length) continue;
      const h=document.createElement('p'); h.style.cssText='font-size:11px;font-weight:700;color:#90A4AE;margin:8px 0 4px'; h.textContent=tr(key); det.append(h);
      const row=document.createElement('div'); row.style.cssText='display:flex;flex-wrap:wrap;gap:6px 16px;font-size:12px';
      for(const it of its){
        const l=document.createElement('label'); l.style.cssText='display:inline-flex;align-items:center;gap:6px;margin:0;cursor:pointer';
        const x=document.createElement('input'); x.type='checkbox'; x.style.cssText='width:auto;margin:0'; x.checked=g.i.includes(it.id);
        x.onchange=()=>{ if(x.checked) g.i.push(it.id); else g.i=g.i.filter(v=>v!==it.id); g.edit=true; save(); render(); };
        l.append(x,chip(it)); row.append(l);
      }
      det.append(row);
    }
    if(lim.length){
      const l=document.createElement('label'); l.style.cssText='display:flex;align-items:center;gap:6px;margin:12px 0 0;font-size:12px;cursor:pointer';
      const x=document.createElement('input'); x.type='checkbox'; x.style.cssText='width:auto;margin:0'; x.checked=!!g.l;
      x.onchange=()=>{ g.l=x.checked?1:0; save(); render(); };
      const t=document.createElement('span'); t.textContent=tr('hi_lim'); l.append(x,t); det.append(l);
    }
    const del=document.createElement('button'); del.type='button'; del.className='btn bdanger'; del.style.cssText='display:block;margin-top:12px'; del.textContent=tr('hi_del');
    del.onclick=()=>{ if(!confirm(tr('hi_del_c'))) return; cfg.g.splice(n,1); save(); render(); };
    det.append(del);
    draw(wrap.firstChild, g, read);
  });
}

let busy=false;
async function refresh(){
  if(busy) return; busy=true;
  try{
    const r=await fetch('/api/history'); if(!r.ok) throw 0;
    const d=await r.json();
    const first = !items.length && !cfg.g.length;
    items=d.items; byId=Object.fromEntries(items.map(x=>[x.id,x])); now=d.now||0; days=d.days||[]; lim=d.lim||[];
    if(first) cfg={g:(d.cfg.g||[]).map((g,i)=>({n:g.n||'',i:g.i||[],l:g.l||0,open:!!openList[i]}))};
    await loadData();
    if(!document.activeElement || document.activeElement.type!=='text') render();
  }catch(e){ $('msg').textContent=tr('error'); }
  busy=false;
}
document.querySelectorAll('.rng').forEach(b=>b.onclick=async()=>{ range=+b.dataset.s; keep(); await loadData(); render(); });
$('add').onclick=()=>{ if(cfg.g.length>=16) return; cfg.g.push({n:'',i:[],open:true}); save(); render(); };
$('csv').onclick=()=>{
  const comma = (1.5).toLocaleString().includes(',');
  const num = v=>comma ? String(v).replace('.',',') : String(v);
  const ids=[...new Set(cfg.g.flatMap(g=>g.i))].filter(id=>byId[id]);
  const q = s=>'"'+String(s).replace(/"/g,'""')+'"';
  const rows = data.s.map(s=>[s[0], ids.map(id=>s[1][id]===undefined?'':num(+s[1][id].toFixed(2)))])
    .concat(data.e.filter(e=>ids.includes(e[1])).map(e=>[e[0], ids.map(id=>id===e[1]?(e[2]?'ON':'OFF'):'')]))
    .sort((a,b)=>a[0]-b[0]);
  const p=n=>String(n).padStart(2,'0');
  const stamp=t=>{const d=new Date(t*1000); return d.getFullYear()+'-'+p(d.getMonth()+1)+'-'+p(d.getDate())+' '+p(d.getHours())+':'+p(d.getMinutes())+':'+p(d.getSeconds());};
  const text='\ufeff'+[ [tr('hi_time'),...ids.map(id=>q(label(byId[id])+(byId[id].u?' ['+byId[id].u+']':'')))] ,
    ...rows.map(r=>[stamp(r[0]),...r[1]]) ].map(r=>r.join(';')).join('\r\n');
  const a=document.createElement('a'); a.href=URL.createObjectURL(new Blob([text],{type:'text/csv'})); a.download='history.csv'; a.click();
};
window.addEventListener('resize',()=>render());
refresh();
setInterval(()=>{ if(!document.hidden && range<=86400) refresh(); }, 60000);
</script></body></html>)raw";

const char system_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>System</title>
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a><a href="/sensors">Sensors</a><a href="/system" class="cur">System</a>
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle" data-i18n="sys_title">System Information &amp; Settings</p>
<div class="ibar" id="ibar">
<div class="ibox"><div class="l" data-i18n="sys_sta_ip">STA IP</div><div class="v" id="sip">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_ap_ip">AP IP</div><div class="v" id="sap">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_heap">Free Heap</div><div class="v" id="shp">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_up">Uptime</div><div class="v" id="sup">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_rssi">WiFi RSSI</div><div class="v" id="srs">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_lsrc">Last Sync Source</div><div class="v" id="stsrc" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_auth">Current Authority</div><div class="v" id="sauth" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_tz">Timezone</div><div class="v" id="stz" style="font-size:13px;word-break:break-word">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_dst">DST Status</div><div class="v" id="sdst" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_utc">UTC Epoch</div><div class="v" id="sutc" style="font-size:11px">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_ntps">NTP Last Sync</div><div class="v" id="snt">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_brs">Last Browser Sync</div><div class="v" id="sbs">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_nsrv">NTP Server</div><div class="v" id="sns" style="font-size:12px;word-break:break-all">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_chip">Chip Model</div><div class="v" id="sch">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_mdns">mDNS Hostname</div><div class="v" id="smdns">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_rcnt">Relay Count</div><div class="v" id="src">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_gmt">GMT Offset</div><div class="v" id="sgmt" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_drift">Drift Comp</div><div class="v" id="sdrift" style="font-size:13px">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_gpio">GPIO Mode</div><div class="v" id="sactmode" style="font-size:12px">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_mcp1">MCP1 Relays (0x21)</div><div class="v" id="smcp1">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_mcp2">MCP2 Buttons (0x20)</div><div class="v" id="smcp2">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_mcp3">MCP3 H/L Sensors (0x22)</div><div class="v" id="smcp3">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_rtc">DS3231 RTC</div><div class="v" id="srtc">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_rtcs">DS3231 Last Sync</div><div class="v" id="srtcsync">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_rtct">DS3231 Temp</div><div class="v" id="srtctemp">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_sdir">Sync Direction</div><div class="v" id="ssyncdir" style="font-size:12px;color:#7B1FA2;word-break:break-word">&hellip;</div></div>
<div class="ibox"><div class="l" data-i18n="sys_wsta">WiFi Station</div><div class="v" id="stawifi">&hellip;</div></div>
</div>

<div class="card fcrd" style="margin-bottom:14px">
<label style="display:flex;align-items:center;gap:8px;flex-wrap:wrap;font-weight:700;cursor:pointer;margin:0"><input type="checkbox" autocomplete="off" style="width:auto;margin:0" onchange="openBox(this)"> <span data-i18n="sys_lang">Language</span></label>
<div style="display:none;margin-top:12px">
<div class="fg" style="margin-bottom:6px">
<select id="langSel" onchange="setLang(this.value)">
<option value="en">English</option>
<option value="de">Deutsch</option>
<option value="fr">Français</option>
<option value="es">Español</option>
<option value="zh">中文</option>
</select>
<small data-i18n="sys_lang_h">Changes both the Web UI and the LilyGO display language.</small>
</div>
</div>
</div>

<div class="card fcrd" style="margin-bottom:14px">
<label style="display:flex;align-items:center;gap:8px;flex-wrap:wrap;font-weight:700;cursor:pointer;margin:0"><input type="checkbox" autocomplete="off" style="width:auto;margin:0" onchange="openBox(this)"> <span data-i18n="bk_t">Backup and restore</span></label>
<div style="display:none;margin-top:12px">
<p style="color:#90A4AE;font-size:12px;margin-bottom:10px" data-i18n="bk_h">Saves all settings in one file. The file contains your passwords, so keep it private.</p>
<div style="display:flex;gap:8px;flex-wrap:wrap">
<button type="button" class="btn bsave" style="width:auto;margin:0" onclick="location.href='/api/backup'">&#x1F4BE; <span data-i18n="bk_dl">Download backup</span></button>
<button type="button" class="btn baut" onclick="document.getElementById('bkFile').click()">&#x1F4C2; <span data-i18n="bk_up">Restore from file</span></button>
<input type="file" id="bkFile" accept=".r16" style="display:none" onchange="restoreBk(this)">
</div>
</div>
</div>

<div class="card fcrd" style="margin-bottom:14px">
<label style="display:flex;align-items:center;gap:8px;flex-wrap:wrap;font-weight:700;cursor:pointer;margin:0"><input type="checkbox" autocomplete="off" style="width:auto;margin:0" onchange="openBox(this)"> <span data-i18n="upd_t">Firmware update</span> <span id="ghBadge" style="color:#2E7D32;font-size:12px"></span></label>
<div style="display:none;margin-top:12px">
<p style="color:#90A4AE;font-size:12px;margin-bottom:10px" data-i18n="upd_h">All relays are off during an update, then the device restarts. Your settings are kept.</p>
<div style="display:flex;gap:8px;flex-wrap:wrap;align-items:center;margin-bottom:10px;font-size:12px;color:#607D8B">
<strong id="ghVer"></strong>
<button type="button" class="btn baut" onclick="ghCheck()" data-i18n="gh_check">Check GitHub now</button>
<button type="button" class="btn bsave" id="ghInst" style="width:auto;margin:0;display:none" onclick="ghInstall()" data-i18n="gh_inst">Install</button>
<span id="ghState"></span>
</div>
<p style="color:#90A4AE;font-size:12px;margin-bottom:6px" data-i18n="upd_file">Or choose the file firmware.bin from your computer.</p>
<div style="display:flex;gap:8px;flex-wrap:wrap;align-items:center">
<input type="file" id="fwFile" accept=".bin" style="max-width:100%;font-size:12px">
<button type="button" class="btn baut" id="fwBtn" onclick="updateFw()" data-i18n="upd_btn">Update</button>
<span id="fwState" style="font-size:12px;color:#607D8B"></span>
</div>
<div style="margin-top:10px">
<button type="button" class="btn baut" onclick="rollbackFw()">&#x21A9; <span data-i18n="upd_back">Back to previous version</span></button>
</div>
</div>
</div>

<div class="card fcrd" style="margin-bottom:14px">
<label style="display:flex;align-items:center;gap:8px;flex-wrap:wrap;font-weight:700;cursor:pointer;margin:0"><input type="checkbox" autocomplete="off" style="width:auto;margin:0" onchange="openBox(this)"> <span data-i18n="sys_pw_t">Website login</span></label>
<div style="display:none;margin-top:12px">
<p style="color:#90A4AE;font-size:12px;margin-bottom:10px" data-i18n="sys_pw_h">When on, the browser asks for this name and password before it shows the website. 4–16 letters or numbers for the password.</p>
<p id="authState" style="font-size:13px;font-weight:700;margin-bottom:8px;color:#607D8B">…</p>
<div class="fg"><label data-i18n="pw_name">Name</label>
<input type="text" id="webUser" maxlength="16" value="admin" oninput="this.dataset.edited=1" autocomplete="off" autocapitalize="none" style="width:100%;max-width:340px">
</div>
<div class="fg"><label data-i18n="sys_pw_new">Password</label>
<input type="password" id="webPass" maxlength="16" placeholder="e.g. 1234" data-i18n-ph="sys_pw_ph1" autocomplete="new-password" style="width:100%;max-width:340px">
</div>
<div class="fg"><label data-i18n="sys_pw_conf">Repeat password</label>
<input type="password" id="webPass2" maxlength="16" placeholder="repeat password" data-i18n-ph="sys_pw_ph2" autocomplete="new-password" style="width:100%;max-width:340px">
</div>
<div style="display:flex;gap:8px;flex-wrap:wrap">
<button type="button" class="btn bsave" id="pwOn" style="width:auto;margin:0" onclick="saveWebPass()">Switch login on</button>
<button type="button" class="btn baut" id="pwOff" style="width:auto;margin:0" onclick="clearWebPass()" data-i18n="sys_pw_clr">Switch login off</button>
</div>
</div>
</div>

<div class="card fcrd">
<label style="display:flex;align-items:center;gap:8px;flex-wrap:wrap;font-weight:700;cursor:pointer;margin:0"><input type="checkbox" autocomplete="off" style="width:auto;margin:0" onchange="openBox(this)"> <span data-i18n="sys_ctrl">Repair and reset</span></label>
<div style="display:none;margin-top:12px">
<div style="display:flex;gap:10px;flex-wrap:wrap;align-items:center;margin-bottom:10px">
<button class="btn bwarn" onclick="rst()" style="padding:9px 18px;border-radius:6px;font-size:13px;font-weight:600">&#x1F504; <span data-i18n="sys_vfy">Restart connections</span></button>
<span style="color:#90A4AE;font-size:12px" data-i18n="sys_vfy_h">Reconnects WiFi and clock without restarting the box.</span>
</div>
<div style="display:flex;gap:10px;flex-wrap:wrap;align-items:center">
<button class="btn bdanger" onclick="fct()" style="padding:9px 18px;border-radius:6px;font-size:13px;font-weight:600">&#x26A0; <span data-i18n="sys_fct">Factory Reset</span></button>
<span style="color:#90A4AE;font-size:12px" data-i18n="sys_fct_h">Prepares the unit to give away: erases all settings and WiFi data.</span>
</div>
</div>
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
  if(typeof s !== 'number' || !isFinite(s) || s < 0 || s === 4294967295) return tr('ts_never');
  s = Math.floor(s);
  if(s < 60) return tr('sys_just_now');
  if(s < 3600) return tr('sys_min_ago', Math.floor(s/60));
  const h = Math.floor(s/3600);
  return h + 'h ' + Math.floor((s%3600)/60) + 'm';
}

function rssiDesc(r){
  if(typeof r !== 'number' || !isFinite(r) || r === 0) return '\u2014';
  return r + 'dBm (' + tr(r>=-50?'sys_ex':r>=-60?'sys_gd':r>=-70?'sys_fr':'sys_wk') + ')';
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
    const ls = document.getElementById('langSel');
    if(ls && d.lang && document.activeElement !== ls) ls.value = d.lang;
    const as = document.getElementById('authState');
    if (as) {
      as.textContent = tr(d.authEnabled ? 'sys_pw_on' : 'sys_pw_off');
      as.style.color = d.authEnabled ? '#2E7D32' : '#607D8B';
      document.getElementById('pwOn').textContent = tr(d.authEnabled ? 'pw_save_ch' : 'sys_pw_save');
      document.getElementById('pwOff').disabled = !d.authEnabled;
      const wu = document.getElementById('webUser');
      if (d.webUser && !wu.dataset.edited && document.activeElement !== wu) wu.value = d.webUser;
    }

    const sipEl = document.getElementById('sip');
    if(sipEl) sipEl.textContent = (d.wifiConnected && typeof d.ip === 'string' && d.ip && d.ip !== '0.0.0.0') ? d.ip : tr('sys_not_conn');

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
      const tm = {'NTP':['ts_ntp','#2E7D32'],'Browser':['ts_br','#1565C0'],'DS3231':['ts_ds','#7B1FA2'],'Internal RTC':['ts_in','#7B1FA2'],'None':['ts_none','#C62828']};
      const tp = tm[tsrc];
      tsrcEl.style.cssText = 'font-size:13px;font-weight:700;color:' + (tp ? tp[1] : '#C62828');
      tsrcEl.textContent = tp ? tr(tp[0]) : tsrc;
    }

    const sauthEl = document.getElementById('sauth');
    if(sauthEl){
      const auth = (typeof d.authority === 'string' && d.authority) ? d.authority : '';
      let authLabel = '\u2014', authStyle = 'color:#C62828';
      if(auth === 'ntp'){ authLabel = tr('ts_ntp') + (d.authorityStale ? ' (' + tr('ts_stale') + ')' : ''); authStyle = d.authorityStale ? 'color:#F9A825' : 'color:#2E7D32'; }
      else if(auth === 'browser'){ authLabel = tr('ts_br'); authStyle = 'color:#1565C0'; }
      else if(auth === 'ds3231'){ authLabel = tr('ts_ds'); authStyle = 'color:#7B1FA2'; }
      else if(auth === 'internal_rtc'){ authLabel = tr('ts_in'); authStyle = 'color:#F9A825'; }
      else if(auth === 'none'){ authLabel = tr('ts_none'); }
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
        dstEl.textContent = '\u{1F31E} ' + tr('sys_act', dstH);
        dstEl.style.color = '#E65100';
      } else {
        dstEl.textContent = '\u2744\uFE0F ' + tr('sys_std');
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
        smdnsEl.textContent = tr('sys_mdns_no');
      }
    }

    const srcEl = document.getElementById('src');
    if(srcEl){
      const rc = (typeof d.relayActive === 'number') ? d.relayActive : 0;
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
      let modeText = '\u{1F527} ' + tr('sys_per_r');
      if(d.globalActiveMode === 1) modeText = '\u{1F30D} ' + tr('sys_g_lo');
      else if(d.globalActiveMode === 2) modeText = '\u{1F30D} ' + tr('sys_g_hi');
      sactEl.textContent = modeText;
    }

    ['1','2','3'].forEach(n => {
      const el = document.getElementById('smcp' + n); if(!el) return;
      const s = d['mcp' + n];
      el.textContent = s === 1 ? ('\u2705 ' + tr('sys_pres')) : s === 2 ? ('\u274C ' + tr('sys_not_det')) : tr('sys_not_used');
      el.style.color = s === 1 ? '#2E7D32' : s === 2 ? '#C62828' : '#90A4AE';
    });

    const srtcEl = document.getElementById('srtc');
    if(srtcEl){
      srtcEl.textContent = d.rtcPresent ? ('\u2705 ' + tr('sys_pres')) : ('\u274C ' + tr('sys_not_det'));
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
      ssyncEl.textContent = (typeof d.syncDirection === 'string' && d.syncDirection) ? d.syncDirection : tr('sys_not_av');
    }

    const stawifiEl = document.getElementById('stawifi');
    if(stawifiEl){
      const staStatus = d.staEnabled ? (d.wifiConnected ? ('\u2705 ' + tr('wifi_conn')) : ('\u26A0\uFE0F ' + tr('sys_sta_dis'))) : ('\u274C ' + tr('sys_sta_d'));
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
function setLang(v){
  fetch('/api/lang',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({lang:v})})
  .then(r=>r.json()).then(d=>{if(d&&d.success) location.reload(); else toast(tr('failed'),false);})
  .catch(()=>toast(tr('error'),false));
}
function openBox(c){
  c.closest('label').nextElementSibling.style.display = c.checked ? '' : 'none';
}
function postLogin(user, pass, msg){
  fetch('/api/password', {
    method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({user: user, password: pass})
  }).then(r=>r.json()).then(d=>{
    if (d && d.success) {
      toast(tr(msg));
      document.getElementById('webPass').value = '';
      document.getElementById('webPass2').value = '';
      delete document.getElementById('webUser').dataset.edited;
      loadSys();
    } else toast((d && d.error) || tr('failed'), false);
  }).catch(()=>toast(tr('error'), false));
}
function saveWebPass(){
  const u = document.getElementById('webUser').value.trim();
  const a = document.getElementById('webPass').value;
  const b = document.getElementById('webPass2').value;
  if (!/^[A-Za-z0-9]{1,16}$/.test(u)) { toast(tr('pw_name_bad'), false); return; }
  if (a.length < 4 || a.length > 16) { toast(tr('sys_pw_len'), false); return; }
  if (a !== b) { toast(tr('sys_pw_mm'), false); return; }
  if (!/^[A-Za-z0-9]+$/.test(a)) { toast(tr('sys_pw_an'), false); return; }
  postLogin(u, a, 'sys_pw_ok');
}
function clearWebPass(){
  if (!confirm(tr('sys_pw_dis_c'))) return;
  postLogin('', '', 'sys_pw_clrd');
}

loadSys();
setInterval(loadSys, 5000);

function restoreBk(inp){
  const f = inp.files[0];
  inp.value = '';
  if(!f || !confirm(tr('bk_confirm'))) return;
  const fd = new FormData();
  fd.append('file', f);
  fetch('/api/restore',{method:'POST',body:fd}).then(r=>r.json()).then(d=>{
    if(d && d.success){ toast(tr('bk_ok')); setTimeout(()=>location.reload(),15000); }
    else toast(tr((d && d.error) || 'failed'),false);
  }).catch(()=>toast(tr('error'),false));
}
function updateFw(){
  const f = document.getElementById('fwFile').files[0];
  const s = document.getElementById('fwState'), b = document.getElementById('fwBtn');
  if(!f){ toast(tr('upd_none'),false); return; }
  if(!confirm(tr('upd_confirm'))) return;
  const fail = ()=>{ b.disabled = false; s.textContent = tr('upd_bad'); toast(tr('upd_bad'),false); };
  const fd = new FormData();
  fd.append('file', f);
  const x = new XMLHttpRequest();
  x.open('POST','/api/update');
  x.upload.onprogress = e=>{ if(e.lengthComputable) s.textContent = tr('upd_run', Math.round(e.loaded/e.total*100)); };
  x.onload = ()=>{
    let ok = false;
    try{ ok = JSON.parse(x.responseText).success; }catch(e){}
    if(ok){ s.textContent = tr('upd_ok'); toast(tr('upd_ok')); setTimeout(()=>location.reload(),20000); }
    else fail();
  };
  x.onerror = fail;
  b.disabled = true;
  x.send(fd);
}

function ghShow(d){
  document.getElementById('ghVer').textContent = tr('gh_ver', d.version);
  const k = ['', 'gh_checking', 'gh_current', 'gh_new', 'gh_norel', 'gh_off', 'gh_fail'][d.state];
  document.getElementById('ghState').textContent = k ? tr(k, d.latest) : '';
  const b = document.getElementById('ghInst');
  b.style.display = d.state === 3 ? '' : 'none';
  b.dataset.v = d.latest;
  document.getElementById('ghBadge').textContent = d.state === 3 ? '\u2014 ' + tr('gh_new', d.latest) : '';
}
function ghLoad(){
  fetch('/api/github').then(r=>r.json()).then(d=>{
    ghShow(d);
    if(d.state === 1) setTimeout(ghLoad, 2000);
  }).catch(()=>{});
}
function ghCheck(){
  fetch('/api/github/check',{method:'POST'}).then(()=>ghLoad()).catch(()=>toast(tr('error'),false));
}
function ghInstall(){
  const b = document.getElementById('ghInst'), s = document.getElementById('ghState');
  if(!confirm(tr('gh_confirm', b.dataset.v))) return;
  const fail = ()=>{ b.disabled = false; s.textContent = tr('gh_badinst'); toast(tr('gh_badinst'),false); };
  b.disabled = true;
  s.textContent = tr('gh_running');
  fetch('/api/github/install',{method:'POST'}).then(r=>r.json()).then(d=>{
    if(d && d.success){ s.textContent = tr('upd_ok'); toast(tr('upd_ok')); setTimeout(()=>location.reload(),20000); }
    else fail();
  }).catch(fail);
}
ghLoad();

function rollbackFw(){
  if(!confirm(tr('upd_back_c'))) return;
  fetch('/api/rollback',{method:'POST'}).then(r=>r.json()).then(d=>{
    if(d && d.success){ toast(tr('upd_back_ok')); setTimeout(()=>location.reload(),20000); }
    else toast(tr('upd_back_no'),false);
  }).catch(()=>toast(tr('error'),false));
}

function rst(){
  if(!confirm(tr('sys_vfy_c')))return;
  fetch('/api/reset',{method:'POST'}).then(r=>r.json()).then(d=>{
    if(d && d.success)toast(tr('sys_vfy_ok'));
    else toast(tr('sys_vfy_fail'),false);
  }).catch(()=>toast(tr('error'),false));
}

function fct(){
  if(!confirm(tr('sys_fct_c')))return;
  fetch('/api/factory-reset',{method:'POST'}).then(r=>r.json()).then(d=>{
    if(d && d.success)toast(tr('sys_fct_ok'));
    else toast(tr('failed'),false);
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
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename">Rename</a>
<a href="/sensors" class="cur">Sensors</a><a href="/system">System</a>
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle" data-i18n="sens_title">Sensors</p>
<div class="card fcrd" style="max-width:900px">
<label style="display:flex;align-items:center;gap:8px;margin-bottom:10px;font-size:13px;font-weight:600;color:#607D8B;cursor:pointer"><input type="checkbox" id="showHiddenSensors" onchange="render()" style="width:auto"> <span data-i18n="sens_show_hid">Show hidden sensors</span></label>
<label style="display:flex;align-items:center;gap:8px;margin-bottom:4px;font-size:13px;font-weight:600;color:#607D8B;cursor:pointer"><input type="checkbox" id="amOn" autocomplete="off" onchange="setAm(this.checked)" style="width:auto"> <span data-i18n="am_use">AM2320 on pin 43</span></label>
<small style="display:block;margin-bottom:10px;color:#90A4AE;font-size:11px" data-i18n="am_hint">Single-wire mode: SDA to pin 43, SCL to GND, 4.7–10 kΩ from SDA to 3V.</small>
<div id="sensorList"></div>
</div>
<div class="card" style="max-width:900px">
<p style="font-weight:600;margin-bottom:8px;font-size:14px" data-i18n="spi_title">SPI sensor wiring</p>
<div style="overflow-x:auto"><table style="border-collapse:collapse;font-size:12px">
<tr><th style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left" data-i18n="spi_pin">LilyGO pin</th><th style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">MAX31865</th><th style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">MCP3008</th></tr>
<tr><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">3V</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">VIN</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">VDD, VREF</td></tr>
<tr><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">GND</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">GND</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">AGND, DGND</td></tr>
<tr><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">12</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">CLK</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">CLK</td></tr>
<tr><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">11</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">SDI</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">DIN</td></tr>
<tr><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">13</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">SDO</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">DOUT</td></tr>
<tr><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">10</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">CS</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">—</td></tr>
<tr><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">3</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">—</td><td style="padding:5px 10px;border:1px solid #E3E8EF;text-align:left">CS</td></tr>
</table></div>
<small style="display:block;margin-top:8px;color:#90A4AE;font-size:11px" data-i18n="spi_note">Voltage inputs must stay between 0 and 3.3 V.</small>
</div>
</main>
<style>.pwbox{background:#fff;border:1px solid #CFD8DC;border-radius:8px;padding:12px;margin-bottom:10px;font-size:12px;color:#607D8B}.pwcal{background:#F0F7FF;border-color:#90CAF9}.pwhdr{font-size:14px;font-weight:700;color:#1A1A2E;margin-bottom:10px}.pwrow{display:flex;flex-wrap:wrap;align-items:center;gap:6px;padding:8px;margin-bottom:6px;border:1px solid #E3E8EF;border-radius:6px;background:#fff}.pwrow b{color:#1A1A2E}#pwmBox>.pwrow:only-child{margin:0}.pwrow select,.pwrow input[type=number],.pwrow input[type=time]{padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;background:#fff;color:#1A1A2E;max-width:100%}.pwrow input[type=number]{width:80px}.pwgrid{display:grid;grid-template-columns:auto auto auto auto;justify-content:start;gap:6px 12px;align-items:center}@media(max-width:600px){.pwgrid{grid-template-columns:auto auto auto}.pwgrid>span:nth-child(4),.pwgrid>span:nth-child(8){display:none}.pwfreq{grid-column:1/-1}}</style>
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
        const hideLabel = escapeHtml(tr(isHidden ? 'show' : 'hide'));
        const hideBtnClass = isHidden ? 'bon-b' : 'boff-b';
        const valueColor = s.value === 'HIGH' ? '#2E7D32' : (s.value === 'LOW' ? '#C62828' : '#607D8B');
        const displayVal = s.valueDisplay || s.value || '?';
        const rawLowVal     = (typeof s.rawLow     === 'number') ? s.rawLow     : 0;
        const rawHighVal    = (typeof s.rawHigh    === 'number') ? s.rawHigh    : 1;
        const scaledLowVal  = (typeof s.scaledLow  === 'number') ? s.scaledLow  : 0;
        const scaledHighVal = (typeof s.scaledHigh === 'number') ? s.scaledHigh : 1;
        const unitVal = s.unit || '';
        html += '<div style="display:flex;align-items:center;gap:10px;padding:10px;border:1px solid #E3E8EF;border-radius:7px;margin-bottom:6px;background:#FAFAFA">'
            + '<span style="font-weight:700;min-width:140px;cursor:pointer;padding:2px 4px;border-radius:4px;' + dimStyle + '" ondblclick="editName(' + i + ')" id="name_' + i + '" title="' + escapeHtml(tr('rel_dbl')) + '">' + escapeHtml(s.name) + '</span>'
            + '<span style="flex:1;font-size:12px;color:#607D8B;' + dimStyle + '">' + s.typeStr + ' <strong>' + s.pinLabel + '</strong></span>'
            + '<span id="val_' + i + '" style="flex:1;font-size:14px;font-weight:700;color:' + valueColor + ';' + dimStyle + '">' + escapeHtml(displayVal) + '</span>'
            + '<label style="font-size:11px;white-space:nowrap"><input type="checkbox" style="width:auto" ' + (disp[i] === '1' ? 'checked' : '') + ' onchange="setDisp(' + i + ',this.checked)"> ' + escapeHtml(tr('sens_disp')) + '</label>'
            + '<button class="btn baut" onclick="toggleCal(' + i + ')" style="padding:5px 10px;font-size:11px" title="' + escapeHtml(tr('sens_cal')) + '">&#x2699;</button>'
            + '<button class="btn ' + hideBtnClass + '" onclick="toggleHide(' + i + ')" style="padding:5px 10px;font-size:11px">' + hideLabel + '</button>'
            + '</div>'
            + '<div id="cal_' + i + '" style="display:' + (calOpen === i ? 'block' : 'none') + ';margin-bottom:8px">'
            + '<div class="pwbox pwcal"><div class="pwhdr">' + escapeHtml(tr('pwmo_cal')) + '</div>'
            + '<div style="display:grid;grid-template-columns:1fr 1fr 1fr;gap:10px;margin-bottom:8px">'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">' + escapeHtml(tr('sens_rl'))
            + '<input id="rl_' + i + '" type="number" step="any" value="' + rawLowVal + '" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">' + escapeHtml(tr('sens_rh'))
            + '<input id="rh_' + i + '" type="number" step="any" value="' + rawHighVal + '" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">' + escapeHtml(tr('sens_un'))
            + '<input id="un_' + i + '" type="text" maxlength="7" value="' + escapeHtml(unitVal) + '" placeholder="%" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">' + escapeHtml(tr('sens_sl'))
            + '<input id="sl_' + i + '" type="number" step="any" value="' + scaledLowVal + '" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<label style="font-size:11px;color:#607D8B;font-weight:600">' + escapeHtml(tr('sens_sh'))
            + '<input id="sh_' + i + '" type="number" step="any" value="' + scaledHighVal + '" style="width:100%;padding:5px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;margin-top:3px;box-sizing:border-box">'
            + '</label>'
            + '<div style="display:flex;align-items:flex-end;gap:6px">'
            + '<button class="btn bon-b" onclick="saveCal(' + i + ')" style="padding:8px 14px;font-size:12px;flex:1">' + escapeHtml(tr('save')) + '</button>'
            + '<button class="btn baut" onclick="closeCal(' + i + ')" style="padding:8px 14px;font-size:12px;flex:1">' + escapeHtml(tr('close')) + '</button>'
            + '</div>'
            + '</div>'
            + '<small style="display:block;color:#607D8B;font-size:11px">' + escapeHtml(tr('sens_cal_h')) + '</small>'
            + '</div>'
            + pwmBox(i)
            + '</div>';
    });
    if (!html) html = '<div style="text-align:center;padding:20px;color:#90A4AE">' + escapeHtml(tr('sens_none')) + '</div>';
    list.innerHTML = html;
}

// ---- PWM output (GPIO 44), shown in each sensor's settings ----
let pwm = null, pwmDraft = null, pwmFor = -1;
const pwmHM = m => String(Math.floor(m/60)).padStart(2,'0') + ':' + String(m%60).padStart(2,'0');

function pwmLoad() {
    return fetch('/api/pwm').then(r=>r.json()).then(d=>{ pwm = d; }).catch(()=>{});
}
pwmLoad().then(()=>{ if(calOpen !== -1) render(); });

function pwmStart(i) {
    const mine = pwm.sensor === i;
    pwmFor = i;
    pwmDraft = Object.assign({}, pwm, { on: mine ? pwm.on : 0, sensor: i, from: pwmHM(pwm.from), to: pwmHM(pwm.to) });
    if (!mine) Object.assign(pwmDraft, { x1: 0, p1: 0, x2: 3, p2: 100 });
}

// redraw only the PWM box, so typed calibration values stay
function pwmRefresh() {
    const e = document.getElementById('pwmBox');
    if (e) e.outerHTML = pwmBox(calOpen);
}

function pwmSet(key, val) {
    pwmDraft[key] = val;
    // unticking switches a running output off at once (there is no Save button then)
    if (key === 'on' && !val && pwm.on && pwm.sensor === pwmDraft.sensor) pwmSwitchOff();
    if (key === 'on' || key === 'mode' || key === 'gop') pwmRefresh();
}

function pwmSwitchOff() {
    const d = Object.assign({}, pwm, { on: 0 });
    delete d.duty;
    const undo = () => { toast(tr('failed'), false); pwmDraft.on = 1; pwmRefresh(); };
    fetch('/api/pwm', { method: 'POST', body: new URLSearchParams(d) }).then(r=>{
        if (!r.ok) { undo(); return; }
        pwm.on = 0;
        toast(tr('saved'));
    }).catch(undo);
}

function pwmBox(i) {
    if (!pwm || calOpen !== i) return '';      // only the open panel
    if (pwmFor !== i) pwmStart(i);
    const d = pwmDraft, mode = +d.mode, op = +d.gop;
    const t = (k, a) => escapeHtml(tr(k, a));
    const num = (k, step) => '<input type="number" step="' + (step||'any') + '" value="' + d[k] + '" onchange="pwmSet(\'' + k + '\',this.value)">';
    const opt = (v, cur, txt) => '<option value="' + v + '"' + (+cur === v ? ' selected' : '') + '>' + txt + '</option>';
    const unit = s => escapeHtml((s && s.unit) || '');
    let h = '<div class="pwbox" id="pwmBox">';
    if (+d.on && pwm.on && pwm.sensor !== i)
        h += '<div style="font-size:11px;color:#E65100;margin-bottom:5px">' + t('pwmo_moved', (sensors[pwm.sensor]||{}).name || '') + '</div>';
    // one sentence: run the output ... always / when a sensor value ... / daily
    h += '<div class="pwrow"><input type="checkbox" style="width:auto" ' + (+d.on ? 'checked' : '') + ' onchange="pwmSet(\'on\',this.checked?1:0)">'
        + '<b>' + t('pwmo_run') + '</b>';
    if (!+d.on) return h + '</div></div>';       // nothing else until ticked
    h += '<select onchange="pwmSet(\'mode\',this.value)">'
        + [0,1,2].map(m => opt(m, mode, t('pwmo_m' + m))).join('') + '</select>';
    if (mode === 1) {
        const own = tr('pwmo_ops');
        const words = own.indexOf('|') > 0 ? own.split('|') : [0,1,2,3,4,5,6,7,8,9].map(k => tr('op_' + k));
        h += t('pwmo_valof') + '<select onchange="pwmSet(\'gs\',this.value)">'
            + sensors.map((s, k) => (s.hidden && k !== +d.gs) ? '' : opt(k, d.gs, escapeHtml(s.name + ' (' + s.typeStr + ' ' + (s.pinLabel||'') + ')'))).join('') + '</select>'
            + '<select onchange="pwmSet(\'gop\',this.value)">' + words.map((w, k) => opt(k, op, escapeHtml(w))).join('') + '</select>';
        if (op !== 0 && op !== 1 && op !== 9) h += num('g1');
        if (op === 8) h += t('and_w') + num('g2');
        if (op !== 0 && op !== 1 && op !== 9) h += unit(sensors[+d.gs]);
        const end = tr(op === 8 ? 'pwmo_end8' : 'pwmo_end');
        if (end !== '-') h += ' ' + escapeHtml(end);
    }
    if (mode === 2) {
        const tm = k => '<input type="time" value="' + d[k] + '" onchange="pwmSet(\'' + k + '\',this.value)">';
        h += t('pwmo_from') + tm('from') + t('pwmo_to') + tm('to');
    }
    const u = unit(sensors[i]);
    h += '</div><div class="pwrow"><div class="pwgrid">'
        + '<span></span><span>' + t('pwm_val') + ' (' + escapeHtml(sensors[i].name) + ')</span><span>PWM</span><span></span>'
        + '<span>' + t('pwm_lo') + '</span><span>' + num('x1') + ' ' + u + '</span><span>' + num('p1') + ' %</span><span></span>'
        + '<span>' + t('pwm_hi') + '</span><span>' + num('x2') + ' ' + u + '</span><span>' + num('p2') + ' %</span>'
        + '<span class="pwfreq">' + t('pwmo_freq') + ' ' + num('f', 1) + ' Hz</span></div></div>'
        + '<div style="display:flex;align-items:center;gap:8px;flex-wrap:wrap;margin:6px 0">'
        + '<button type="button" class="btn bsave" onclick="pwmSave()" style="width:auto;margin:0;padding:8px 14px">' + t('pwmo_save') + '</button>'
        + '<span id="pwmNow">' + (pwm.sensor === i ? t('pwmo_now', pwm.duty) : '') + '</span></div>'
        + '<small style="display:block;color:#90A4AE;font-size:11px">' + t('pwmo_hint') + '</small></div>';
    return h;
}

function pwmSave() {
    const mins = v => { const p = String(v).split(':'); return (+p[0]||0)*60 + (+p[1]||0); };
    const d = Object.assign({}, pwmDraft, { from: mins(pwmDraft.from), to: mins(pwmDraft.to) });
    delete d.duty;
    // switched off here while another sensor owns the pin: leave that one alone
    if (!+d.on && pwm.on && pwm.sensor !== d.sensor) { toast(tr('pwmo_moved', (sensors[pwm.sensor]||{}).name || ''), false); return; }
    fetch('/api/pwm', { method: 'POST', body: new URLSearchParams(d) }).then(r=>{
        if (!r.ok) { toast(tr(r.status === 400 ? 'pwmo_bad' : 'failed'), false); return; }
        toast(tr('saved'));
        pwmLoad().then(()=>{ pwmFor = -1; render(); });
    }).catch(()=>toast(tr('error'), false));
}

setInterval(()=>{
    if (calOpen === -1 || !pwm) return;
    fetch('/api/pwm').then(r=>r.json()).then(d=>{
        pwm = d;
        const e = document.getElementById('pwmNow');
        if (e) e.textContent = d.sensor === calOpen ? tr('pwmo_now', d.duty) : '';
    }).catch(()=>{});
}, 2000);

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
        toast(tr('sens_cal_num'), false);
        return;
    }
    if (Math.abs(payload.rawHigh - payload.rawLow) < 1e-6) {
        toast(tr('sens_cal_diff'), false);
        return;
    }
    fetch('/api/sensor/calibrate', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify(payload)
    }).then(r => r.json()).then(d => {
        if (d.success) {
            toast(tr('sens_cal_ok'));
            calOpen = -1;
            fetch('/api/sensors').then(r=>r.json()).then(d2=>{
                if (Array.isArray(d2)) sensors = d2;
                render();
            }).catch(()=>render());
        } else {
            toast(tr('failed') + ': ' + (d.error || ''), false);
        }
    }).catch(() => toast(tr('sens_cal_err'), false));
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
            toast(tr(!cur ? 'sens_hid' : 'sens_shn'));
            loadSensors();
        } else {
            toast(tr('failed') + ': ' + (d.error||''), false);
        }
    }).catch(()=>toast(tr('error'), false));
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
            toast(tr('t_name_ok'));
        } else {
            toast(tr('failed') + ': ' + (d.error||''), false);
            cancelEdit();
        }
    }).catch(()=>{ toast(tr('error'), false); cancelEdit(); });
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
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
<header>
<nav>
<a href="/">Relays</a>
<a href="/wifi">WiFi</a>
<a href="/ntp">Time</a>
<a href="/ap">AP</a>
<a href="/gpio">GPIO</a>
<a href="/rename" class="cur">Rename</a>
<a href="/sensors">Sensors</a><a href="/system">System</a>
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
<div class="hdr-r"><span class="dot wd"></span><span class="dot td"></span>&nbsp;<span id="clk">--:--:--</span><span id="date" style="font-size:11px;opacity:.85;margin-left:6px;white-space:nowrap">--/--/----</span></div>
</header>
<main>
<p class="ptitle" data-i18n="ren_relays">Rename Relays</p>
<div class="card fcrd">
<table style="width:100%;border-collapse:collapse">
<thead>
<tr>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase" data-i18n="ren_orig">Original Name</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase" data-i18n="ren_cur">Current Name</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase" data-i18n="ren_new">New Name</th>
</tr>
</thead>
<tbody id="rows"></tbody>
</table>
<button type="button" class="btn bsave" id="saveBtn" onclick="saveAll()" style="margin-top:14px">&#x1F4BE; <span data-i18n="ren_s_rel">Save All Names</span></button>
</div>

<p class="ptitle" style="margin-top:24px" data-i18n="ren_btns">Rename Buttons</p>
<div class="card fcrd">
<table style="width:100%;border-collapse:collapse">
<thead>
<tr>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase" data-i18n="ren_btn">Button</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase" data-i18n="ren_cur">Current Name</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase" data-i18n="ren_new">New Name</th>
</tr>
</thead>
<tbody id="buttonRows"></tbody>
</table>
<button type="button" class="btn bsave" id="saveButtonBtn" onclick="saveAllButtons()" style="margin-top:14px">&#x1F4BE; <span data-i18n="ren_s_btn">Save All Button Names</span></button>
</div>

<p class="ptitle" style="margin-top:24px" data-i18n="ren_sens">Rename Sensors</p>
<div class="card fcrd">
<table style="width:100%;border-collapse:collapse">
<thead>
<tr>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase" data-i18n="ren_sens_c">Sensor</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase" data-i18n="ren_cur">Current Name</th>
<th style="text-align:left;padding:8px 4px;border-bottom:1px solid #CFD8DC;font-size:11px;color:#607D8B;text-transform:uppercase" data-i18n="ren_new">New Name</th>
</tr>
</thead>
<tbody id="sensorRows"></tbody>
</table>
<button type="button" class="btn bsave" id="saveSensorBtn" onclick="saveAllSensors()" style="margin-top:14px">&#x1F4BE; <span data-i18n="ren_s_sens">Save All Sensor Names</span></button>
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
      tbody.innerHTML = '<tr><td colspan="3" style="text-align:center;padding:20px;color:#90A4AE">' + window.tr('ren_no_rel') + '</td></tr>';
      return;
    }
    d.forEach((r, i) => {
      if(r && r.hidden) return;
      const tr = document.createElement('tr');
      const tdOrig = document.createElement('td');
      tdOrig.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;color:#607D8B;font-size:12px';
      tdOrig.textContent = window.tr('relay_n', i + 1);
      const tdCur = document.createElement('td');
      tdCur.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;font-weight:600';
      tdCur.textContent = (r && r.name) || window.tr('relay_n', i + 1);
      const tdNew = document.createElement('td');
      tdNew.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1';
      const input = document.createElement('input');
      input.type = 'text';
      input.id = 'name_' + i;
      input.maxLength = 15;
      input.placeholder = window.tr('ren_ph');
      input.addEventListener('input', () => { input.value = clampUtf8(input.value, 15); });
      input.style.cssText = 'width:100%;padding:7px 10px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;box-sizing:border-box';
      tdNew.appendChild(input);
      tr.appendChild(tdOrig);
      tr.appendChild(tdCur);
      tr.appendChild(tdNew);
      tbody.appendChild(tr);
    });
  }).catch(()=>toast(tr('t_load_err'), false));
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
    toast(tr('ren_no_chg'));
    return;
  }
  const btn = document.getElementById('saveBtn');
  if(btn){ btn.disabled = true; btn.textContent = tr('saving'); }
  Promise.all(updates.map(u =>
    fetch('/api/relay/name', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify(u)
    }).then(r => r.json())
  )).then(results => {
    if(btn){ btn.disabled = false; btn.textContent = '\uD83D\uDCBE ' + tr('ren_s_rel'); }
    const ok = results.every(r => r && r.success);
    if(ok){
      toast(tr('ren_saved_n', updates.length));
      load();
    } else {
      toast(tr('ren_some_fail'), false);
    }
  }).catch(() => {
    if(btn){ btn.disabled = false; btn.textContent = '\uD83D\uDCBE ' + tr('ren_s_rel'); }
    toast(tr('error'), false);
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
      tbody.innerHTML = '<tr><td colspan="3" style="text-align:center;padding:20px;color:#90A4AE">' + window.tr('ren_no_sens') + '</td></tr>';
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
      td2.textContent = s.name || window.tr('ren_sensor_n', i + 1);
      const td3 = document.createElement('td');
      td3.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1';
      const input = document.createElement('input');
      input.type = 'text';
      input.id = 'sname_' + i;
      input.maxLength = 15;
      input.placeholder = window.tr('ren_ph');
      input.addEventListener('input', () => { input.value = clampUtf8(input.value, 15); });
      input.style.cssText = 'width:100%;padding:7px 10px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;box-sizing:border-box';
      td3.appendChild(input);
      tr.appendChild(td1);
      tr.appendChild(td2);
      tr.appendChild(td3);
      tbody.appendChild(tr);
    });
  }).catch(()=>toast(tr('t_load_err'), false));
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
  if(updates.length === 0){ toast(tr('ren_no_chg')); return; }
  const btn = document.getElementById('saveSensorBtn');
  if(btn){ btn.disabled = true; btn.textContent = tr('saving'); }
  Promise.all(updates.map(u =>
    fetch('/api/sensor/name', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify(u)
    }).then(r => r.json())
  )).then(results => {
    if(btn){ btn.disabled = false; btn.textContent = '\uD83D\uDCBE ' + tr('ren_s_sens'); }
    const ok = results.every(r => r && r.success);
    if(ok){
      toast(tr('ren_saved_n', updates.length));
      loadSensorTable();
    } else {
      toast(tr('ren_some_fail'), false);
    }
  }).catch(() => {
    if(btn){ btn.disabled = false; btn.textContent = '\uD83D\uDCBE ' + tr('ren_s_sens'); }
    toast(tr('error'), false);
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
      if(b.hidden) return;
      const tr = document.createElement('tr');
      const td1 = document.createElement('td');
      td1.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;color:#607D8B;font-size:12px';
      td1.textContent = window.tr('btn_n', i + 1) + ' (MCP2 ' + b.pin + ')';
      const td2 = document.createElement('td');
      td2.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1;font-weight:600';
      td2.textContent = b.name;
      const td3 = document.createElement('td');
      td3.style.cssText = 'padding:8px 4px;border-bottom:1px solid #ECEFF1';
      const input = document.createElement('input');
      input.type = 'text';
      input.id = 'bname_' + i;
      input.maxLength = 15;
      input.placeholder = window.tr('ren_ph');
      input.addEventListener('input', () => { input.value = clampUtf8(input.value, 15); });
      input.style.cssText = 'width:100%;padding:7px 10px;border:1px solid #CFD8DC;border-radius:5px;font-size:13px;box-sizing:border-box';
      td3.appendChild(input);
      tr.appendChild(td1);
      tr.appendChild(td2);
      tr.appendChild(td3);
      tbody.appendChild(tr);
    });
  }).catch(()=>toast(tr('t_load_err'), false));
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
  if(updates.length === 0){ toast(tr('ren_no_chg')); return; }
  const btn = document.getElementById('saveButtonBtn');
  if(btn){ btn.disabled = true; btn.textContent = tr('saving'); }
  Promise.all(updates.map(u =>
    fetch('/api/button/name', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify(u)
    }).then(r => r.json())
  )).then(results => {
    if(btn){ btn.disabled = false; btn.textContent = '\uD83D\uDCBE ' + tr('ren_s_btn'); }
    const ok = results.every(r => r && r.success);
    if(ok){
      toast(tr('ren_saved_n', updates.length));
      loadButtonTable();
    } else {
      toast(tr('ren_some_fail'), false);
    }
  }).catch(() => {
    if(btn){ btn.disabled = false; btn.textContent = '\uD83D\uDCBE ' + tr('ren_s_btn'); }
    toast(tr('error'), false);
  });
}

load();
loadButtonTable();
loadSensorTable();
</script></body></html>)raw";


// =============================================================================
//  BUTTON SETTINGS PAGE
// =============================================================================
const char button_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Button</title>
<link rel="stylesheet" href="/style.css"><script src="/lang.js"></script></head><body>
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
<a href="/help#intro">Intro</a><a href="/help#quickstart">Quickstart</a>
<a href="/help#info">Info</a>
<a href="/help#about">About</a>
</nav>
</header>
<main>
<p class="ptitle"><span id="title">Button</span> <a href="/gpio" style="font-size:12px;color:#1565C0;text-decoration:none;margin-left:10px" data-i18n="back">&larr; back</a></p>
<div class="card" style="max-width:960px">
<p style="font-weight:600;margin:0 0 6px;font-size:14px" data-i18n="btnp_rel">Relay</p>
<div class="btnline" style="display:flex;flex-wrap:wrap;align-items:center;gap:6px;padding:6px;margin-bottom:14px;border:1px solid #E3E8EF;border-radius:6px;background:#FAFAFA">
<span style="color:#607D8B;font-size:12px" data-i18n="btnp_ctl">Controls relay</span><select id="r" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:110px"></select>
</div>
<p style="font-weight:600;margin:0 0 6px;font-size:14px" data-i18n="btnp_press">Press</p>
<div class="btnline" style="display:flex;flex-wrap:wrap;align-items:center;gap:6px;padding:6px;margin-bottom:14px;border:1px solid #E3E8EF;border-radius:6px;background:#FAFAFA">
<span style="color:#607D8B;font-size:12px" data-i18n="btnp_short">Short press</span><select id="sa" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:110px"></select>
<span style="color:#607D8B;font-size:12px" data-i18n="btnp_long">Long press</span><select id="la" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:110px"></select>
<span style="color:#607D8B;font-size:12px" data-i18n="btnp_after">after (s)</span><input id="lt" type="number" min="0" max="60" step="0.1" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:70px">
</div>
<p style="font-weight:600;margin:0 0 6px;font-size:14px" data-i18n="btnp_times">Times in seconds</p>
<div class="btnline" style="display:flex;flex-wrap:wrap;align-items:center;gap:6px;padding:6px;margin-bottom:14px;border:1px solid #E3E8EF;border-radius:6px;background:#FAFAFA">
<span style="color:#607D8B;font-size:12px" data-i18n="btnp_ontime">ON time</span><input id="on" type="number" min="1" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:70px">
<span style="color:#607D8B;font-size:12px" data-i18n="dur_pon">Pulse ON</span><input id="pon" type="number" min="1" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:70px">
<span style="color:#607D8B;font-size:12px" data-i18n="dur_poff">Pulse OFF</span><input id="poff" type="number" min="1" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:70px">
</div>
<p style="font-weight:600;margin:0 0 6px;font-size:14px" data-i18n="btnp_end">End switch</p>
<div class="btnline" style="display:flex;flex-wrap:wrap;align-items:center;gap:6px;padding:6px;margin-bottom:14px;border:1px solid #E3E8EF;border-radius:6px;background:#FAFAFA">
<span style="color:#607D8B;font-size:12px" data-i18n="btnp_stop">Stop sensor</span><select id="ss" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:110px"></select>
<span style="color:#607D8B;font-size:12px" data-i18n="btnp_when">Stop when the sensor is</span><select id="sl" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:110px"><option value="0">LOW</option><option value="1">HIGH</option></select>
</div>
<small style="display:block;margin-bottom:4px;color:#90A4AE;font-size:11px" data-i18n="btnp_n1">The end switch stops button runs and Manual ON. Auto uses its own conditions.</small>
<small style="display:block;margin-bottom:4px;color:#90A4AE;font-size:11px" data-i18n="btnp_n2">ON time limits button ON and Manual ON (the shortest of this relay&rsquo;s buttons). It is also the x in &quot;ON for x seconds&quot;.</small>
<small style="display:block;color:#90A4AE;font-size:11px" data-i18n="btnp_n3">An empty field disables that function.</small>
<button type="button" class="btn bsave" onclick="save()" style="margin-top:16px">&#x1F4BE; <span data-i18n="save">Save</span></button>
</div>
</main>
<div id="toast"></div>
<script>
const $=i=>document.getElementById(i);
const b=Math.min(15,Math.max(0,+(new URLSearchParams(location.search).get('b')||0)));
const ACT=[0,1,2,3,4,5].map(i=>tr('btnp_a'+i));
function toast(m,ok=true){const t=$('toast');t.textContent=m;t.className='show '+(ok?'ok':'er');setTimeout(()=>t.className='',3000);}
function add(id,v,text){const o=document.createElement('option');o.value=v;o.textContent=text;$(id).appendChild(o);}
const get=u=>fetch(u).then(r=>r.json());
ACT.forEach((t,i)=>{if(i<5)add('sa',i,t);add('la',i,t);});
Promise.all([get('/api/btncfg'),get('/api/relays'),get('/api/sensors')]).then(([cfg,rel,sen])=>{
  const c=cfg[b];
  $('title').textContent=tr('btn_n',b+1);
  rel.forEach((x,i)=>{if(!x.hidden||i===c.r)add('r',i,x.name||tr('relay_n',i+1));});
  add('ss',255,tr('chg_none'));
  for(let i=0;i<16;i++)add('ss',i,(sen[i]&&sen[i].name)||tr('ren_sensor_n',i+1));
  ['r','sa','la','ss','sl','on','pon','poff'].forEach(k=>$(k).value=c[k]);
  $('lt').value=c.lt<0?'':c.lt/1000;
  ['on','pon','poff'].forEach(k=>{if(!c[k])$(k).value='';});
}).catch(()=>toast(tr('t_load_err'),false));
function save(){
  const d={b:b};
  ['r','sa','la','ss','sl','on','pon','poff'].forEach(k=>d[k]=$(k).value);
  d.lt=$('lt').value===''?'':Math.round($('lt').value*1000);
  fetch('/api/btncfg',{method:'POST',body:new URLSearchParams(d)})
    .then(r=>toast(tr(r.ok?'saved':'failed'),r.ok)).catch(()=>toast(tr('error'),false));
}
</script></body></html>)raw";
