#pragma once
#include <Arduino.h>
#include <WebServer.h>
#include <LittleFS.h>

struct DurCfg { uint32_t maxS, onS, offS; uint8_t enabled, mode, noLimit, apply; };  // mode 0 = steady, 1 = pulsing
static DurCfg durCfg[16][8];
static bool durRunning[16], durExpired[16];
static uint8_t durSrc[16];                    // 0 = auto, 1 = manual, 2 = button
// stored with the Auto bit inverted, so settings saved earlier still mean "Auto only"
inline bool durApplies(const DurCfg& c, int src) { return ((c.apply ^ 1) >> src) & 1; }
static uint32_t durStart[16];
static WebServer* durSrv;
static bool (*durAuth)();

inline void durationReset(int r) { durRunning[r] = false; durExpired[r] = false; }

// signal = what would switch the relay on. Returns what the relay should do.
inline bool durationGate(int r, bool signal, uint8_t slotMask, uint8_t src = 0) {
    if (src != durSrc[r]) { durationReset(r); durSrc[r] = src; }
    if (!signal || (src == 0 && !slotMask)) { durationReset(r); return false; }
    const DurCfg* c = nullptr;
    for (int s = 0; s < 8 && !c; s++)   // Auto: running slot. Manual/Button: first slot with that tick
        if ((src != 0 || (slotMask & (1 << s))) && durCfg[r][s].enabled && durApplies(durCfg[r][s], src)) c = &durCfg[r][s];
    if (!c) { durationReset(r); return true; }
    if (!durRunning[r]) { durRunning[r] = true; durStart[r] = millis(); }
    uint32_t el = millis() - durStart[r];
    bool limited = !(c->mode == 1 && c->noLimit);
    if (limited && (durExpired[r] || el >= c->maxS * 1000UL)) { durExpired[r] = true; return false; }  // wait for LOW
    if (c->mode == 1) return el % ((c->onS + c->offS) * 1000UL) < c->onS * 1000UL;
    return true;
}

static const char duration_html[] PROGMEM = R"raw(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Duration</title>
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
<p class="ptitle">Duration — <span id="relayName">&hellip;</span> <a href="/" style="font-size:12px;color:#1565C0;text-decoration:none;margin-left:10px">&larr; back</a></p>
<div class="card" style="max-width:960px">
<div id="slotTabs" style="display:flex;gap:4px;margin-bottom:14px;flex-wrap:wrap"></div>
<div style="margin-bottom:12px"><label style="display:flex;align-items:center;gap:8px;cursor:pointer;font-size:13px"><input type="checkbox" id="applyAll" style="width:auto"> Apply to all 8 slots</label></div>
<p style="font-weight:600;margin-bottom:10px;font-size:14px">Limit how long the relay stays on:</p>
<div id="line" style="display:flex;flex-wrap:wrap;align-items:center;gap:6px;padding:6px;border:1px solid #E3E8EF;border-radius:6px;background:#FAFAFA">
<input type="checkbox" id="en" style="width:auto" title="Enable duration">
<select id="mode" style="width:150px;padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px"><option value="0">Steady ON</option><option value="1">Pulsing</option></select>
<label class="p" style="display:flex;align-items:center;gap:4px;font-size:12px"><input type="checkbox" id="nolimit" style="width:auto"> All day</label>
<span style="color:#607D8B;font-size:12px">Max time</span><input type="text" id="max" placeholder="hh:mm:ss" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:80px">
<span class="p" style="color:#607D8B;font-size:12px">Pulse ON</span><input type="text" id="on" class="p" placeholder="hh:mm:ss" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:80px">
<span class="p" style="color:#607D8B;font-size:12px">Pulse OFF</span><input type="text" id="off" class="p" placeholder="hh:mm:ss" style="padding:6px 8px;border:1px solid #CFD8DC;border-radius:5px;font-size:12px;flex:1;min-width:80px">
</div>
<div style="display:flex;gap:18px;margin-top:12px;font-size:13px;flex-wrap:wrap"><strong>Apply to:</strong>
<label><input type="checkbox" id="a0" style="width:auto"> Auto</label><label><input type="checkbox" id="a1" style="width:auto"> Manual</label><label><input type="checkbox" id="a2" style="width:auto"> Button</label></div>
<button type="button" class="btn bsave" onclick="saveSlot()" style="margin-top:16px">&#x1F4BE; Save</button>
<small style="display:block;margin-top:12px;color:#90A4AE;font-size:11px">After Max time the relay stays off until its signal has gone off and on again: timer or condition in Auto, OFF then ON in Manual, or the push button. For Manual and Button, the first slot with that box ticked is used.</small>
</div>
</main>
<div id="toast"></div>
<script>
const $=i=>document.getElementById(i);
const q=+(new URLSearchParams(location.search).get('relay')||0), relay=(q>=0&&q<16)?q:0;
let slots=[], cur=0, dirty=false;
function toast(m,ok=true){const t=$('toast');t.textContent=m;t.className='show '+(ok?'ok':'er');clearTimeout(t._t);t._t=setTimeout(()=>t.className='',3000);}
const ts=t=>[t/3600,t%3600/60,t%60].map(v=>String(Math.floor(v)).padStart(2,'0')).join(':');
function secs(v){const m=v.trim().match(/^(\d{1,2}):([0-5]\d):([0-5]\d)$/);return m?m[1]*3600+m[2]*60+ +m[3]:-1;}
function show(){document.querySelectorAll('.p').forEach(e=>e.style.display=$('mode').value==='1'?'':'none');$('max').disabled=$('mode').value==='1'&&$('nolimit').checked;$('line').style.opacity=$('en').checked?1:.45;}
function tabs(){let h='';for(let s=0;s<8;s++){const a=s===cur;h+=`<button type="button" onclick="selectSlot(${s})" style="padding:6px 12px;border:1px solid #CFD8DC;border-radius:6px;background:${a?'#1565C0':'#FAFAFA'};color:${a?'#fff':'#1A1A2E'};font-weight:600;font-size:13px;cursor:pointer">Slot ${s+1}${slots[s]&&slots[s].en?' (on)':''}</button>`;}$('slotTabs').innerHTML=h;}
function fill(){const d=slots[cur];$('en').checked=!!d.en;$('mode').value=d.mode;$('nolimit').checked=!!d.nl;[0,1,2].forEach(n=>$('a'+n).checked=!!(d.ap&(1<<n)));['max','on','off'].forEach(k=>$(k).value=ts(d[k]));dirty=false;tabs();show();}
function selectSlot(s){if(s===cur)return;if(dirty&&confirm('Do you want to save changes to Slot '+(cur+1)+'?')){saveSlot().then(ok=>{if(ok){cur=s;fill();}});return;}cur=s;fill();}
async function saveSlot(){
const d={en:$('en').checked?1:0,mode:+$('mode').value,nl:$('nolimit').checked?1:0,ap:[0,1,2].reduce((v,n)=>v|($('a'+n).checked?1<<n:0),0)};
for(const k of ['max','on','off']){d[k]=secs($(k).value);if(d[k]<0){toast('Use hh:mm:ss',false);return false;}}
const all=$('applyAll').checked;
try{const r=await fetch('/api/duration',{method:'POST',body:new URLSearchParams({relay,slot:cur,all:all?1:0,...d})});
if(!r.ok){toast(r.status===400?'Times must be at least 00:00:01':'Failed',false);return false;}}catch(e){toast('Error saving',false);return false;}
for(let s=0;s<8;s++)if(all||s===cur)slots[s]={...d};
toast(all?'Saved to all 8 slots':'Saved');fill();return true;}
['en','mode','nolimit','max','on','off','a0','a1','a2'].forEach(k=>$(k).addEventListener('change',()=>{dirty=true;show();}));
fetch('/api/relays').then(r=>r.json()).then(r=>$('relayName').textContent=(r[relay]&&r[relay].name)||('Relay '+(relay+1))).catch(()=>{});
fetch('/api/duration?relay='+relay).then(r=>r.json()).then(d=>{slots=d;fill();}).catch(()=>toast('Load error',false));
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
</script></body></html>)raw";

