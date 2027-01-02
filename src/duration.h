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

struct AdjCfg { uint8_t on, sensor; uint16_t spare; float cycle, vA, onA, vB, onB, fault, offA, offB; };  // fault: NAN = off
static AdjCfg adjCfg[16][8];
static bool durFault[16];
static uint32_t cycStart[16], cycLen[16], cycOn[16];
float durSensorValue(int idx);            // calibrated value, NAN if missing (main.cpp)

inline void durationReset(int r) { durRunning[r] = false; durExpired[r] = false; durFault[r] = false; cycLen[r] = 0; }

// ON/OFF times follow the sensor; a new value counts from the next cycle
static bool adjGate(int r, const AdjCfg& a) {
    float v = durSensorValue(a.sensor);
    if (isnan(v)) { durFault[r] = true; cycLen[r] = 0; return false; }
    durFault[r] = false;
    uint32_t now = millis();
    if (!cycLen[r] || now - cycStart[r] >= cycLen[r]) {
        float t = (v - a.vA) / (a.vB - a.vA);
        if (t < 0) t = 0;
        if (t > 1) t = 1;
        float on  = a.onA  + t * (a.onB  - a.onA);
        float off = a.offA + t * (a.offB - a.offA);
        cycStart[r] = now;
        cycOn[r]  = (uint32_t)(on * 10 + 0.5f) * 100;
        cycLen[r] = cycOn[r] + (uint32_t)(off * 10 + 0.5f) * 100;
    }
    return now - cycStart[r] < cycOn[r];
}

// signal = what would switch the relay on. Returns what the relay should do.
bool chargerOn(int r);                     // main.cpp
bool chargerGate(int r, bool signal, uint8_t slotMask, uint8_t src);

inline bool durationGate(int r, bool signal, uint8_t slotMask, uint8_t src = 0) {
    if (chargerOn(r)) return chargerGate(r, signal, slotMask, src);
    if (src != durSrc[r]) { durationReset(r); durSrc[r] = src; }
    if (!signal || (src == 0 && !slotMask)) { durationReset(r); return false; }
    if (src != 0) { durationReset(r); return signal; }   // Duration is for Auto only
    const DurCfg* c = nullptr;
    for (int s = 0; s < 8 && !c; s++)   // Auto: running slot. Manual/Button: first slot with that tick
        if ((src != 0 || (slotMask & (1 << s))) && (durCfg[r][s].enabled || adjCfg[r][s].on)) c = &durCfg[r][s];
    if (!c) { durationReset(r); return true; }
    if (!durRunning[r]) { durRunning[r] = true; durStart[r] = millis(); }
    uint32_t el = millis() - durStart[r];
    bool pwm = adjCfg[r][c - durCfg[r]].on;
    bool limited = c->enabled && (pwm || !(c->mode == 1 && c->noLimit));
    if (limited && (durExpired[r] || el >= c->maxS * 1000UL)) { durExpired[r] = true; return false; }  // wait for LOW
    if (pwm) return adjGate(r, adjCfg[r][c - durCfg[r]]);
    if (c->mode == 1) return el % ((c->onS + c->offS) * 1000UL) < c->onS * 1000UL;
    return true;
}