inline void registerDuration(WebServer& srv, bool (*auth)()) {
    durSrv = &srv; durAuth = auth;
    fs::File f = LittleFS.open("/dur.bin", "r");
    if (f) { if (f.size() == sizeof(durCfg)) f.read((uint8_t*)durCfg, sizeof(durCfg)); f.close(); }

    srv.on("/duration", HTTP_GET, []() {
        if (!durAuth()) return;
        durSrv->send_P(200, "text/html", duration_html);
    });
    srv.on("/api/duration", HTTP_GET, []() {
        if (!durAuth()) return;
        int r = constrain(durSrv->arg("relay").toInt(), 0, 15);
        static char j[1024];
        int n = 0;
        for (int s = 0; s < 8; s++) {
            DurCfg& c = durCfg[r][s];
            n += snprintf(j + n, sizeof(j) - n, "%c{\"en\":%u,\"mode\":%u,\"max\":%lu,\"on\":%lu,\"off\":%lu,\"nl\":%u,\"ap\":%u}",
                          s ? ',' : '[', c.enabled, c.mode, (unsigned long)c.maxS, (unsigned long)c.onS, (unsigned long)c.offS, c.noLimit, c.apply ^ 1);
        }
        snprintf(j + n, sizeof(j) - n, "]");
        durSrv->send(200, "application/json", j);
    });
    srv.on("/api/duration", HTTP_POST, []() {
        if (!durAuth()) return;
        int r = constrain(durSrv->arg("relay").toInt(), 0, 15), s = constrain(durSrv->arg("slot").toInt(), 0, 7);
        DurCfg c = {};
        c.enabled = durSrv->arg("en").toInt() ? 1 : 0;
        c.mode = durSrv->arg("mode").toInt() ? 1 : 0;
        c.noLimit = durSrv->arg("nl").toInt() ? 1 : 0;
        c.apply = (durSrv->arg("ap").toInt() & 7) ^ 1;
        c.maxS = constrain(durSrv->arg("max").toInt(), 0, 86400);
        c.onS  = constrain(durSrv->arg("on").toInt(), 0, 86400);
        c.offS = constrain(durSrv->arg("off").toInt(), 0, 86400);
        if (c.enabled && ((c.maxS < 1 && !(c.mode && c.noLimit)) || (c.mode && (c.onS < 1 || c.offS < 1)))) { durSrv->send(400, "text/plain", "bad time"); return; }
        for (int i = 0; i < 8; i++) if (i == s || durSrv->arg("all").toInt()) durCfg[r][i] = c;
        durationReset(r);
        fs::File out = LittleFS.open("/dur.bin", "w");
        bool ok = out && out.write((const uint8_t*)durCfg, sizeof(durCfg)) == sizeof(durCfg);
        if (out) out.close();
        durSrv->send(ok ? 200 : 500, "text/plain", ok ? "ok" : "write failed");
    });
}