inline void registerDuration(WebServer& srv, bool (*auth)()) {
    durSrv = &srv; durAuth = auth;
    fs::File f = LittleFS.open("/dur.bin", "r");
    if (f) { if (f.size() == sizeof(durCfg)) f.read((uint8_t*)durCfg, sizeof(durCfg)); f.close(); }

    fs::File g = LittleFS.open("/adj.bin", "r");
    if (g) {
        const size_t oldSize = offsetof(AdjCfg, offA);       // saved before OFF times existed
        if (g.size() == sizeof(adjCfg)) g.read((uint8_t*)adjCfg, sizeof(adjCfg));
        else if (g.size() == 128 * oldSize)
            for (int r = 0; r < 16; r++) for (int s = 0; s < 8; s++) {
                AdjCfg& a = adjCfg[r][s]; DurCfg& c = durCfg[r][s];
                g.read((uint8_t*)&a, oldSize);
                a.offA = a.cycle - a.onA; a.offB = a.cycle - a.onB;
                a.on = a.on && c.enabled && c.mode;
                if (a.on && c.noLimit) c.enabled = 0;        // no time limit = PWM only
            }
        g.close();
    }

    srv.on("/duration", HTTP_GET, []() {            // old address: now part of Conditions
        if (!durAuth()) return;
        durSrv->sendHeader("Location", String("/conditions?relay=") + durSrv->arg("relay").toInt());
        durSrv->send(302, "text/plain", "");
    });
    srv.on("/api/duration", HTTP_GET, []() {
        if (!durAuth()) return;
        int r = constrain(durSrv->arg("relay").toInt(), 0, 15);
        static char j[2560];
        int n = 0;
        for (int s = 0; s < 8; s++) {
            DurCfg& c = durCfg[r][s];
            AdjCfg a = adjCfg[r][s];
            if (a.onA + a.offA <= 0) a = { a.on, a.sensor, 0, 0, 5, 2, 10, 0, NAN, 0, 2 };   // first-time values
            char flt[20] = "null";
            if (!isnan(a.fault)) snprintf(flt, sizeof(flt), "%g", a.fault);
            n += snprintf(j + n, sizeof(j) - n, "%c{\"en\":%u,\"mode\":%u,\"max\":%lu,\"on\":%lu,\"off\":%lu,\"nl\":%u,"
                          "\"adj\":%u,\"asen\":%u,\"cyc\":%g,\"va\":%g,\"ona\":%g,\"vb\":%g,\"onb\":%g,\"ofa\":%g,\"ofb\":%g,\"flt\":%s,\"fault\":%u}",
                          s ? ',' : '[', c.enabled, c.mode, (unsigned long)c.maxS, (unsigned long)c.onS, (unsigned long)c.offS,
                          c.noLimit, a.on, a.sensor, a.cycle, a.vA, a.onA, a.vB, a.onB, a.offA, a.offB, flt, durFault[r]);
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
        c.maxS = constrain(durSrv->arg("max").toInt(), 0, 86400);
        c.onS  = constrain(durSrv->arg("on").toInt(), 0, 86400);
        c.offS = constrain(durSrv->arg("off").toInt(), 0, 86400);
        AdjCfg a = {};
        a.on     = durSrv->arg("adj").toInt() ? 1 : 0;
        a.sensor = constrain(durSrv->arg("asen").toInt(), 0, 47);
        a.offA   = durSrv->arg("ofa").toFloat();
        a.offB   = durSrv->arg("ofb").toFloat();
        a.vA     = durSrv->arg("va").toFloat();
        a.onA    = durSrv->arg("ona").toFloat();
        a.vB     = durSrv->arg("vb").toFloat();
        a.onB    = durSrv->arg("onb").toFloat();
        a.fault  = durSrv->arg("flt").length() ? durSrv->arg("flt").toFloat() : NAN;
        auto badPt = [](float on, float off) { return on < 0 || off < 0 || on + off < 0.5f || on + off > 3600; };
        bool bad = c.enabled && c.maxS < 1 && !(c.mode && c.noLimit && !a.on);
        if (c.enabled && c.mode && !a.on && (c.onS < 1 || c.offS < 1)) bad = true;
        if (a.on && (a.vA == a.vB || badPt(a.onA, a.offA) || badPt(a.onB, a.offB))) bad = true;
        if (bad) { durSrv->send(400, "text/plain", "bad values"); return; }
        for (int i = 0; i < 8; i++) if (i == s || durSrv->arg("all").toInt()) { durCfg[r][i] = c; adjCfg[r][i] = a; }
        durationReset(r);
        fs::File out = LittleFS.open("/dur.bin", "w");
        bool ok = out && out.write((const uint8_t*)durCfg, sizeof(durCfg)) == sizeof(durCfg);
        if (out) out.close();
        out = LittleFS.open("/adj.bin", "w");
        ok = ok && out && out.write((const uint8_t*)adjCfg, sizeof(adjCfg)) == sizeof(adjCfg);
        if (out) out.close();
        durSrv->send(ok ? 200 : 500, "text/plain", ok ? "ok" : "write failed");
    });
}
