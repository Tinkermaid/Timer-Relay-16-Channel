/*
===============================================================================
 *  ESP32S3 16-Channel Automatic Relay Timer Switchboard
 *  Author: Lisa Price
 *  Github: https://www.github.com/
 *  License: GPLv3
 *  Donations please by Paypal: Lisas4@hotmail.com
===============================================================================
*/

#include <WiFi.h>
#include <esp_wifi.h>
#include <WiFiUdp.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <ESPmDNS.h>
#include <Wire.h>
#include <RTClib.h>
#include <TFT_eSPI.h>
#include <FS.h>
#include <LittleFS.h>
#include <Update.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Adafruit_BME280.h>
#include <Adafruit_ADS1X15.h>
#include <BH1750.h>
#include <Adafruit_MAX31865.h>
#include <Adafruit_MCP3008.h>
#include <U8g2_for_TFT_eSPI.h>
#include "web_pages.h"
#include "language.h"
#include "board_images.h"
#include "duration.h"
#include "help.h"

// =============================================================================
//  Preferences (NVS)
// =============================================================================
Preferences preferences;
#define NVS_NAMESPACE "relay16"
#define EEPROM_MAGIC   0x1234
#define EEPROM_VERSION 14
#define FW_VERSION     "1.1.2"   // raise this for every GitHub release
#define EXT_CFG_MAGIC  0xEC
#define RELAY_CONFIG_MAGIC 0x1CE5

// =============================================================================
//  Year 2106+ Support
// =============================================================================
#define MIN_UNIX_TIME_64 1577836800ULL
#define MAX_UNIX_TIME_64 4294967295ULL 
#define VALID_UNIX_TIME_64(epoch) ((epoch) >= MIN_UNIX_TIME_64 && (epoch) <= MAX_UNIX_TIME_64)

// =============================================================================
//  Day-of-Week / Month-of-Year Masks
// =============================================================================
#define DAY_ALL   0x7F
#define MONTH_ALL 0x0FFF

// =============================================================================
//  Timing Constants
// =============================================================================
static const unsigned long NTP_RETRY_INTERVAL   =   30000UL;
static const unsigned long WIFI_CHECK_INTERVAL  =   10000UL;
static const unsigned long WIFI_CONNECT_TIMEOUT =   20000UL;
static const unsigned long SCHEDULE_PROCESS_INTERVAL = 250UL;
static const unsigned long RTC_REBASE_INTERVAL  =  300000UL;
static const unsigned long DS3231_SYNC_INTERVAL =  3600000UL;

// =============================================================================
//  DST Cache Timing
// =============================================================================
static const unsigned long DST_CACHE_TTL_SECONDS = 5ULL;
static const unsigned long DST_CACHE_INVALIDATE_INTERVAL = 5000UL;

// =============================================================================
//  NTP Async State Machine Constants
// =============================================================================
#define NTP_STATE_IDLE       0
#define NTP_STATE_CONNECTING 1

// =============================================================================
//  64-bit NTP Constants
// =============================================================================
#define NTP_PACKET_SIZE 48
#define NTP_PORT 123
#define NTP_TIMEOUT 3000
#define NTP_EPOCH_OFFSET 2208988800ULL

// =============================================================================
//  Memory Management
// =============================================================================
static const unsigned long MEMORY_CLEANUP_INTERVAL = 30000UL;

// =============================================================================
//  mDNS Settings
// =============================================================================
#define MDNS_HOSTNAME_DEFAULT "esp32s3"

// =============================================================================
//  NTP Fallback Pool
// =============================================================================
static const char* NTP_SERVERS[] = {
    "time.google.com",
    "time.windows.com",
    "time.cloudflare.com",
    "time.facebook.com"
};
static const uint8_t NUM_NTP_SERVERS = 4;

// =============================================================================
//  Time Source Tracking
// =============================================================================
#define TIME_SOURCE_NONE    0
#define TIME_SOURCE_NTP     1
#define TIME_SOURCE_BROWSER 2
#define TIME_SOURCE_RTC     3
static uint8_t timeSource = TIME_SOURCE_NONE;
static unsigned long lastBrowserSync = 0;

// =============================================================================
//  DS3231 RTC
// =============================================================================
RTC_DS3231 rtc;
bool rtcPresent = false;

// =============================================================================
//  MCP2 Button Expander (direct Wire, no library)
// =============================================================================
#define MCP2_I2C_ADDR   0x20
#define MCP_REG_IODIRA 0x00
#define MCP_REG_IODIRB 0x01
#define MCP_REG_GPPUA  0x0C
#define MCP_REG_GPPUB  0x0D
#define MCP_REG_GPIOA  0x12
#define MCP_REG_GPIOB  0x13
#define NUM_BUTTONS    16
bool mcp2Present = false;
#define MCP1_I2C_ADDR 0x21
#define MCP1_PIN_BASE 100
bool mcp1Present = false;
#define MCP3_I2C_ADDR 0x22
bool mcp3Present = false;

// =============================================================================
//  Sensors (Phase 1b - MCP3 only)
// =============================================================================
#define MAX_SENSORS 48
#define SENSOR_TYPE_MCP3      0
#define SENSOR_TYPE_BME280_T  1
#define SENSOR_TYPE_BME280_H  2
#define SENSOR_TYPE_BME280_P  3
#define SENSOR_TYPE_BH1750    4
#define SENSOR_TYPE_ADS1115   5
#define SENSOR_TYPE_MAX31865  6
#define SENSOR_TYPE_MCP3008   7
#define SENSOR_TYPE_BME2_T    8     // second BME280
#define SENSOR_TYPE_BME2_H    9
#define SENSOR_TYPE_AM_T      10    // AM2320
#define SENSOR_TYPE_AM_H      11
#define SENSOR_MAGIC 0x5E05
#define SENSOR_MAGIC_OLD 0x5E05

// Sensor slot base indices
#define SENSOR_BASE_MCP3     0
#define SENSOR_BASE_BME280_T 16
#define SENSOR_BASE_BME280_H 17
#define SENSOR_BASE_BME280_P 18
#define SENSOR_BASE_BH1750   19
#define SENSOR_BASE_ADS1115  20    // 20..31 (3 devices x 4 channels)
#define SENSOR_BASE_MAX31865 32
#define SENSOR_BASE_MCP3008  33    // 33..40 (1 device, 8 channels)
#define SENSOR_BASE_BME2_T   41    // second BME280
#define SENSOR_BASE_BME2_H   42
#define SENSOR_BASE_AM_T     43    // AM2320
#define SENSOR_BASE_AM_H     44

// SPI pins for MAX31865 + MCP3008
#define SPI_SCK_PIN   12
#define SPI_MOSI_PIN  11
#define SPI_MISO_PIN  13
#define MAX31865_CS   10
#define MCP3008_CS    3
#define AM_PIN        43    // AM2320 data

struct SensorConfig {
    uint8_t type;
    uint8_t pin;
    char name[16];
    bool hidden;
    float rawLow;
    float rawHigh;
    float scaledLow;
    float scaledHigh;
    char unit[8];
    uint16_t magic;
} __attribute__((packed));

SensorConfig sensors[MAX_SENSORS];
static bool buttonPrev[NUM_BUTTONS]      = {true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true};
static bool buttonStable[NUM_BUTTONS]    = {true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true};
static unsigned long buttonDebounce[NUM_BUTTONS] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

// =============================================================================
//  Display (8-bit sprite, 320x170)
// =============================================================================
TFT_eSPI tft = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&tft);
U8g2_for_TFT_eSPI u8f;
bool displayReady = false;

static bool hasMultiByte3(const char* s) {
    if (!s) return false;
    for (; *s; s++) if (((uint8_t)*s) >= 0xE0) return true;
    return false;
}
static void setU8Font(const char* txt, uint8_t sz) {
    if (safeLang() == LANG_ZH || hasMultiByte3(txt)) {
        u8f.setFont(sz == 0 ? u8g2_font_wqy12_t_gb2312 : u8g2_font_wqy16_t_gb2312);
    } else {
        if (sz == 0)      u8f.setFont(u8g2_font_helvR10_te);
        else if (sz == 1) u8f.setFont(u8g2_font_helvB14_te);
        else              u8f.setFont(u8g2_font_helvB24_te);
    }
}
static int16_t u8fWidth(const char* txt, uint8_t sz) {
    setU8Font(txt, sz);
    return u8f.getUTF8Width(txt ? txt : "");
}
static void drawUTF8(const char* txt, int16_t x, int16_t y, uint8_t datum, uint8_t sz, uint16_t fg) {
    if (!txt) txt = "";
    setU8Font(txt, sz);
    u8f.setFontMode(1);
    u8f.setForegroundColor(fg);
    int16_t w = u8f.getUTF8Width(txt);
    int8_t ta = u8f.getFontAscent(), td = u8f.getFontDescent();
    int16_t dx = x, dy = y;
    if (datum == TC_DATUM || datum == MC_DATUM || datum == BC_DATUM) dx -= w / 2;
    else if (datum == TR_DATUM || datum == MR_DATUM || datum == BR_DATUM) dx -= w;
    if (datum == TL_DATUM || datum == TC_DATUM || datum == TR_DATUM) dy += ta;
    else if (datum == ML_DATUM || datum == MC_DATUM || datum == MR_DATUM) dy += (ta + td) / 2;
    else dy += td;
    u8f.drawUTF8(dx, dy, txt);
}
static uint8_t rotationStep = 0;
static unsigned long rotationStepStart = 0;
static unsigned long manualEventTime = 0;
static uint8_t manualEventChannel = 255;
static bool manualEventState = false;
static uint8_t drawnScreen = 255;
static uint8_t mcpUsed = 0, mcpMissing = 0;     // bit 0 = MCP1, 1 = MCP2, 2 = MCP3
static bool    mcpListShowing = false;
static uint8_t drawnArg = 255;
static unsigned long lastRedrawAt = 0;

#define COL_BLACK     0x0000
#define COL_WHITE     0xFFFF
#define COL_GREY      0x8410
#define COL_DGREY     0x4208
#define COL_CYAN      0x07FF
#define COL_GREEN     0x07E0
#define COL_ORANGE    0xFDA0
#define COL_MAGENTA   0xF81F
#define COL_AMBER     0xFFE0
#define COL_RED       0xF800
unsigned long lastRTCDSync = 0;
bool rtcTimeValid = false;
static uint8_t rtcFailCount = 0;
static const uint8_t RTC_FAIL_THRESHOLD = 3;
static float         cachedRtcTemp          = NAN;
static unsigned long lastRtcTempRead        = 0;
static const unsigned long RTC_TEMP_READ_INTERVAL = 10000UL;

// =============================================================================
//  WiFi Scan Pause System
// =============================================================================
static bool wifiPausedForScan = false;
static unsigned long wifiPauseUntil = 0;
static const unsigned long WIFI_PAUSE_DURATION = 15000UL;
static unsigned long lastScanAttempt = 0;

// =============================================================================
//  Millis-Safe Time Comparison Macros
// =============================================================================
inline bool timeHasElapsed(unsigned long current, unsigned long previous, unsigned long interval) {
    return (current - previous) >= interval;
}
inline bool isTimeReached(unsigned long current, unsigned long target) {
    return (int32_t)(current - target) >= 0;
}

// =============================================================================
//  DNS / Web Server
// =============================================================================
DNSServer        dnsServer;
WebServer        server(80);
const byte       DNS_PORT = 53;

// Web UI password (empty = protection off). Username is always "admin".
static char webPass[17] = {0};
#define WEB_AUTH_USER "admin"   // name after a factory reset
static char webUser[17] = WEB_AUTH_USER;

// =============================================================================
//  Relay Config
// =============================================================================
#define MAX_RELAYS 16
// change gpio (I removed 4 pins because my lilygo does not have enugh)
// maybe later switch to I2C pinout through multiplexer
const uint8_t DEFAULT_RELAY_PINS[] = {100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115};

// =============================================================================
//  Dynamic GPIO Config
// =============================================================================
struct GPIOPinConfig {
    uint8_t pins[MAX_RELAYS];
    uint8_t count;
    uint16_t magic;
    bool activeLow[MAX_RELAYS];
};
GPIOPinConfig gpioConfig;
#define GPIO_CONFIG_MAGIC 0xD002

// =============================================================================
//  Data Structures
// =============================================================================
struct TimerSchedule {
    uint8_t  startHour[8], startMinute[8], startSecond[8];
    uint8_t  stopHour[8],  stopMinute[8],  stopSecond[8];
    bool     enabled[8];
    uint8_t  days[8][12];          // weekdays per month (0=Jan … 11=Dec)
    uint32_t monthDays[8][12];     // dates 1–31 per month
    uint16_t monthMask[8];
};

struct RelayConfig {
    TimerSchedule schedule;
    bool          manualOverride;
    bool          manualState;
    char          name[16];
    uint16_t      magic;
};

struct SystemConfig {
    uint16_t magic;
    uint8_t  version;
    char     sta_ssid[32];
    char     sta_password[64];
    char     ap_ssid[32];
    char     ap_password[32];
    char     ntp_server[48];
    int32_t  gmt_offset;
    int32_t  daylight_offset;
    uint64_t last_rtc_epoch;
    char     tz_name[32];
    uint8_t  tz_rule_id;
    uint8_t  tz_auto_dst;
    uint8_t  tz_reserved[2];
} __attribute__((packed));

struct ExtConfig {
    uint8_t magic;
    uint8_t ap_channel;
    uint8_t ntp_sync_hours;
    uint8_t ap_hidden;
    uint8_t global_active_mode;
    uint8_t sta_enabled;
    uint8_t reserved[26];
} __attribute__((packed));

// =============================================================================
//  Timezone Rule Table
// =============================================================================
struct TZRule {
    const char* name;
    int32_t     std_offset;
    int32_t     dst_offset;
    uint8_t     dst_start_mon;
    uint8_t     dst_start_wday;
    uint8_t     dst_start_nth;
    uint8_t     dst_start_mday;
    uint8_t     dst_start_hour;
    uint8_t     dst_start_min;
    uint8_t     dst_end_mon;
    uint8_t     dst_end_wday;
    uint8_t     dst_end_nth;
    uint8_t     dst_end_mday;
    uint8_t     dst_end_hour;
    uint8_t     dst_end_min;
};

static const TZRule TZ_TABLE[] = {
    {"UTC",                       0,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Asia/Manila",           28800,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Asia/Tokyo",            32400,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Asia/Shanghai",         28800,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Asia/Kolkata",          19800,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Asia/Dubai",            14400,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Asia/Singapore",        28800,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Asia/Hong_Kong",        28800,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Asia/Seoul",            32400,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Asia/Bangkok",          25200,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Australia/Sydney",      36000,   39600,    10,  0,    1,   0,  2, 0,    4,  0,    1,   0,  3, 0},
    {"Australia/Perth",       28800,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Australia/Brisbane",    36000,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Europe/London",             0,    3600,     3,  0, 0xFE,   0,  1, 0,   10,  0, 0xFE,   0,  2, 0},
    {"Europe/Paris",           3600,    7200,     3,  0, 0xFE,   0,  2, 0,   10,  0, 0xFE,   0,  3, 0},
    {"Europe/Berlin",          3600,    7200,     3,  0, 0xFE,   0,  2, 0,   10,  0, 0xFE,   0,  3, 0},
    {"Europe/Moscow",         10800,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"America/New_York",     -18000,  -14400,     3,  0,    2,   0,  2, 0,   11,  0,    1,   0,  2, 0},
    {"America/Chicago",      -21600,  -18000,     3,  0,    2,   0,  2, 0,   11,  0,    1,   0,  2, 0},
    {"America/Denver",       -25200,  -21600,     3,  0,    2,   0,  2, 0,   11,  0,    1,   0,  2, 0},
    {"America/Los_Angeles",  -28800,  -25200,     3,  0,    2,   0,  2, 0,   11,  0,    1,   0,  2, 0},
    {"America/Sao_Paulo",    -10800,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Pacific/Auckland",      43200,   46800,     9,  0, 0xFE,   0,  2, 0,    4,  0,    1,   0,  3, 0},
    {"Pacific/Honolulu",     -36000,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
    {"Africa/Cairo",           7200,   10800,     4,  5, 0xFE,   0,  0, 0,   10,  4, 0xFE,   0, 24, 0},
    {"Africa/Johannesburg",    7200,       0,     0,  0, 0xFF,   0,  0, 0,    0,  0, 0xFF,   0,  0, 0},
};
static const uint8_t TZ_TABLE_SIZE = sizeof(TZ_TABLE) / sizeof(TZ_TABLE[0]);

// =============================================================================
//  Self-Healing
// =============================================================================
struct HealthMetrics {
    uint32_t wifiFailures = 0;
    unsigned long lastRecoveryAttempt = 0;
};

// =============================================================================
//  Globals
// =============================================================================
SystemConfig sysConfig;
ExtConfig    extConfig;
RelayConfig  relayConfigs[MAX_RELAYS];
HealthMetrics health;
static bool  buttonOverrideOn[MAX_RELAYS] = {false};  // force ON (Button ON)
static bool  buttonForceOff[MAX_RELAYS]   = {false};  // force OFF (from button while was ON)

// =============================================================================
//  Button names (Phase 2)
// =============================================================================
#define BUTTON_NAMES_MAGIC 0xB077
struct ButtonNameStore {
    char names[16][16];
    uint16_t magic;
} __attribute__((packed));
ButtonNameStore buttonNameStore;

// =============================================================================
//  Conditions (Batch 3)
// =============================================================================
#define COND_LINES_MAX          10
#define COND_MAGIC              0xC0D0
#define COND_MAGIC_V2           0xC0D1
#define COND_OP_IS_HIGH         0
#define COND_OP_IS_LOW          1
#define COND_OP_EQ              2
#define COND_OP_NE              3
#define COND_OP_LT              4
#define COND_OP_LE              5
#define COND_OP_GT              6
#define COND_OP_GE              7
#define COND_OP_BETWEEN         8
#define COND_OP_OK              9
#define COND_SRC_RELAY          0
#define COND_SRC_BTN_OVR        16
#define COND_SRC_SENSOR         32
#define COND_SRC_RELAY_CYCLES   80   // shifted from 64
#define COND_SRC_RELAY_DAYS_ON  96   // shifted from 80
#define COND_SRC_CONSTANT       112  // shifted from 96
#define COND_SRC_OLD_RELAY_CYCLES   64
#define COND_SRC_OLD_RELAY_DAYS_ON  80
#define COND_SRC_OLD_CONSTANT       96

struct ConditionLine {
    uint8_t enabled;
    uint8_t leftSource;
    uint8_t op;
    uint8_t rightSource;
    float   rightVal1;
    float   rightVal2;
} __attribute__((packed));

struct ConditionSet {
    ConditionLine lines[COND_LINES_MAX];
    uint8_t  count;
    uint16_t magic;
} __attribute__((packed));

struct RelayConditions {
    ConditionSet slots[8];
} __attribute__((packed));

RelayConditions relayConditions[MAX_RELAYS];

// =============================================================================
//  Condition evaluation + counters + display event system
// =============================================================================
static bool scheduleConditionMet[MAX_RELAYS] = {false};
static uint16_t mcp3CachedRaw = 0xFFFF;
static unsigned long timerStartTime[MAX_RELAYS] = {0};
static uint8_t activeSlotMask[MAX_RELAYS] = {0};

#define SCREEN_COUNTDOWN  5
#define SCREEN_BIG_ON     6
#define SCREEN_BIG_OFF    7
#define SCREEN_LIST       8
#define SCREEN_COND_FAIL  9

static uint8_t       displayEventScreen    = 255;
static uint8_t       displayEventChannel   = 0;
static unsigned long displayEventTimestamp = 0;

void triggerDisplayEvent(uint8_t screen, uint8_t channel) {
    displayEventScreen = screen;
    displayEventChannel = channel;
    displayEventTimestamp = millis();
}

#define RELAY_COUNTER_MAGIC 0xC07E
struct RelayCounters {
    uint32_t cycles[MAX_RELAYS];
    uint64_t lastOnEpoch[MAX_RELAYS];
    uint16_t magic;
} __attribute__((packed));
RelayCounters relayCounters;

// Hidden buttons, independent of the relays (kept as text in NVS "btn_hid")
static uint16_t btnHiddenMask = 0;
static inline bool isBtnHidden(int b) { return b >= 0 && b < 16 && (btnHiddenMask & (1 << b)); }

// Hidden relay mask (persisted in extConfig.reserved[0..1])
static uint16_t relayHiddenMask = 0;

static inline bool isRelayHidden(uint8_t idx) {
    if (idx >= MAX_RELAYS) return false;
    return (relayHiddenMask & (1 << idx)) != 0;
}

// RTC
uint64_t      internalEpoch            = 0;
float         driftCompensation        = 1.0f;
bool          rtcInitialized           = false;
unsigned long rtcMicrosAtLastSync      = 0;
unsigned long lastRTCRebase            = 0;

// RTC Auto-Save
static unsigned long lastInternalRTCSave = 0;
static const unsigned long INTERNAL_RTC_SAVE_INTERVAL = 3600000UL;

// NTP
uint8_t       ntpFailCount    = 0;
unsigned long lastNTPSync     = 0;
unsigned long lastNTPAttempt  = 0;

// NTP Async
static uint8_t  ntpAsyncState = NTP_STATE_IDLE;
static unsigned long ntpAsyncPhaseStart = 0;
static WiFiUDP  ntpUDP;
static uint8_t  ntpPacketBuffer[NTP_PACKET_SIZE];
static bool     ntpReceived = false;
static uint64_t ntpResult = 0;
static uint8_t  ntpRetryCount = 0;
static uint8_t  ntpAsyncStage = 0;

// WiFi
bool          wifiConnected         = false;
unsigned long lastWiFiCheck         = 0;
uint8_t       wifiReconnectAttempts = 0;
unsigned long wifiGiveUpUntil       = 0;
static const uint8_t MAX_RECONNECT  = 10;
bool          wifiConnecting        = false;
unsigned long wifiConnectStart      = 0;

// WiFi Scan
volatile bool scanInProgress  = false;
volatile int  scanResultCount = -1;
unsigned long scanStartTime   = 0;

// mDNS
bool          mdnsStarted           = false;
char          mdnsHostname[32]      = MDNS_HOSTNAME_DEFAULT;

// =============================================================================
//  Schedule Engine
// =============================================================================
static bool     scheduleActiveCache[MAX_RELAYS] = {false};
static unsigned long lastScheduleCacheUpdate = 0;
static const unsigned long SCHEDULE_CACHE_INTERVAL = 250UL;
static unsigned long lastScheduleProcess = 0;
static bool lastRelayOutputs[MAX_RELAYS] = {false};
static unsigned long lastStateChangeGlobal[MAX_RELAYS] = {0};
static bool lastDebouncedStateGlobal[MAX_RELAYS] = {false};

// =============================================================================
//  Memory Management
// =============================================================================
static unsigned long lastMemoryCleanup = 0;
static unsigned long lastHeapCheck = 0;

// =============================================================================
//  DST Cache
// =============================================================================
static int32_t  cachedDstOffset = 0;
static uint64_t cachedDstForEpoch = 0;
static bool     cachedDstValid = false;

// =============================================================================
//  Self-Healing Class
// =============================================================================
class SelfHealingSystem {
public:
    bool liveReconfigureWiFi();
    bool liveReconfigureMDNS();
    bool liveReconfigureAP();
    bool recoverRTC();
    void smartRecovery();
    void verifyRelayStates(bool force = false);
    void performTargetedRecovery();
    void restartAPIfNeeded(bool forceRestart);
private:
    unsigned long lastFullHealthCheck = 0;
    unsigned long lastWiFiReconfigure = 0;
    unsigned long lastMDNSReconfigure = 0;
};

// =============================================================================
//  Forward Declarations
// =============================================================================
SelfHealingSystem healer;
void initDefaults();
void loadGPIOConfig();
void saveGPIOConfig();
void loadConfiguration();
void saveConfiguration();
void loadExtConfig();
void saveExtConfig();
void syncInternalRTC(uint64_t rawUtcEpoch, uint8_t source);
void updateScheduleCache();
void autoSaveInternalRTC();
void loadHiddenMask();
void saveHiddenMask();
void setRelayHidden(uint8_t idx, bool hidden);
void saveRTCState();
void loadRTCState();
bool loadRTCFromDS3231();
uint64_t getCurrentEpoch();
void setupWebServer();
void loadWebPassword();
void saveWebPassword(const char* pass);
bool ensureAuth();
void histTick();
void histWipe();
void handleSaveWebPassword();
void mcp1WriteReg(uint8_t reg, uint8_t val);
uint8_t mcp1ReadReg(uint8_t reg);
void mcp1SetRelay(uint8_t idx, bool level);
bool mcp1GetRelay(uint8_t idx);
void initRelayExpander();
void initSensorExpander();
uint16_t mcp3ReadAll();
void initSensorDefaults(int idx);
void loadSensorConfigs();
void saveSensorConfigs();
void initSensorDrivers();
float readSensorRaw(int idx);
float getSensorValue(int idx);
float applySensorCalibration(int idx, float raw);
static float getSourceMidpoint(uint8_t source);
void handleSensorCalibrate();
void handleGetSensors();
void handleSensorHide();
void handleSensorName();
void handleSensorCalibrate();
void loadButtonNames();
void saveButtonNames();
void initButtonNameDefaults();
void handleGetButtons();
void handleButtonHide();
void handleButtonName();
void initConditionDefaults(int relayIdx);
void loadConditions();
void saveConditions();
void handleGetConditions();
void handleSaveConditions();
void initRelayCounters();
void loadRelayCounters();
void saveRelayCounters();
float getSourceValue(uint8_t source);
bool evalConditionLine(const ConditionLine& l);
bool checkSlotConditions(int relay, int slot);
void drawConditionNotMet(uint8_t ch);
void triggerManualDisplayEvent(int changedCh);
void handleGetRelays();
void handleManualControl();
void handleResetManual();
void handleSaveRelay();
void handleRelayName();
void handleGetTime();
void handleBrowserTimeSync();
void handleGetWiFi();
void handleSaveWiFi();
void handleWiFiScanStart();
void handleWiFiScanResults();
void handleGetNTP();
void handleSaveNTP();
void handleSyncNTP();
void handleGetAP();
void handleSaveAP();
void handleGetSystem();
void handleReset();
void handleFactoryReset();
void handleHideGPIO();
void handleGetGPIOConfig();
void handleToggleActiveLow();
void handleGlobalActiveMode();
void performMemoryCleanup();
void cleanupStaleResources();
void immediateDS3231Sync();
void pauseWiFiForScan();
void setWiFiStationEnabled(bool enabled);
void initScheduleDefaults(int relayIndex);
void startNTPRequest(const char* server);
void processNTPResponse();
void updateNTPSync();
float getRTCTemperature();
void invalidateDstCache();
int32_t currentDstOffset(uint64_t utcEpoch);
uint8_t findTzByName(const char* name);

// =============================================================================
//  64-bit Conversion Helpers
// =============================================================================
inline uint64_t rtcDateTimeToUint64(DateTime dt) {
    return (uint64_t)dt.unixtime();
}
inline DateTime uint64ToRtcDateTime(uint64_t t64) {
    return DateTime((uint32_t)(t64 & 0xFFFFFFFFULL));
}

// =============================================================================
//  64-bit GMT Time Implementation
// =============================================================================
struct tm* gmtime64(uint64_t* timep) {
    static struct tm tm;
    uint64_t t = *timep;
    if (t == 0) {
        tm.tm_sec = 0;
        tm.tm_min = 0;
        tm.tm_hour = 0;
        tm.tm_mday = 1;
        tm.tm_mon = 0;
        tm.tm_year = 70;
        tm.tm_wday = 4;
        tm.tm_yday = 0;
        tm.tm_isdst = 0;
        return &tm;
    }
    uint64_t days = t / 86400ULL;
    uint64_t rem = t % 86400ULL;
    tm.tm_sec = rem % 60ULL;
    rem /= 60ULL;
    tm.tm_min = rem % 60ULL;
    tm.tm_hour = rem / 60ULL;
    uint64_t z = days + 719468ULL;
    uint64_t era = z / 146097ULL;
    uint64_t doe = z - era * 146097ULL;
    uint64_t yoe = (doe - doe / 1460ULL + doe / 36524ULL - doe / 146096ULL) / 365ULL;
    uint64_t y = yoe + era * 400ULL;
    uint64_t doy = doe - (365ULL * yoe + yoe / 4ULL - yoe / 100ULL);
    uint64_t mp = (5ULL * doy + 2ULL) / 153ULL;
    uint64_t d = doy - (153ULL * mp + 2ULL) / 5ULL + 1ULL;
    uint64_t m = mp + (mp < 10ULL ? 3ULL : -9ULL);
    y += (m <= 2ULL ? 1ULL : 0ULL);
    tm.tm_mday = (int)d;
    tm.tm_mon = (int)(m - 1);
    tm.tm_year = (int)(y - 1900ULL);
    tm.tm_wday = (int)((days + 4ULL) % 7ULL);
    {
        uint64_t isLeap = ((y % 4ULL == 0) && (y % 100ULL != 0)) || (y % 400ULL == 0);
        tm.tm_yday = (m <= 2ULL) ? (int)(doy - 306ULL)
                                 : (int)(doy + (isLeap ? 60ULL : 59ULL));
    }
    tm.tm_isdst = 0;
    return &tm;
}

// =============================================================================
//  Timezone Helpers
// =============================================================================
static uint64_t daysFromYMD(uint16_t y, uint8_t m, uint8_t d) {
    if (m <= 2) { y -= 1; m += 12; }
    uint64_t era = y / 400;
    uint64_t yoe = y - era * 400;
    uint64_t doy = (153ULL * (m - 3) + 2) / 5 + d - 1;
    uint64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

static uint8_t nthWeekdayOfMonth(uint16_t year, uint8_t mon0, uint8_t wday, uint8_t nth) {
    static const uint8_t t[] = {0,3,2,5,0,3,5,1,4,6,2,4};
    uint16_t y = year;
    if (mon0 < 2) y -= 1;
    uint8_t wday1 = (uint8_t)((y + y/4 - y/100 + y/400 + t[mon0] + 1) % 7);
    uint8_t first = (uint8_t)(((wday - wday1 + 7) % 7) + 1);
    if (nth == 0xFE) {
        static const uint8_t mdays[] = {31,28,31,30,31,30,31,31,30,31,30,31};
        uint8_t dim = mdays[mon0];
        bool leap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
        if (mon0 == 1 && leap) dim = 29;
        uint8_t d = first;
        while (d + 7 <= dim) d += 7;
        return d;
    }
    uint8_t d = first + (nth - 1) * 7;
    static const uint8_t mdays2[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    uint8_t dim2 = mdays2[mon0];
    bool leap2 = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
    if (mon0 == 1 && leap2) dim2 = 29;
    if (d > dim2) d -= 7;
    return d;
}

static int32_t computeDstOffset(uint64_t utcEpoch, uint8_t ruleId) {
    if (ruleId >= TZ_TABLE_SIZE) return 0;
    const TZRule& r = TZ_TABLE[ruleId];
    if (r.dst_offset == 0) return 0;

    uint64_t localForStd = utcEpoch + (uint64_t)(int64_t)r.std_offset;
    struct tm* p = gmtime64(&localForStd);
    if (!p) return 0;
    uint16_t year = (uint16_t)(p->tm_year + 1900);

    uint8_t startDay = (r.dst_start_nth == 0xFF)
        ? r.dst_start_mday
        : nthWeekdayOfMonth(year, r.dst_start_mon - 1, r.dst_start_wday, r.dst_start_nth);
    uint64_t startLocal = daysFromYMD(year, r.dst_start_mon, startDay) * 86400ULL
                        + (uint64_t)r.dst_start_hour * 3600ULL
                        + (uint64_t)r.dst_start_min * 60ULL;
    uint64_t startUtc = startLocal - (uint64_t)(int64_t)r.std_offset;

    uint8_t endDay = (r.dst_end_nth == 0xFF)
        ? r.dst_end_mday
        : nthWeekdayOfMonth(year, r.dst_end_mon - 1, r.dst_end_wday, r.dst_end_nth);
    uint64_t endLocal = daysFromYMD(year, r.dst_end_mon, endDay) * 86400ULL
                      + (uint64_t)r.dst_end_hour * 3600ULL
                      + (uint64_t)r.dst_end_min * 60ULL;
    uint64_t endUtc = endLocal - (uint64_t)(int64_t)r.dst_offset;

    bool inDst;
    if (startUtc < endUtc) {
        inDst = (utcEpoch >= startUtc && utcEpoch < endUtc);
    } else {
        inDst = (utcEpoch >= startUtc || utcEpoch < endUtc);
    }
    return inDst ? (r.dst_offset - r.std_offset) : 0;
}

uint8_t findTzByName(const char* name) {
    if (!name) return 0;
    for (uint8_t i = 0; i < TZ_TABLE_SIZE; i++) {
        if (strcmp(TZ_TABLE[i].name, name) == 0) return i;
    }
    return TZ_TABLE_SIZE;
}

void invalidateDstCache() {
    cachedDstValid = false;
}

int32_t currentDstOffset(uint64_t utcEpoch) {
    if (cachedDstValid && utcEpoch >= cachedDstForEpoch
        && (utcEpoch - cachedDstForEpoch) < DST_CACHE_TTL_SECONDS) {
        return cachedDstOffset;
    }
    int32_t off = 0;
    if (sysConfig.tz_auto_dst && sysConfig.tz_rule_id < TZ_TABLE_SIZE) {
        off = computeDstOffset(utcEpoch, sysConfig.tz_rule_id);
    } else {
        off = sysConfig.daylight_offset;
    }
    cachedDstOffset = off;
    cachedDstForEpoch = utcEpoch;
    cachedDstValid = true;
    return off;
}

// =============================================================================
//  Get Local Epoch
// =============================================================================
inline uint64_t getLocalEpoch(uint64_t utcEpoch) {
    int64_t offset;
    if (sysConfig.tz_auto_dst && sysConfig.tz_rule_id < TZ_TABLE_SIZE) {
        const TZRule& r = TZ_TABLE[sysConfig.tz_rule_id];
        offset = (int64_t)r.std_offset + (int64_t)currentDstOffset(utcEpoch);
    } else {
        offset = (int64_t)sysConfig.gmt_offset + (int64_t)sysConfig.daylight_offset;
    }
    if (offset > 50400) offset = 50400;
    if (offset < -50400) offset = -50400;
    return utcEpoch + (uint64_t)offset;
}

// =============================================================================
//  Get Active Low Setting For Relays
// =============================================================================
inline bool isActiveLow(uint8_t index) {
    if (index < gpioConfig.count) {
        if (extConfig.global_active_mode == 1) {
            return true;
        } else if (extConfig.global_active_mode == 2) {
            return false;
        }
        return gpioConfig.activeLow[index];
    }
    return true;
}

// =============================================================================
//  Inline Helpers
// =============================================================================
inline unsigned long getNTPInterval() {
    uint8_t h = extConfig.ntp_sync_hours;
    if (h < 1 || h > 24) h = 1;
    return (unsigned long)h * 3600000UL;
}
inline int getRelayPin(uint8_t index) {
    if (index < gpioConfig.count) {
        return gpioConfig.pins[index];
    }
    return -1;
}

// =============================================================================
//  Set Relay Output with Active Low Consideration
// =============================================================================
inline void setRelayOutput(uint8_t index, bool state) {
    int pin = getRelayPin(index);
    if (pin < 0) return;
    bool wasOn = lastRelayOutputs[index];
    bool logic = isActiveLow(index) ? !state : state;
    if (pin >= MCP1_PIN_BASE) {
        mcp1SetRelay((uint8_t)(pin - MCP1_PIN_BASE), logic);
    } else {
        digitalWrite(pin, logic);
    }
    if (!wasOn && state && relayCounters.magic == RELAY_COUNTER_MAGIC) {
        relayCounters.cycles[index]++;
        relayCounters.lastOnEpoch[index] = getCurrentEpoch();
        static unsigned long lastCounterSave = 0;
        if (timeHasElapsed(millis(), lastCounterSave, 600000UL)) {
            lastCounterSave = millis();
            saveRelayCounters();
        }
    }
}

// =============================================================================
//  Initialize Schedule Defaults
// =============================================================================
void initScheduleDefaults(int relayIndex) {
    memset(&relayConfigs[relayIndex], 0, sizeof(RelayConfig));
    for (int s = 0; s < 8; s++) {
            for (int m = 0; m < 12; m++) {
            relayConfigs[relayIndex].schedule.days[s][m] = 0;
            relayConfigs[relayIndex].schedule.monthDays[s][m] = 0;
        }
        relayConfigs[relayIndex].schedule.monthMask[s] = 0;
    }
    snprintf(relayConfigs[relayIndex].name, 16, "Relay %d", relayIndex + 1);
    relayConfigs[relayIndex].magic = RELAY_CONFIG_MAGIC;
}

// =============================================================================
//  WiFi Station Control
// =============================================================================
// Apply DHCP or static IP. Must be called BEFORE every WiFi.begin().
// Layout in extConfig.reserved:
//   [0..1] hidden mask (existing)
//   [2]    sta_use_static (0=DHCP, 1=static)
//   [3..6] IP  [7..10] gateway  [11..14] subnet  [15..18] DNS
void applyStaNetworkConfig() {
    if (extConfig.reserved[2]) {
        IPAddress ip(extConfig.reserved[3], extConfig.reserved[4],
                     extConfig.reserved[5], extConfig.reserved[6]);
        IPAddress gw(extConfig.reserved[7], extConfig.reserved[8],
                     extConfig.reserved[9], extConfig.reserved[10]);
        IPAddress sn(extConfig.reserved[11], extConfig.reserved[12],
                     extConfig.reserved[13], extConfig.reserved[14]);
        IPAddress dns(extConfig.reserved[15], extConfig.reserved[16],
                      extConfig.reserved[17], extConfig.reserved[18]);
        WiFi.config(ip, gw, sn, dns);
    } else {
        // Back to DHCP
        WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE);
    }
}

void setWiFiStationEnabled(bool enabled) {
    extConfig.sta_enabled = enabled ? 1 : 0;
    saveExtConfig();
    if (!enabled) {
        ntpUDP.stop();
        WiFi.disconnect(false, false);
        wifiConnected = false;
        wifiConnecting = false;
        wifiPausedForScan = false;
        wifiReconnectAttempts = 0;
        wifiGiveUpUntil = 0;
        if (WiFi.getMode() != WIFI_AP_STA && WiFi.getMode() != WIFI_AP) {
            WiFi.mode(WIFI_AP_STA);
        }
        ntpAsyncState = NTP_STATE_IDLE;
        ntpAsyncStage = 0;
        lastNTPSync = 0;
    } else {
        if (WiFi.getMode() != WIFI_AP_STA) {
            WiFi.mode(WIFI_AP_STA);
        }
        if (strlen(sysConfig.sta_ssid) > 0) {
            applyStaNetworkConfig();
            WiFi.begin(sysConfig.sta_ssid, sysConfig.sta_password);
            wifiConnecting = true;
            wifiConnectStart = millis();
            wifiReconnectAttempts = 0;
            wifiGiveUpUntil = 0;
        }
    }
}

// =============================================================================
//  DS3231 RTC Functions
// =============================================================================
void initRTC() {
    Wire.begin(1, 2);
    Wire.setTimeOut(50);
    if (!rtc.begin()) {
        rtcPresent = false;
        rtcTimeValid = false;
        return;
    }
    rtcPresent = true;
    rtcTimeValid = false;
    rtcFailCount = 0;
    if (rtc.lostPower()) {
        Wire.beginTransmission(0x68);
        Wire.write(0x0F);
        Wire.write(0x00);
        Wire.endTransmission();
        return;
    }
    DateTime now = rtc.now();
    if (now.year() >= 2020 && now.year() <= 2100) {
        uint64_t rtcEpoch = rtcDateTimeToUint64(now);
        if (VALID_UNIX_TIME_64(rtcEpoch)) {
            rtcTimeValid = true;
            internalEpoch = rtcEpoch;
            driftCompensation = 1.0f;
            rtcMicrosAtLastSync = micros();
            lastRTCRebase = millis();
            lastRTCDSync = millis();
            rtcInitialized = true;
            timeSource = TIME_SOURCE_RTC;
        }
    }
}

void immediateDS3231Sync() {
    if (rtcPresent && rtcInitialized && internalEpoch > 0) {
        if (rtc.begin()) {
            DateTime dt = uint64ToRtcDateTime(internalEpoch);
            rtc.adjust(dt);
            rtcTimeValid = true;
            lastRTCDSync = millis();
            rtcFailCount = 0;
        } else {
            rtcPresent = false;
            rtcTimeValid = false;
            saveRTCState();
        }
    }
}

// =============================================================================
//  DS3231 Temperature
// =============================================================================
float getRTCTemperature() {
    if (!rtcPresent) return NAN;
    unsigned long now = millis();
    if (lastRtcTempRead != 0 && (now - lastRtcTempRead) < RTC_TEMP_READ_INTERVAL) {
        return cachedRtcTemp;
    }
    lastRtcTempRead = now;
    Wire.beginTransmission(0x68);
    Wire.write(0x11);
    if (Wire.endTransmission() != 0) {
        if (rtcFailCount < 255) rtcFailCount++;
        if (rtcFailCount >= RTC_FAIL_THRESHOLD) {
            rtcPresent = false;
            rtcTimeValid = false;
        }
        return cachedRtcTemp;
    }
    if (Wire.requestFrom((uint8_t)0x68, (uint8_t)2) != 2) {
        if (rtcFailCount < 255) rtcFailCount++;
        if (rtcFailCount >= RTC_FAIL_THRESHOLD) {
            rtcPresent = false;
            rtcTimeValid = false;
        }
        return cachedRtcTemp;
    }
    rtcFailCount = 0;
    int8_t  msb = (int8_t)Wire.read();
    uint8_t lsb = Wire.read();
    cachedRtcTemp = (float)msb + ((lsb >> 6) * 0.25f);
    return cachedRtcTemp;
}

// =============================================================================
//  Enhanced RTC Functions
// =============================================================================
void performRTCReabase() {
    unsigned long currentMicros = micros();
    unsigned long currentMillis = millis();
    if (rtcInitialized && internalEpoch > 0) {
        unsigned long elapsedMicros;
        if (currentMicros >= rtcMicrosAtLastSync) {
            elapsedMicros = currentMicros - rtcMicrosAtLastSync;
        } else {
            elapsedMicros = (0xFFFFFFFF - rtcMicrosAtLastSync) + currentMicros + 1;
        }
        float driftSafe = driftCompensation;
        if (driftSafe < 0.9f) driftSafe = 0.9f;
        if (driftSafe > 1.1f) driftSafe = 1.1f;
        double elapsedSeconds = (double)elapsedMicros / 1000000.0;
        double adjustedSeconds = elapsedSeconds * (double)driftSafe;
        uint64_t secondsToAdd = (uint64_t)adjustedSeconds;
        internalEpoch += secondsToAdd;
        unsigned long committedMicros = (unsigned long)(((uint64_t)((double)secondsToAdd * 1000000.0 / (double)driftSafe)) & 0xFFFFFFFFULL);
        rtcMicrosAtLastSync = (rtcMicrosAtLastSync + committedMicros) & 0xFFFFFFFFUL;
        lastRTCRebase = currentMillis;
        return;
    }
    rtcMicrosAtLastSync = currentMicros;
    lastRTCRebase = currentMillis;
}

uint64_t getCurrentEpoch() {
    if (rtcInitialized && internalEpoch > 0) {
        unsigned long currentMicros = micros();
        unsigned long currentMillis = millis();
        if (lastRTCRebase == 0 || timeHasElapsed(currentMillis, lastRTCRebase, RTC_REBASE_INTERVAL)) {
            performRTCReabase();
            currentMicros = micros();
        }
        unsigned long elapsedMicros;
        if (currentMicros >= rtcMicrosAtLastSync) {
            elapsedMicros = currentMicros - rtcMicrosAtLastSync;
        } else {
            performRTCReabase();
            return internalEpoch;
        }
        float driftSafe = driftCompensation;
        if (driftSafe < 0.9f) driftSafe = 0.9f;
        if (driftSafe > 1.1f) driftSafe = 1.1f;
        double elapsedSeconds = (double)elapsedMicros / 1000000.0;
        double adjustedSeconds = elapsedSeconds * (double)driftSafe;
        uint64_t secondsToAdd = (uint64_t)adjustedSeconds; 
        uint64_t result = internalEpoch + secondsToAdd;
        return result;
    }
    if (rtcPresent && rtcTimeValid) {
        DateTime now = rtc.now();
        if (now.year() >= 2020 && now.year() <= 2100) {
            uint64_t rtcEpoch = rtcDateTimeToUint64(now);
            if (VALID_UNIX_TIME_64(rtcEpoch)) {
                return rtcEpoch;
            }
        }
    }
    return 0;
}

void saveRTCState() {
    performRTCReabase();
    sysConfig.last_rtc_epoch = internalEpoch;
    saveConfiguration();
}

void loadRTCState() {
    if (VALID_UNIX_TIME_64(sysConfig.last_rtc_epoch)) {
        internalEpoch            = sysConfig.last_rtc_epoch;
        driftCompensation        = 1.0f;
        rtcMicrosAtLastSync      = micros();
        lastRTCRebase            = millis();
        rtcInitialized           = true;
        timeSource               = TIME_SOURCE_RTC;
    }
}

// =============================================================================
//  Auto-Save Internal RTC
// =============================================================================
void autoSaveInternalRTC() {
    unsigned long now = millis();
    if (!rtcInitialized || internalEpoch == 0) return;
    if (rtcPresent && rtcTimeValid) return;
    if (timeHasElapsed(now, lastInternalRTCSave, INTERNAL_RTC_SAVE_INTERVAL)) {
        lastInternalRTCSave = now;
        performRTCReabase();
        sysConfig.last_rtc_epoch = internalEpoch;
        preferences.begin(NVS_NAMESPACE, false);
        preferences.putBytes("sysConfig", &sysConfig, sizeof(SystemConfig));
        preferences.end();
    }
}

// =============================================================================
//  Load RTC from DS3231
// =============================================================================
bool loadRTCFromDS3231() {
    if (rtcPresent && rtcTimeValid) {
        DateTime now = rtc.now();
        if (now.year() >= 2020 && now.year() <= 2100) {
            uint64_t rtcEpoch = rtcDateTimeToUint64(now);
            if (VALID_UNIX_TIME_64(rtcEpoch)) {
                internalEpoch = rtcEpoch;
                driftCompensation = 1.0f;
                rtcMicrosAtLastSync = micros();
                lastRTCRebase = millis();
                lastRTCDSync = millis();
                rtcInitialized = true;
                timeSource = TIME_SOURCE_RTC;
                if (sysConfig.last_rtc_epoch == 0 ||
                    (rtcEpoch > sysConfig.last_rtc_epoch
                        ? rtcEpoch - sysConfig.last_rtc_epoch > 60
                        : sysConfig.last_rtc_epoch - rtcEpoch > 60)) {
                    saveRTCState();
                }
                return true;
            }
        }
    }
    return false;
}

// =============================================================================
//  WiFi Scan Pause Function
// =============================================================================
void pauseWiFiForScan() {
    if (wifiConnecting && !wifiConnected && !wifiPausedForScan && extConfig.sta_enabled) {
        wifiPausedForScan = true;
        wifiPauseUntil = millis() + WIFI_PAUSE_DURATION;
        WiFi.disconnect(false, false);
        delay(100);
        wifiConnecting = false;
        lastScanAttempt = millis();
    }
}

// =============================================================================
//  Live Reconfiguration Functions
// =============================================================================
bool SelfHealingSystem::liveReconfigureWiFi() {
    unsigned long now = millis();
    if (!timeHasElapsed(now, lastWiFiReconfigure, 30000)) return true;
    if (!extConfig.sta_enabled) return true;
    if (strlen(sysConfig.sta_ssid) > 0) {
        if (WiFi.status() != WL_CONNECTED) {
            applyStaNetworkConfig();
            WiFi.begin(sysConfig.sta_ssid, sysConfig.sta_password);
            wifiConnecting = true;
            wifiConnectStart = now;
        } else {
            if (WiFi.SSID() != String(sysConfig.sta_ssid)) {
                applyStaNetworkConfig();
                WiFi.begin(sysConfig.sta_ssid, sysConfig.sta_password);
                wifiConnecting = true;
                wifiConnectStart = now;
            }
        }
    }
    lastWiFiReconfigure = now;
    return true;
}

bool SelfHealingSystem::liveReconfigureMDNS() {
    unsigned long now = millis();
    if (!timeHasElapsed(now, lastMDNSReconfigure, 60000)) return mdnsStarted;
    if (!mdnsStarted) {
        if (MDNS.begin(mdnsHostname)) {
            MDNS.addService("http", "tcp", 80);
            MDNS.addServiceTxt("http", "tcp", "model", "ESP32S3");
            MDNS.addServiceTxt("http", "tcp", "version", "v12");
            MDNS.addServiceTxt("http", "tcp", "channels", String(gpioConfig.count).c_str());
            MDNS.addServiceTxt("http", "tcp", "features", "monthmask,64bit,tz");
            mdnsStarted = true;
        }
    } else {
        MDNS.addService("http", "tcp", 80);
        MDNS.addServiceTxt("http", "tcp", "channels", String(gpioConfig.count).c_str());
        MDNS.addServiceTxt("http", "tcp", "features", "monthmask,64bit");
    }
    lastMDNSReconfigure = now;
    return mdnsStarted;
}

bool SelfHealingSystem::liveReconfigureAP() {
    if (WiFi.softAPIP() == IPAddress(0, 0, 0, 0)) {
        uint8_t ch = extConfig.ap_channel;
        if (ch < 1 || ch > 13) ch = 6;
        uint8_t hidden = extConfig.ap_hidden ? 1 : 0;
        bool ok;
        if (strlen(sysConfig.ap_password) > 0) {
            ok = WiFi.softAP(sysConfig.ap_ssid, sysConfig.ap_password, ch, hidden);
        } else {
            ok = WiFi.softAP(sysConfig.ap_ssid, NULL, ch, hidden);
        }
        if (ok) {
            liveReconfigureMDNS();
        }
        return ok;
    }
    return true;
}

void SelfHealingSystem::restartAPIfNeeded(bool forceRestart) {
    if (!forceRestart) return;
    WiFi.softAPdisconnect(true);
    delay(500);
    uint8_t ch = extConfig.ap_channel;
    if (ch < 1 || ch > 13) ch = 6;
    uint8_t hidden = extConfig.ap_hidden ? 1 : 0;
    if (WiFi.getMode() != WIFI_AP_STA && WiFi.getMode() != WIFI_AP) {
        WiFi.mode(WIFI_AP_STA);
    }
    bool apStarted = false;
    if (strlen(sysConfig.ap_password) > 0) {
        apStarted = WiFi.softAP(sysConfig.ap_ssid, sysConfig.ap_password, ch, hidden);
    } else {
        apStarted = WiFi.softAP(sysConfig.ap_ssid, NULL, ch, hidden);
    }
    if (!apStarted) {
        if (strlen(sysConfig.ap_password) > 0) {
            apStarted = WiFi.softAP(sysConfig.ap_ssid, sysConfig.ap_password, 6, hidden);
        } else {
            apStarted = WiFi.softAP(sysConfig.ap_ssid, NULL, 6, hidden);
        }
    }
    if (apStarted) {
        delay(100);
        dnsServer.stop();
        dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());
        if (mdnsStarted) {
            MDNS.end();
            mdnsStarted = false;
        }
        delay(50);  
        if (MDNS.begin(mdnsHostname)) {
            MDNS.addService("http", "tcp", 80);
            MDNS.addServiceTxt("http", "tcp", "model", "ESP32S3");
            MDNS.addServiceTxt("http", "tcp", "version", "v12");
            MDNS.addServiceTxt("http", "tcp", "channels", String(gpioConfig.count).c_str());
            MDNS.addServiceTxt("http", "tcp", "features", "monthmask,64bit,tz");
            mdnsStarted = true;
        } else {
            mdnsStarted = false;
        }
        lastMDNSReconfigure = millis();
    } else {
        ESP.restart();
    }
}

// =============================================================================
//  Recovery Functions
// =============================================================================
bool SelfHealingSystem::recoverRTC() {
    Wire.begin(1, 2);
    Wire.setTimeOut(50);
    if (!rtc.begin()) {
        rtcPresent = false;
        rtcTimeValid = false;
        return false;
    }
    rtcPresent = true;
    rtcFailCount = 0;
    if (rtcInitialized && internalEpoch > 0) {
        DateTime dt = uint64ToRtcDateTime(internalEpoch);
        rtc.adjust(dt);
        rtcTimeValid = true;
        lastRTCDSync = millis();
        return true;
    }
    if (rtc.lostPower()) {
        Wire.beginTransmission(0x68);
        Wire.write(0x0F);
        Wire.write(0x00);
        Wire.endTransmission();
        return false;
    }
    DateTime now = rtc.now();
    if (now.year() >= 2020 && now.year() <= 2100) {
        uint64_t rtcEpoch = rtcDateTimeToUint64(now);
        if (VALID_UNIX_TIME_64(rtcEpoch)) {
            rtcTimeValid = true;
            internalEpoch = rtcEpoch;
            driftCompensation = 1.0f;
            rtcMicrosAtLastSync = micros();
            lastRTCRebase = millis();
            rtcInitialized = true;
            timeSource = TIME_SOURCE_RTC;
            return true;
        }
    }
    return false;
}

void SelfHealingSystem::performTargetedRecovery() {
    liveReconfigureMDNS();
    delay(50);
    liveReconfigureWiFi();
    delay(50);
    liveReconfigureAP();
    delay(50);
    recoverRTC();
    verifyRelayStates(true);
    health.wifiFailures = 0;
}

void SelfHealingSystem::verifyRelayStates(bool force) {
    static unsigned long lastVerification = 0;
    unsigned long now = millis();
    if (!force && !timeHasElapsed(now, lastVerification, 30000)) return;
    lastVerification = now;
    updateScheduleCache();
    for (int i = 0; i < gpioConfig.count; i++) {
        int pin = getRelayPin(i);
        if (pin < 0) continue;
        bool expectedState;
        if (isRelayHidden(i)) {
            expectedState = false;
        } else {
            expectedState = lastRelayOutputs[i];
        }
        bool expectedLowState = isActiveLow(i) ? !expectedState : expectedState;
        bool actualState;
        if (pin >= MCP1_PIN_BASE) {
            actualState = mcp1GetRelay((uint8_t)(pin - MCP1_PIN_BASE));
        } else {
            actualState = digitalRead(pin);
        }
        if (actualState != expectedLowState) {
            // Don't override mid-transition - respect the debounce in processRelaySchedules
            if (lastRelayOutputs[i] != lastDebouncedStateGlobal[i]) continue;
            setRelayOutput(i, expectedState);
            lastRelayOutputs[i] = expectedState;
        }
    }
}

void SelfHealingSystem::smartRecovery() {
    unsigned long now = millis();
    if (!timeHasElapsed(now, health.lastRecoveryAttempt, 10000)) return;
    health.lastRecoveryAttempt = now;
    if (extConfig.sta_enabled && WiFi.status() != WL_CONNECTED && strlen(sysConfig.sta_ssid) > 0 && !wifiConnecting && !wifiPausedForScan) {
        health.wifiFailures++;
        if (health.wifiFailures >= 3) {
            applyStaNetworkConfig();
            WiFi.begin(sysConfig.sta_ssid, sysConfig.sta_password);
            wifiConnecting = true;
            wifiConnectStart = now;
            health.wifiFailures = 0;
        }
    } else if (WiFi.status() == WL_CONNECTED) {
        wifiConnected = true;
        health.wifiFailures = 0;
    }
    if (timeHasElapsed(now, lastMDNSReconfigure, 300000)) {
        if (mdnsStarted) {
            MDNS.addService("http", "tcp", 80);
            lastMDNSReconfigure = now;
        }
    }
    if (timeHasElapsed(now, lastFullHealthCheck, 1800000)) {
        lastFullHealthCheck = now;
        if (mdnsStarted) {
            MDNS.addService("http", "tcp", 80);
        }
    }
    static unsigned long lastRtcRecoveryAttempt = 0;
    if (!rtcPresent && timeHasElapsed(now, lastRtcRecoveryAttempt, 300000UL)) {
        lastRtcRecoveryAttempt = now;
        recoverRTC();
    }
    verifyRelayStates();
    liveReconfigureAP();
}

// =============================================================================
//  Memory Management
// =============================================================================
void performMemoryCleanup() {
    if (!scanInProgress) {
        WiFi.scanDelete();
    }
    for (int i = 0; i < 10; i++) {
        yield();
        delay(1);
    }
}

void cleanupStaleResources() {
    if (!scanInProgress && WiFi.scanComplete() == WIFI_SCAN_RUNNING) {
        WiFi.scanDelete();
    }
    performMemoryCleanup();
}

void checkAndCleanMemory() {
    unsigned long now = millis();
    if (timeHasElapsed(now, lastHeapCheck, 300000)) {
        lastHeapCheck = now;
        size_t freeHeap = ESP.getFreeHeap();
        if (freeHeap < 20000) {
            performMemoryCleanup();
        }
    }
    if (timeHasElapsed(now, lastMemoryCleanup, 3600000)) {
        lastMemoryCleanup = now;
        performMemoryCleanup();
    }
}



// =============================================================================
//  GPIO CONFIGURATION FUNCTIONS
// =============================================================================
void loadGPIOConfig() {
    preferences.begin(NVS_NAMESPACE, true);
    size_t len = preferences.getBytes("gpioConfig", &gpioConfig, sizeof(GPIOPinConfig));
    preferences.end();
    bool valid = (len == sizeof(GPIOPinConfig)) &&
                 (gpioConfig.magic == GPIO_CONFIG_MAGIC) &&
                 (gpioConfig.count > 0) &&
                 (gpioConfig.count <= MAX_RELAYS);
    if (valid) {
        // change gpio
        static const uint8_t SAFE_PINS[] = {100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115};
        for (uint8_t i = 0; i < gpioConfig.count; i++) {
            bool allowed = false;
            for (uint8_t sp : SAFE_PINS) {
                if (sp == gpioConfig.pins[i]) { allowed = true; break; }
            }
            if (!allowed) { valid = false; break; }
            for (uint8_t j = i + 1; j < gpioConfig.count; j++) {
                if (gpioConfig.pins[i] == gpioConfig.pins[j]) { valid = false; break; }
            }
            if (!valid) break;
        }
    }
    if (!valid) {
        gpioConfig.count = 16;
        gpioConfig.magic = GPIO_CONFIG_MAGIC;
        memcpy(gpioConfig.pins, DEFAULT_RELAY_PINS, sizeof(DEFAULT_RELAY_PINS));
        for (int i = 0; i < MAX_RELAYS; i++) {
            gpioConfig.activeLow[i] = true;
        }
        saveGPIOConfig();
    }
}

void saveGPIOConfig() {
    preferences.begin(NVS_NAMESPACE, false);
    preferences.putBytes("gpioConfig", &gpioConfig, sizeof(GPIOPinConfig));
    preferences.end();
}

// =============================================================================
//  NTP FUNCTIONS
// =============================================================================
void syncInternalRTC(uint64_t rawUtcEpoch, uint8_t source) {
    if (!VALID_UNIX_TIME_64(rawUtcEpoch)) return;
    unsigned long nowMicros = micros();
    unsigned long nowMillis = millis();
    internalEpoch = rawUtcEpoch;
    rtcMicrosAtLastSync = nowMicros;
    lastRTCRebase = nowMillis;
    rtcInitialized = true;
    if (source == TIME_SOURCE_BROWSER) {
        lastBrowserSync = nowMillis;
        timeSource = TIME_SOURCE_BROWSER;
    } else {
        lastNTPSync = nowMillis;
        timeSource = TIME_SOURCE_NTP;
        lastBrowserSync = 0;
    }
    ntpFailCount = 0;
    if (rtcPresent) {
        immediateDS3231Sync();
    } else {
        saveRTCState();
    }
    updateScheduleCache();
}

// =============================================================================
//  ASYNC NTP CLIENT FUNCTIONS
// =============================================================================
void startNTPRequest(const char* server) {
    memset(ntpPacketBuffer, 0, NTP_PACKET_SIZE);
    ntpPacketBuffer[0] = 0b11100011;
    ntpPacketBuffer[1] = 0;
    ntpPacketBuffer[2] = 6;
    ntpPacketBuffer[3] = 0xEC;
    uint64_t now = getCurrentEpoch();
    uint64_t ntpNow = now + NTP_EPOCH_OFFSET;
    uint32_t secs = (uint32_t)(ntpNow & 0xFFFFFFFF);
    ntpPacketBuffer[40] = (secs >> 24) & 0xFF;
    ntpPacketBuffer[41] = (secs >> 16) & 0xFF;
    ntpPacketBuffer[42] = (secs >> 8) & 0xFF;
    ntpPacketBuffer[43] = secs & 0xFF;
    ntpPacketBuffer[44] = 0;
    ntpPacketBuffer[45] = 0;
    ntpPacketBuffer[46] = 0;
    ntpPacketBuffer[47] = 0;
    if (!ntpUDP.begin(2390)) {
        ntpAsyncStage = 3;
        ntpAsyncPhaseStart = millis();
        return;
    }
    ntpUDP.beginPacket(server, NTP_PORT);
    ntpUDP.write(ntpPacketBuffer, NTP_PACKET_SIZE);
    ntpUDP.endPacket();
    ntpAsyncPhaseStart = millis();
    ntpReceived = false;
    ntpAsyncStage = 1;
}

void processNTPResponse() {
    if (ntpAsyncStage != 1) return;
    int packetSize = ntpUDP.parsePacket();
    if (packetSize >= NTP_PACKET_SIZE) {
        if (ntpUDP.remotePort() != NTP_PORT) {
            uint8_t discard[128];
            while (ntpUDP.available() > 0) {
                ntpUDP.read(discard, sizeof(discard));
            }
            return;
        }
        ntpUDP.read(ntpPacketBuffer, NTP_PACKET_SIZE);
        uint8_t mode = ntpPacketBuffer[0] & 0x07;
        uint8_t li = (ntpPacketBuffer[0] >> 6) & 0x03;
        if (mode == 4 && li != 3) {
            uint32_t secs = ((uint32_t)ntpPacketBuffer[40] << 24) |
                           ((uint32_t)ntpPacketBuffer[41] << 16) |
                           ((uint32_t)ntpPacketBuffer[42] << 8) |
                           (uint32_t)ntpPacketBuffer[43];
            uint64_t ntpSecs64 = (uint64_t)secs;
            uint64_t currentEpoch = getCurrentEpoch();
            if (currentEpoch >= 1577836800ULL) {
                uint64_t currentNtp = currentEpoch + NTP_EPOCH_OFFSET;
                uint64_t eraBase = currentNtp & ~0xFFFFFFFFULL;
                uint64_t candidate     = eraBase | (uint64_t)secs;
                uint64_t candidateNext = candidate + 0x100000000ULL;
                uint64_t candidatePrev = (eraBase >= 0x100000000ULL) ? (candidate - 0x100000000ULL) : candidate;
                uint64_t candidates[3] = { candidatePrev, candidate, candidateNext };
                uint64_t bestNtp = 0;
                uint64_t bestDiff = UINT64_MAX;
                for (int ci = 0; ci < 3; ci++) {
                    uint64_t candNtp = candidates[ci];
                    uint64_t candUnix = candNtp - NTP_EPOCH_OFFSET;
                    if (candNtp < NTP_EPOCH_OFFSET) continue;
                    if (!VALID_UNIX_TIME_64(candUnix)) continue;
                    uint64_t d = (candNtp > currentNtp) ? (candNtp - currentNtp) : (currentNtp - candNtp);
                    if (d < bestDiff) {
                        bestDiff = d;
                        bestNtp = candNtp;
                    }
                }
                if (bestDiff != UINT64_MAX) {
                    bool localTimeTrusted = (timeSource == TIME_SOURCE_NTP) ||
                                            (timeSource == TIME_SOURCE_BROWSER) ||
                                            (rtcPresent && rtcTimeValid);
                    if (localTimeTrusted && bestDiff > 31536000ULL) {
                        ntpUDP.stop();
                        ntpAsyncStage = 3;
                        return;
                    }
                    ntpSecs64 = bestNtp;
                } else {
                    uint64_t unixEra0 = ntpSecs64 - NTP_EPOCH_OFFSET;
                    uint64_t unixEra1 = unixEra0 + 0x100000000ULL;
                    if (!VALID_UNIX_TIME_64(unixEra0) &&
                        (VALID_UNIX_TIME_64(unixEra1) || secs < 0x70000000UL)) {
                        ntpSecs64 += 0x100000000ULL;
                    }
                }
            } else {
                uint64_t unixEra0 = ntpSecs64 - NTP_EPOCH_OFFSET;
                uint64_t unixEra1 = unixEra0 + 0x100000000ULL;
                if (!VALID_UNIX_TIME_64(unixEra0) &&
                    (VALID_UNIX_TIME_64(unixEra1) || secs < 0x70000000UL)) {
                    ntpSecs64 += 0x100000000ULL;
                }
            }
            uint64_t unixEpoch = ntpSecs64 - NTP_EPOCH_OFFSET;
            if (VALID_UNIX_TIME_64(unixEpoch)) {
                ntpResult = unixEpoch;
                ntpReceived = true;
                ntpAsyncStage = 2;
                return;
            }
        }
    }
    if (timeHasElapsed(millis(), ntpAsyncPhaseStart, NTP_TIMEOUT)) {
        ntpUDP.stop();
        ntpAsyncStage = 3;
    }
}

void updateNTPSync() {
    switch (ntpAsyncStage) {
        case 0:
            if (ntpRetryCount == 0 && strlen(sysConfig.ntp_server) > 0) {
                startNTPRequest(sysConfig.ntp_server);
            } else if (ntpRetryCount <= NUM_NTP_SERVERS) {
                uint8_t idx = (ntpRetryCount == 0) ? 0 : (ntpRetryCount - 1);
                if (idx < NUM_NTP_SERVERS) {
                    startNTPRequest(NTP_SERVERS[idx]);
                }
            } else {
                ntpFailCount++;
                ntpRetryCount = 0;
                ntpAsyncStage = 0;
                ntpAsyncState = NTP_STATE_IDLE;
            }
            break;
        case 1:
            processNTPResponse();
            break;
        case 2:
            ntpUDP.stop();
            if (ntpReceived) {
                syncInternalRTC(ntpResult, TIME_SOURCE_NTP);
                ntpFailCount = 0;
            }
            ntpRetryCount = 0;
            ntpAsyncStage = 0;
            ntpAsyncState = NTP_STATE_IDLE;
            break;
        case 3:
            ntpUDP.stop();
            ntpRetryCount++;
            ntpAsyncStage = 0;
            break;
    }
}

// =============================================================================
//  NTP SYNC INITIATION
// =============================================================================
void tryNTPSync() {
    if (!wifiConnected || !extConfig.sta_enabled) {
        ntpAsyncState = NTP_STATE_IDLE;
        ntpAsyncStage = 0;
        return;
    }
    if (ntpAsyncStage != 0 || ntpAsyncState == NTP_STATE_CONNECTING) {
        return;
    }
    unsigned long now = millis();
    if (lastNTPAttempt != 0 && !timeHasElapsed(now, lastNTPAttempt, NTP_RETRY_INTERVAL)) {
        return;
    }
    lastNTPAttempt = now;
    ntpRetryCount = 0;
    ntpAsyncStage = 0;
    ntpAsyncState = NTP_STATE_CONNECTING;
}

// =============================================================================
//  BROWSER TIME SYNC
// =============================================================================
void handleBrowserTimeSync() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<256> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    uint64_t browserUtcEpoch = doc["utc_epoch"].as<uint64_t>();
    if (!VALID_UNIX_TIME_64(browserUtcEpoch)) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"Invalid epoch time. Expected between 2020-01-01 and 2100-01-01.\"}");
        return;
    }
    uint64_t currentEpoch = getCurrentEpoch();
    bool trustCurrentTime = false;
    unsigned long nowMs = millis();
    if (timeSource == TIME_SOURCE_NTP && lastNTPSync > 0 &&
        !timeHasElapsed(nowMs, lastNTPSync, 86400000UL)) {
        trustCurrentTime = true;
    }
    if (timeSource == TIME_SOURCE_RTC && rtcPresent && rtcTimeValid &&
        lastRTCDSync > 0 &&
        !timeHasElapsed(nowMs, lastRTCDSync, 86400000UL)) {
        trustCurrentTime = true;
    }
    if (timeSource == TIME_SOURCE_BROWSER && lastBrowserSync > 0 &&
        !timeHasElapsed(nowMs, lastBrowserSync, 86400000UL)) {
        trustCurrentTime = true;
    }
    bool havePriorAuthority = (rtcPresent && rtcTimeValid) ||
                              (rtcInitialized && internalEpoch > 0);
    if ((trustCurrentTime || havePriorAuthority) &&
        currentEpoch >= MIN_UNIX_TIME_64) {
        uint64_t diff = (browserUtcEpoch > currentEpoch)
            ? (browserUtcEpoch - currentEpoch)
            : (currentEpoch - browserUtcEpoch);
        if (diff > 31536000ULL) {
            server.send(400, "application/json",
                "{\"success\":false,\"error\":\"Epoch differs too much from current time\"}");
            return;
        }
    }
    syncInternalRTC(browserUtcEpoch, TIME_SOURCE_BROWSER);
    if (ntpAsyncStage == 0 && ntpAsyncState != NTP_STATE_CONNECTING) {
        lastNTPSync = 0;
    }
    if (rtcPresent && rtcInitialized && internalEpoch > 0) {
        if (rtc.begin()) {
            DateTime dt = uint64ToRtcDateTime(internalEpoch);
            rtc.adjust(dt);
            rtcTimeValid = true;
            lastRTCDSync = millis();
        } else {
            rtcPresent = false;
            rtcTimeValid = false;
            saveRTCState();
        }
    } else {
        saveRTCState();
    }
    updateScheduleCache();
    uint64_t localEpoch = getLocalEpoch(browserUtcEpoch);
    struct tm* ti = gmtime64(&localEpoch);
    char timeStr[12];
    char dateStr[16];
    char weekdayStr[20] = "";
    if (ti) {
        snprintf(timeStr, sizeof(timeStr), "%02d:%02d:%02d",
                 ti->tm_hour, ti->tm_min, ti->tm_sec);
        snprintf(dateStr, sizeof(dateStr), "%02d.%02d.%04d",
                 ti->tm_mday, ti->tm_mon + 1, ti->tm_year + 1900);
        strncpy(weekdayStr, trWday(ti->tm_wday), sizeof(weekdayStr) - 1);
        weekdayStr[sizeof(weekdayStr) - 1] = '\0';
    } else {
        strcpy(timeStr, "--:--:--");
        strcpy(dateStr, "--.--.----");
    }
    String resp;
    DynamicJsonDocument respDoc(512);
    respDoc["success"] = true;
    {
        char ebuf[24];
        snprintf(ebuf, sizeof(ebuf), "%llu", (unsigned long long)browserUtcEpoch);
        respDoc["utc_epoch"] = ebuf;
    }
    respDoc["local_time"] = timeStr;
    respDoc["local_date"] = dateStr;
    respDoc["weekday"] = weekdayStr;
    respDoc["gmt_offset"] = sysConfig.gmt_offset;
    respDoc["time_source"] = "browser";
    respDoc["rtc_present"] = rtcPresent;
    respDoc["rtc_synced"] = rtcPresent && rtcTimeValid;
    respDoc["drift"] = 1.0f;
    serializeJson(respDoc, resp);
    server.send(200, "application/json", resp);
}

// =============================================================================
//  WIFI FUNCTIONS
// =============================================================================
void beginWiFiConnect() {
    if (!extConfig.sta_enabled) return;
    if (strlen(sysConfig.sta_ssid) == 0) return;
    if (wifiGiveUpUntil != 0 && !isTimeReached(millis(), wifiGiveUpUntil)) return;
    if (wifiConnecting) return;
    if (wifiPausedForScan) return;
    WiFi.disconnect(false, false);
    delay(100);
    wifiReconnectAttempts++;
    if (WiFi.getMode() != WIFI_AP_STA) {
        WiFi.mode(WIFI_AP_STA);
    }
    applyStaNetworkConfig();
    WiFi.begin(sysConfig.sta_ssid, sysConfig.sta_password);
    wifiConnecting = true;
    wifiConnectStart = millis();
}

// =============================================================================
//  SINGLE SCHEDULE ACTIVE CHECK
// =============================================================================
inline bool isSingleScheduleSlotActive(uint64_t epoch,
                                       int currentWeekday, int currentMonthDay, int currentMonth, int currentSeconds,
                                       const TimerSchedule& sched, int slot) {
        if (!sched.enabled[slot]) return false;
    uint16_t monthMask = sched.monthMask[slot];
    int start = sched.startHour[slot] * 3600 + sched.startMinute[slot] * 60 + sched.startSecond[slot];
    int stop  = sched.stopHour[slot]  * 3600 + sched.stopMinute[slot]  * 60 + sched.stopSecond[slot];
    int cur = currentSeconds;

    // dayOk: weekday OR fixed date, for the month being checked
    auto dayOkFor = [&](int mon, int mday, int wday) -> bool {
        if (mon < 0 || mon > 11) return false;
        uint8_t dayMaskM = sched.days[slot][mon];
        uint32_t monthDayMaskM = sched.monthDays[slot][mon];
        if (dayMaskM & (1 << wday)) return true;
        if (mday >= 1 && mday <= 31 && (monthDayMaskM & (1UL << (mday - 1)))) return true;
        return false;
    };

    const bool allDay = sched.monthMask[slot] & 0x8000;   // spare bit stores "All day"
    if (!allDay && start == stop) return false;           // no times set: off
    if (allDay) {
        // special case: start==stop → treat as "day match only" (same as before)
        if (!(monthMask & (1 << currentMonth))) return false;
        return dayOkFor(currentMonth, currentMonthDay, currentWeekday);
    } else if (start < stop) {
        // same calendar day window
        if (!(monthMask & (1 << currentMonth))) return false;
        if (!dayOkFor(currentMonth, currentMonthDay, currentWeekday)) return false;
        if (cur >= start && cur < stop) return true;
        return false;
    } else {
        // overnight window (e.g. 22:00 → 06:00)
        if (cur >= start) {
            if (!(monthMask & (1 << currentMonth))) return false;
            return dayOkFor(currentMonth, currentMonthDay, currentWeekday);
        } else if (cur < stop) {
            uint64_t prevUtcEpoch = epoch - 86400ULL;
            uint64_t checkLocalEpoch = getLocalEpoch(prevUtcEpoch);
            struct tm* checkDate = gmtime64(&checkLocalEpoch);
            if (!checkDate) return false;
            if (!(monthMask & (1 << checkDate->tm_mon))) return false;
            return dayOkFor(checkDate->tm_mon, checkDate->tm_mday, checkDate->tm_wday);
        } else {
            return false;
        }
    }
}

// =============================================================================
//  SCHEDULE CACHE
// =============================================================================
void updateScheduleCache() {
    uint64_t epoch = getCurrentEpoch();
    if (epoch < MIN_UNIX_TIME_64) return;
    uint64_t localEpoch = getLocalEpoch(epoch);
    struct tm* ti = gmtime64(&localEpoch);
    if (!ti) return;
    int currentWeekday = ti->tm_wday;
    int currentMonthDay = ti->tm_mday;
    int currentMonth = ti->tm_mon;
    int currentSeconds = ti->tm_hour * 3600 + ti->tm_min * 60 + ti->tm_sec;
    int cur = currentSeconds;
    mcp3CachedRaw = mcp3ReadAll();
    unsigned long now = millis();
    for (int i = 0; i < gpioConfig.count; i++) {
        bool wasActive  = scheduleActiveCache[i];
        bool wasCondMet = scheduleConditionMet[i];
        scheduleActiveCache[i] = false;
        scheduleConditionMet[i] = false;
        if (isRelayHidden(i)) { timerStartTime[i] = 0; continue; }
        if (relayConfigs[i].manualOverride) { timerStartTime[i] = 0; continue; }
        bool hasActive = false;
        bool condPass  = true;
        uint8_t slotMask = 0;
        for (int s = 0; s < 8; s++) {
            if (isSingleScheduleSlotActive(epoch, currentWeekday, currentMonthDay, currentMonth, cur,
                                           relayConfigs[i].schedule, s)) {
                hasActive = true;
                slotMask |= (1 << s);
                if (!checkSlotConditions(i, s)) condPass = false;
            }
        }
        scheduleActiveCache[i] = hasActive;
        scheduleConditionMet[i] = hasActive && condPass;
        if (!hasActive) timerStartTime[i] = 0;

        activeSlotMask[i] = slotMask;

        // Event triggers
        if (!wasActive && hasActive) {
            if (condPass) triggerDisplayEvent(SCREEN_COUNTDOWN, i);
            else          triggerDisplayEvent(SCREEN_COND_FAIL, i);
        } else if (wasActive && !hasActive) {
            triggerDisplayEvent(SCREEN_COUNTDOWN, i);
        } else if (hasActive && wasCondMet && !condPass) {
            triggerDisplayEvent(SCREEN_COND_FAIL, i);
        }
    }
    lastScheduleCacheUpdate = millis();
}

// =============================================================================
//  SCHEDULE ENGINE
// =============================================================================
void processRelaySchedules() {
    unsigned long now = millis();
    if (timeHasElapsed(now, lastScheduleCacheUpdate, SCHEDULE_CACHE_INTERVAL)) {
        updateScheduleCache();
    }
    uint64_t epoch = getCurrentEpoch();
    if (epoch < MIN_UNIX_TIME_64) return;
    uint64_t localEpoch = getLocalEpoch(epoch);
    struct tm* ti = gmtime64(&localEpoch);
    if (!ti) return;
    int currentWeekday = ti->tm_wday;
    int currentMonthDay = ti->tm_mday;
    int currentMonth = ti->tm_mon;
    int currentSeconds = ti->tm_hour * 3600 + ti->tm_min * 60 + ti->tm_sec;
    int cur = currentSeconds;
    for (int i = 0; i < gpioConfig.count; i++) {
        if (isRelayHidden(i)) continue;
        if (buttonOverrideOn[i] || buttonForceOff[i]) {
            bool out = durationGate(i, buttonOverrideOn[i], 0, 2);
            if (lastRelayOutputs[i] != out) {
                setRelayOutput(i, out);
                lastRelayOutputs[i] = out;
            }
            continue;
        }
        if (relayConfigs[i].manualOverride) {
            bool targetState = relayConfigs[i].manualState;
            bool out = durationGate(i, targetState, 0, 1);
            if (lastRelayOutputs[i] != out) {
                setRelayOutput(i, out);
                lastRelayOutputs[i] = out;
            }
            lastDebouncedStateGlobal[i] = targetState;
            continue;
        }
        bool shouldBeOn = scheduleActiveCache[i] && scheduleConditionMet[i];
        // Desired state changed → restart stability timer (do not drive yet)
        if (shouldBeOn != lastDebouncedStateGlobal[i]) {
            lastDebouncedStateGlobal[i] = shouldBeOn;
            lastStateChangeGlobal[i] = now;
        }
        // Apply only after desired state has been stable long enough
        // Signal must be stable (ON 750 ms, OFF 200 ms), then Duration decides
        unsigned long need = lastDebouncedStateGlobal[i] ? 750UL : 200UL;
        if (timeHasElapsed(now, lastStateChangeGlobal[i], need)) {
            bool out = durationGate(i, lastDebouncedStateGlobal[i], activeSlotMask[i]);
            if (out != lastRelayOutputs[i]) {
                setRelayOutput(i, out);
                lastRelayOutputs[i] = out;
            }
        }
    }
}

// =============================================================================
//  mDNS FUNCTIONS
// =============================================================================
void startMDNS() {
    if (mdnsStarted) return;
    preferences.begin(NVS_NAMESPACE, true);
    String persisted = preferences.getString("mdns_host", "");
    preferences.end();
    if (persisted.length() > 0 && persisted.length() < 32) {
        strncpy(mdnsHostname, persisted.c_str(), 31);
        mdnsHostname[31] = '\0';
    }
    String hostname = String(mdnsHostname);
    if (hostname.length() == 0 || hostname == MDNS_HOSTNAME_DEFAULT) {
        hostname = String(sysConfig.ap_ssid);
        hostname.toLowerCase();
        hostname.replace(" ", "-");
        hostname.replace("_", "-");
        String clean;
        for (char c : hostname) {
            unsigned char uc = (unsigned char)c;
            if (isalnum(uc) || uc == '-') clean += c;
        }
        if (clean.length() > 0) {
            hostname = clean;
        } else {
            hostname = MDNS_HOSTNAME_DEFAULT;
        }
        if (hostname.length() > 31) hostname = hostname.substring(0, 31);
        strcpy(mdnsHostname, hostname.c_str());
    }
    if (MDNS.begin(mdnsHostname)) {
        MDNS.addService("http", "tcp", 80);
        MDNS.addServiceTxt("http", "tcp", "model", "ESP32S3");
        MDNS.addServiceTxt("http", "tcp", "version", "v12");
        MDNS.addServiceTxt("http", "tcp", "channels", String(gpioConfig.count).c_str());
        MDNS.addServiceTxt("http", "tcp", "features", "monthmask,64bit,tz");
        mdnsStarted = true;
    } else {
        mdnsStarted = false;
    }
}
String getMDNSHostname() {
    return String(mdnsHostname);
}

// =============================================================================
//  SERIAL MONITOR
// =============================================================================
void printPinStatus() {
    static unsigned long lastPrint = 0;
    if (!timeHasElapsed(millis(), lastPrint, 5000)) return;
    lastPrint = millis();

    Serial.println("=== Pin Status ===");
    for (int i = 0; i < gpioConfig.count; i++) {
        int pin = getRelayPin(i);
        int state;
        char pinStr[20];
        if (pin >= MCP1_PIN_BASE) {
            int idx = pin - MCP1_PIN_BASE;
            state = mcp1GetRelay((uint8_t)idx) ? 1 : 0;
            snprintf(pinStr, sizeof(pinStr), "MCP1 %c%d", (idx < 8) ? 'A' : 'B', idx & 7);
        } else {
            state = digitalRead(pin);
            snprintf(pinStr, sizeof(pinStr), "GPIO %d", pin);
        }
        bool activeLow = isActiveLow(i);
        Serial.printf("Relay %d: %s | logic=%s | pin=%d | activeLow=%s\n",
            i + 1, pinStr,
            lastRelayOutputs[i] ? "ON" : "OFF",
            state,
            activeLow ? "Y" : "N");
    }
    Serial.printf("Count=%d | WiFi=%s | NTP=%s | timeSource=%d | RSSI=%d\n",
        gpioConfig.count,
        wifiConnected ? "connected" : "disconnected",
        extConfig.sta_enabled ? "enabled" : "disabled",
        timeSource,
        WiFi.RSSI());
    Serial.printf("AP=%s | STA=%s\n",
        WiFi.softAPIP().toString().c_str(),
        WiFi.localIP().toString().c_str());
}

// =============================================================================
//  MCP2 BUTTONS (direct Wire)
// =============================================================================
void mcp2WriteReg(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(MCP2_I2C_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

uint8_t mcp2ReadReg(uint8_t reg) {
    Wire.beginTransmission(MCP2_I2C_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission() != 0) return 0xFF;
    if (Wire.requestFrom((uint8_t)MCP2_I2C_ADDR, (uint8_t)1) != 1) return 0xFF;
    return Wire.read();
}

// =============================================================================
//  MCP1 RELAY EXPANDER (0x21)
// =============================================================================
void mcp1WriteReg(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(MCP1_I2C_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

uint8_t mcp1ReadReg(uint8_t reg) {
    Wire.beginTransmission(MCP1_I2C_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission() != 0) return 0xFF;
    if (Wire.requestFrom((uint8_t)MCP1_I2C_ADDR, (uint8_t)1) != 1) return 0xFF;
    return Wire.read();
}

void mcp1SetRelay(uint8_t idx, bool level) {
    if (!mcp1Present || idx >= 16) return;
    uint8_t reg = (idx < 8) ? MCP_REG_GPIOA : MCP_REG_GPIOB;
    uint8_t bit = idx & 7;
    uint8_t cur = mcp1ReadReg(reg);
    if (level) cur |= (1 << bit); else cur &= ~(1 << bit);
    mcp1WriteReg(reg, cur);
}

bool mcp1GetRelay(uint8_t idx) {
    if (!mcp1Present || idx >= 16) return false;
    uint8_t reg = (idx < 8) ? MCP_REG_GPIOA : MCP_REG_GPIOB;
    uint8_t bit = idx & 7;
    uint8_t val = mcp1ReadReg(reg);
    return (val & (1 << bit)) != 0;
}

// =============================================================================
//  MCP3 SENSOR EXPANDER (0x22)
// =============================================================================
void mcp3WriteReg(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(MCP3_I2C_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

uint8_t mcp3ReadReg(uint8_t reg) {
    Wire.beginTransmission(MCP3_I2C_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission() != 0) return 0xFF;
    if (Wire.requestFrom((uint8_t)MCP3_I2C_ADDR, (uint8_t)1) != 1) return 0xFF;
    return Wire.read();
}

uint16_t mcp3ReadAll() {
    if (!mcp3Present) return 0xFFFF;
    uint8_t rawA = mcp3ReadReg(MCP_REG_GPIOA);
    uint8_t rawB = mcp3ReadReg(MCP_REG_GPIOB);
    return (uint16_t)rawA | ((uint16_t)rawB << 8);
}

void initSensorExpander() {
    Wire.beginTransmission(MCP3_I2C_ADDR);
    if (Wire.endTransmission() != 0) {
        mcp3Present = false;
        Serial.println("MCP3 (sensors) not found on I2C at 0x22");
        return;
    }
    mcp3Present = true;
    mcp3WriteReg(MCP_REG_IODIRA, 0xFF);
    mcp3WriteReg(MCP_REG_IODIRB, 0xFF);
    mcp3WriteReg(MCP_REG_GPPUA, 0xFF);
    mcp3WriteReg(MCP_REG_GPPUB, 0xFF);
    Serial.println("MCP3 OK - 16 digital sensor inputs (A0-7 = S1-8, B0-7 = S9-16)");
}

void initRelayExpander() {
    Wire.beginTransmission(MCP1_I2C_ADDR);
    if (Wire.endTransmission() != 0) {
        mcp1Present = false;
        Serial.println("MCP1 (relays) not found on I2C at 0x21");
        return;
    }
    mcp1Present = true;

    // Compute the FINAL desired state per relay from loaded config:
    //   - manualOverride=true  → manualState (saved from before reboot)
    //   - manualOverride=false → false (auto relays start OFF until schedule runs)
    // Then translate to the correct physical level via isActiveLow().
    uint8_t portA = 0, portB = 0;
    for (int i = 0; i < gpioConfig.count; i++) {
        int pin = getRelayPin(i);
        if (pin < MCP1_PIN_BASE) continue;   // real GPIO handled by relay init loop
        uint8_t idx = pin - MCP1_PIN_BASE;
        bool state = relayConfigs[i].manualOverride ? relayConfigs[i].manualState : false;
        bool logic = isActiveLow(i) ? !state : state;   // HIGH for active-low OFF, LOW for active-high OFF
        if (idx < 8) { if (logic) portA |= (1 << idx); }
        else         { if (logic) portB |= (1 << (idx - 8)); }
    }

    // Write target state BEFORE enabling outputs (pins are still inputs during this write)
    mcp1WriteReg(MCP_REG_GPIOA, portA);
    mcp1WriteReg(MCP_REG_GPIOB, portB);
    // Now make pins outputs — they drive directly to the correct state, no flicker
    mcp1WriteReg(MCP_REG_IODIRA, 0x00);
    mcp1WriteReg(MCP_REG_IODIRB, 0x00);

    Serial.println("MCP1 OK - 16 relay outputs (initial state from config)");
}

void initButtons() {
    Wire.beginTransmission(MCP2_I2C_ADDR);
    if (Wire.endTransmission() != 0) {
        mcp2Present = false;
        Serial.println("MCP2 not found on I2C");
        return;
    }
    mcp2Present = true;
    mcp2WriteReg(MCP_REG_IODIRA, 0xFF);   // port A all inputs (buttons 9-16)
    mcp2WriteReg(MCP_REG_GPPUA,  0xFF);
    mcp2WriteReg(MCP_REG_IODIRB, 0xFF);   // port B all inputs (buttons 1-8)
    mcp2WriteReg(MCP_REG_GPPUB,  0xFF);
    Serial.println("MCP2 OK - 16 buttons (PA0-7 = Btns 1-8, PB0-7 = Btns 9-16)");
}

void loadHiddenMask() {
    relayHiddenMask = (uint16_t)extConfig.reserved[0] | ((uint16_t)extConfig.reserved[1] << 8);
}

void saveHiddenMask() {
    extConfig.reserved[0] = relayHiddenMask & 0xFF;
    extConfig.reserved[1] = (relayHiddenMask >> 8) & 0xFF;
    saveExtConfig();
}

void setRelayHidden(uint8_t idx, bool hidden) {
    if (idx >= MAX_RELAYS) return;
    if (hidden) {
        relayHiddenMask |= (1 << idx);
        relayConfigs[idx].manualOverride = false;
        buttonOverrideOn[idx] = false;
        buttonForceOff[idx]   = false;
        setRelayOutput(idx, false);
        lastRelayOutputs[idx] = false;
        lastDebouncedStateGlobal[idx] = false;
    } else {
        relayHiddenMask &= ~(1 << idx);
    }
    saveHiddenMask();
}

void triggerManualDisplayEvent(int changedCh) {
    if (!lastRelayOutputs[changedCh]) {
        triggerDisplayEvent(SCREEN_BIG_OFF, changedCh);
        return;
    }
    uint8_t cnt = 0;
    for (int i = 0; i < gpioConfig.count; i++) {
        if ((relayConfigs[i].manualOverride && relayConfigs[i].manualState) || buttonOverrideOn[i]) {
            cnt++;
        }
    }
    if (cnt <= 1) triggerDisplayEvent(SCREEN_BIG_ON, changedCh);
    else          triggerDisplayEvent(SCREEN_LIST, 0);
}

void toggleRelayByButton(uint8_t index) {
    if (isRelayHidden(index)) {
        Serial.printf("Button %d -> Relay %d is hidden - ignored\n", index + 1, index + 1);
        return;
    }
    if (index >= gpioConfig.count) {
        const char* port = (index < 8) ? "PA" : "PB";
        int bit = index & 7;
        Serial.printf("%s%d pressed, but no relay %d configured\n", port, bit, index + 1);
        return;
    }

    // Refresh timer state first (may end a button mode at a timer start/stop)
    updateScheduleCache();

    bool newState;
    const char* modeStr;

    if (buttonOverrideOn[index] || buttonForceOff[index]) {
        // Second press: back to the mode selected on the web page (Auto or Manual)
        buttonOverrideOn[index] = false;
        buttonForceOff[index]   = false;
        if (relayConfigs[index].manualOverride) {
            newState = relayConfigs[index].manualState;
            modeStr = newState ? "MANUAL ON" : "MANUAL OFF";
        } else {
            newState = scheduleActiveCache[index] && scheduleConditionMet[index];
            modeStr = newState ? "AUTO ON" : "AUTO OFF";
        }
    } else if (lastRelayOutputs[index]) {
        buttonForceOff[index] = true;
        newState = false;
        modeStr = "BUTTON OFF";
    } else {
        buttonOverrideOn[index] = true;
        newState = true;
        modeStr = "BUTTON ON";
    }

    setRelayOutput(index, newState);
    lastRelayOutputs[index] = newState;
    lastDebouncedStateGlobal[index] = newState;
    lastStateChangeGlobal[index] = millis();
    triggerDisplayEvent(newState ? SCREEN_BIG_ON : SCREEN_BIG_OFF, index);
    drawnScreen = 255;
    Serial.printf("Button %d (%s) -> Relay %d %s [%s]\n",
                  index + 1, buttonNameStore.names[index], index + 1,
                  newState ? "ON" : "OFF", modeStr);
}

// =============================================================================
//  BUTTON ACTIONS + START SCREEN
// =============================================================================
// actions: 0 push on/off, 1 ON while pressed, 2 ON for x s, 3 pulsing, 4 OFF, 5 nothing
struct BtnCfg { uint8_t r, sa, la, ss, sl; uint32_t lt, onS, pOn, pOff; };
static BtnCfg btnCfg[16];
static int8_t   btnOwner[16];    // button that holds relay r, -1 = free
static uint8_t  runType[16];     // 0 none, else action + 1
static uint32_t runStart[16], btnDownAt[16];
static bool     runOut[16], btnDown[16], btnIgnored[16], btnLongDone[16];
static bool     pageVisited = false;
#define NO_LONG 0xFFFFFFFFUL    // long-press field left empty
static uint32_t manStart[16];
static bool     manOn[16];
extern bool amOn, amError;
extern bool bme280Present, bme280bPresent, bh1750Present, ads1115Present[3];

void loadBtnCfg() {
    bool ok = false;
    bool old = !LittleFS.exists("/btn2.bin");    // first start: take over /btn.bin
    fs::File f = LittleFS.open(old ? "/btn.bin" : "/btn2.bin", "r");
    if (f) { ok = f.size() == sizeof(btnCfg) && f.read((uint8_t*)btnCfg, sizeof(btnCfg)) == sizeof(btnCfg); f.close(); }
    if (ok && old) for (int i = 0; i < 16; i++) btnCfg[i].onS = 0;
    for (int i = 0; i < 16; i++) {
        btnOwner[i] = -1;
        if (!ok) btnCfg[i] = { (uint8_t)i, 0, 5, 255, 0, 1000, 0, 1, 1 };
    }
}

static bool webWants(int r) {
    return relayConfigs[r].manualOverride ? relayConfigs[r].manualState
                                          : (scheduleActiveCache[r] && scheduleConditionMet[r]);
}

static void driveRelay(int r, bool s) {
    setRelayOutput(r, s);
    lastRelayOutputs[r] = s;
    lastDebouncedStateGlobal[r] = s;
    lastStateChangeGlobal[r] = millis();
    triggerDisplayEvent(s ? SCREEN_BIG_ON : SCREEN_BIG_OFF, r);
    drawnScreen = 255;
}

// off = true: stay OFF (end switch); false: back to Auto / Manual
static void endRun(int r, bool off) {
    runType[r] = 0;
    buttonOverrideOn[r] = false;
    buttonForceOff[r] = off && webWants(r);
    driveRelay(r, off ? false : webWants(r));
}

static bool stopActive(int r) {
    for (int b = 0; b < 16; b++) {
        const BtnCfg& c = btnCfg[b];
        if (c.r != r || c.ss >= 16) continue;
        if (!mcp3Present) return true;            // end switch missing: do not run
        if (((mcp3ReadAll() >> c.ss) & 1) == c.sl) return true;
    }
    return false;
}

static void startRun(int r, uint8_t act) {
    if (act == 0) {                               // push on / push off
        bool turnsOn = !buttonOverrideOn[r] && !buttonForceOff[r] && !lastRelayOutputs[r];
        if (turnsOn && stopActive(r)) return;
        toggleRelayByButton(r);
        runType[r] = buttonOverrideOn[r] ? 1 : 0;
        runStart[r] = millis();
        return;
    }
    if (act == 4) { endRun(r, true); return; }
    if (act > 4) return;
    if (act >= 2 && runType[r] == act + 1) { endRun(r, false); return; }   // press again = stop
    const BtnCfg& c = btnCfg[btnOwner[r]];
    if (act == 2 && !c.onS) return;
    if (act == 3 && (!c.pOn || !c.pOff)) return;
    if (stopActive(r)) return;
    runType[r] = act + 1;
    runStart[r] = millis();
    runOut[r] = true;
    buttonOverrideOn[r] = true;
    buttonForceOff[r] = false;
    driveRelay(r, true);
}

void btnEdge(int b, bool pressed) {
    const BtnCfg& c = btnCfg[b];
    int r = c.r;
    if (pressed) {
        btnDown[b] = true;
        btnDownAt[b] = millis();
        btnLongDone[b] = false;
        // hidden relay, or another button holds this relay: ignore this press
        btnIgnored[b] = isBtnHidden(b) || r >= gpioConfig.count || isRelayHidden(r) || (btnOwner[r] >= 0 && btnOwner[r] != b);
        if (btnIgnored[b]) return;
        updateScheduleCache();
        btnOwner[r] = b;
        if (c.la == 5 || c.lt == NO_LONG || c.sa == 1) { btnLongDone[b] = true; startRun(r, c.sa); }
    } else {
        btnDown[b] = false;
        if (btnIgnored[b]) return;
        if (!btnLongDone[b]) startRun(r, c.sa);   // short press
        if (runType[r] == 2 && btnOwner[r] == b) endRun(r, false);
    }
}

void btnTick() {
    uint32_t now = millis();
    for (int b = 0; b < 16; b++)
        if (btnDown[b] && !btnIgnored[b] && !btnLongDone[b] && btnCfg[b].lt != NO_LONG && now - btnDownAt[b] >= btnCfg[b].lt) {
            btnLongDone[b] = true;
            startRun(btnCfg[b].r, btnCfg[b].la);
        }
    for (int r = 0; r < 16; r++) {
        if (runType[r]) {
            bool on = runType[r] == 4 ? runOut[r] : true;
            // web page or timer took over: forget the run
            if (buttonOverrideOn[r] != on || buttonForceOff[r] != !on || btnOwner[r] < 0) runType[r] = 0;
            else if (stopActive(r)) endRun(r, true);
            else {
                const BtnCfg& c = btnCfg[btnOwner[r]];
                if (c.onS && now - runStart[r] >= c.onS * 1000UL) endRun(r, false);
                else if (runType[r] == 4) {
                    bool p = (now - runStart[r]) % ((c.pOn + c.pOff) * 1000UL) < c.pOn * 1000UL;
                    if (p != runOut[r]) {
                        runOut[r] = p;
                        buttonOverrideOn[r] = p;
                        buttonForceOff[r] = !p;
                        driveRelay(r, p);
                    }
                }
            }
        }
        if (btnOwner[r] >= 0 && !btnDown[btnOwner[r]] && !runType[r]
            && !buttonOverrideOn[r] && !buttonForceOff[r]) btnOwner[r] = -1;

        // Manual ON obeys the end switch and the shortest ON time of the relay's buttons
        bool man = relayConfigs[r].manualOverride && relayConfigs[r].manualState
                   && !buttonOverrideOn[r] && !buttonForceOff[r] && !isRelayHidden(r);
        if (!man) { manOn[r] = false; continue; }
        if (!manOn[r]) { manOn[r] = true; manStart[r] = now; }
        uint32_t lim = 0;
        for (int b = 0; b < 16; b++)
            if (btnCfg[b].r == r && btnCfg[b].onS && (!lim || btnCfg[b].onS < lim)) lim = btnCfg[b].onS;
        if (stopActive(r) || (lim && now - manStart[r] >= lim * 1000UL)) {
            relayConfigs[r].manualState = false;
            manOn[r] = false;
            driveRelay(r, false);
            saveConfiguration();
        }
    }
}

void handleButtonPage() { server.send_P(200, "text/html", button_html); }

void saveBtnHidden() {
    preferences.begin(NVS_NAMESPACE, false);
    preferences.putString("btn_hid", String(btnHiddenMask));
    preferences.end();
}

// first start: hide exactly the buttons whose relay is hidden, so nothing changes
void loadBtnHidden() {
    preferences.begin(NVS_NAMESPACE, true);
    bool known = preferences.isKey("btn_hid");
    if (known) btnHiddenMask = (uint16_t)preferences.getString("btn_hid", "0").toInt();
    preferences.end();
    if (known) return;
    btnHiddenMask = 0;
    for (int b = 0; b < 16; b++)
        if (isRelayHidden(btnCfg[b].r)) btnHiddenMask |= 1 << b;
    saveBtnHidden();
}

void handleButtonHide() {
    int b = server.hasArg("b") ? server.arg("b").toInt() : -1;
    if (b < 0 || b > 15 || !server.hasArg("h")) { server.send(400, "text/plain", "bad button"); return; }
    if (server.arg("h") == "1") {
        int r = btnCfg[b].r;
        if (r < 16 && btnOwner[r] == b) {          // let go of what this button is doing
            if (runType[r] || buttonOverrideOn[r] || buttonForceOff[r]) endRun(r, false);
            btnOwner[r] = -1;
        }
        btnIgnored[b] = btnDown[b];
        btnHiddenMask |= 1 << b;
    } else {
        btnHiddenMask &= ~(1 << b);
    }
    saveBtnHidden();
    server.send(200, "text/plain", "ok");
}

void handleGetBtnCfg() {
    static char j[2048];
    int n = 0;
    for (int i = 0; i < 16; i++) {
        const BtnCfg& c = btnCfg[i];
        n += snprintf(j + n, sizeof(j) - n, "%c{\"h\":%u,\"r\":%u,\"sa\":%u,\"la\":%u,\"ss\":%u,\"sl\":%u,\"lt\":%ld,\"on\":%lu,\"pon\":%lu,\"poff\":%lu}",
                      i ? ',' : '[', isBtnHidden(i) ? 1 : 0, c.r, c.sa, c.la, c.ss, c.sl, c.lt == NO_LONG ? -1L : (long)c.lt,
                      (unsigned long)c.onS, (unsigned long)c.pOn, (unsigned long)c.pOff);
    }
    snprintf(j + n, sizeof(j) - n, "]");
    server.send(200, "application/json", j);
}

// only the values that are sent get changed
void handleSetBtnCfg() {
    int b = server.hasArg("b") ? server.arg("b").toInt() : -1;
    if (b < 0 || b > 15) { server.send(400, "text/plain", "bad button"); return; }
    for (int r = 0; r < 16; r++) { if (runType[r] || buttonOverrideOn[r] || buttonForceOff[r]) endRun(r, false); btnOwner[r] = -1; }
    for (int i = 0; i < 16; i++) btnIgnored[i] = btnDown[i];
    BtnCfg& c = btnCfg[b];
    auto num = [](const char* k, long old, long lo, long hi) {
        return server.hasArg(k) ? constrain(server.arg(k).toInt(), lo, hi) : old;
    };
    c.r    = num("r",    c.r,    0, 15);
    c.sa   = num("sa",   c.sa,   0, 4);
    c.la   = num("la",   c.la,   0, 5);
    c.ss   = num("ss",   c.ss,   0, 255);
    c.sl   = num("sl",   c.sl,   0, 1);
    if (server.hasArg("lt"))
        c.lt = server.arg("lt").length() ? constrain(server.arg("lt").toInt(), 0L, 60000L) : NO_LONG;
    c.onS  = num("on",   c.onS,  0, 86400);    // 0 = empty field
    c.pOn  = num("pon",  c.pOn,  0, 86400);
    c.pOff = num("poff", c.pOff, 0, 86400);
    fs::File f = LittleFS.open("/btn2.bin", "w");
    bool ok = f && f.write((const uint8_t*)btnCfg, sizeof(btnCfg)) == sizeof(btnCfg);
    if (f) f.close();
    server.send(ok ? 200 : 500, "text/plain", ok ? "ok" : "write failed");
}

static bool nothingConnected() {
    return !mcp1Present && !mcp2Present && !mcp3Present && !bme280Present && !bme280bPresent && !bh1750Present && !amOn
        && !ads1115Present[0] && !ads1115Present[1] && !ads1115Present[2];
}

static void drawStartScreen() {
    char line[64];
    spr.fillSprite(COL_BLACK);
    drawUTF8(tr(STR_JOIN), 160, 16, MC_DATUM, 1, COL_GREY);
    drawUTF8(sysConfig.ap_ssid, 160, 46, MC_DATUM, 1, COL_WHITE);
    snprintf(line, sizeof(line), "%s: %s", tr(STR_PASS), sysConfig.ap_password[0] ? sysConfig.ap_password : tr(STR_NONE));
    drawUTF8(line, 160, 76, MC_DATUM, 1, COL_WHITE);
    drawUTF8(tr(STR_BROWSE), 160, 116, MC_DATUM, 1, COL_GREY);
    snprintf(line, sizeof(line), "http://%s", WiFi.softAPIP().toString().c_str());
    drawUTF8(line, 160, 146, MC_DATUM, 1, COL_WHITE);
}

// A button can be pressed by the push button (1) and by the touchscreen (2).
static uint8_t btnSrc[16];
void btnInput(int b, bool pressed, uint8_t src) {
    uint8_t before = btnSrc[b];
    if (pressed) btnSrc[b] |= src; else btnSrc[b] &= ~src;
    if (!before != !btnSrc[b]) btnEdge(b, btnSrc[b] != 0);
}
// the finger turned into a swipe: let go without doing the short press
void btnCancel(int b) {
    if (btnSrc[b] != 2) { btnSrc[b] &= ~2; return; }   // push button still held
    btnSrc[b] = 0;
    btnDown[b] = false;
    int r = btnCfg[b].r;
    if (!btnIgnored[b] && runType[r] == 2 && btnOwner[r] == b) endRun(r, false);
}

// relays that are pulsing or timed are checked every 20 ms, so 0.1 s steps work
// =============================================================================
//  PWM OUTPUT (GPIO 44): one sensor sets the duty cycle
// =============================================================================
#define PWM_PIN     44
#define PWM_CHANNEL 6
struct PwmCfg {
    uint8_t  on, sensor, mode, gateSensor, gateOp, spare;   // mode 0 = always, 1 = by sensor, 2 = by time
    uint16_t from, to, freq;                                // from / to = minutes of the day
    float    g1, g2, x1, p1, x2, p2;                        // gate values, curve points
};
static PwmCfg  pwmCfg = { 0, 0, 0, 0, 6, 0, 480, 1200, 1000, 0, 0, 0, 0, 3, 100 };
static uint8_t pwmBits = 13;
static float   pwmDuty = 0;                                 // percent at the pin

static void pwmSetFrequency() {
    pwmBits = pwmCfg.freq <= 4000 ? 13 : 10;
    ledcSetup(PWM_CHANNEL, pwmCfg.freq, pwmBits);
    ledcAttachPin(PWM_PIN, PWM_CHANNEL);
    ledcWrite(PWM_CHANNEL, 0);
}

static bool pwmAllowed() {
    if (pwmCfg.mode == 1) {                                 // same rules as a condition line
        ConditionLine l = {};
        l.enabled = 1;
        l.leftSource = COND_SRC_SENSOR + pwmCfg.gateSensor;
        l.op = pwmCfg.gateOp;
        l.rightSource = COND_SRC_CONSTANT;
        l.rightVal1 = pwmCfg.g1;
        l.rightVal2 = pwmCfg.g2;
        return evalConditionLine(l);
    }
    if (pwmCfg.mode == 2) {
        uint64_t epoch = getCurrentEpoch();
        if (epoch < MIN_UNIX_TIME_64) return false;
        uint64_t local = getLocalEpoch(epoch);
        struct tm* ti = gmtime64(&local);
        if (!ti) return false;
        int m = ti->tm_hour * 60 + ti->tm_min;
        if (pwmCfg.from < pwmCfg.to) return m >= pwmCfg.from && m < pwmCfg.to;
        return m >= pwmCfg.from || m < pwmCfg.to;           // over midnight
    }
    return true;
}

void pwmTick() {
    static unsigned long last = 0;
    if (millis() - last < 100) return;
    last = millis();
    float pct = 0;
    if (pwmCfg.on && pwmAllowed()) {
        float v = durSensorValue(pwmCfg.sensor);            // calibrated, NAN = faulty
        if (!isnan(v)) {
            float t = constrain((v - pwmCfg.x1) / (pwmCfg.x2 - pwmCfg.x1), 0.0f, 1.0f);
            pct = pwmCfg.p1 + t * (pwmCfg.p2 - pwmCfg.p1);
        }
    }
    pwmDuty = pct;
    ledcWrite(PWM_CHANNEL, (uint32_t)(pct / 100.0f * ((1UL << pwmBits) - 1) + 0.5f));
}

void handleGetPwm() {
    char j[320];
    snprintf(j, sizeof(j), "{\"on\":%u,\"sensor\":%u,\"mode\":%u,\"gs\":%u,\"gop\":%u,\"g1\":%g,\"g2\":%g,"
             "\"from\":%u,\"to\":%u,\"f\":%u,\"x1\":%g,\"p1\":%g,\"x2\":%g,\"p2\":%g,\"duty\":%.0f}",
             pwmCfg.on, pwmCfg.sensor, pwmCfg.mode, pwmCfg.gateSensor, pwmCfg.gateOp, pwmCfg.g1, pwmCfg.g2,
             pwmCfg.from, pwmCfg.to, pwmCfg.freq, pwmCfg.x1, pwmCfg.p1, pwmCfg.x2, pwmCfg.p2, pwmDuty);
    server.send(200, "application/json", j);
}

void handleSavePwm() {
    PwmCfg c = {};
    long freq  = server.arg("f").toInt();
    c.on         = server.arg("on").toInt() ? 1 : 0;
    c.sensor     = constrain(server.arg("sensor").toInt(), 0, MAX_SENSORS - 1);
    c.mode       = constrain(server.arg("mode").toInt(), 0, 2);
    c.gateSensor = constrain(server.arg("gs").toInt(), 0, MAX_SENSORS - 1);
    c.gateOp     = constrain(server.arg("gop").toInt(), 0, COND_OP_OK);
    c.g1   = server.arg("g1").toFloat();
    c.g2   = server.arg("g2").toFloat();
    c.from = constrain(server.arg("from").toInt(), 0, 1439);
    c.to   = constrain(server.arg("to").toInt(), 0, 1439);
    c.freq = constrain(freq, 10, 20000);
    c.x1   = server.arg("x1").toFloat();
    c.p1   = server.arg("p1").toFloat();
    c.x2   = server.arg("x2").toFloat();
    c.p2   = server.arg("p2").toFloat();
    if (freq < 10 || freq > 20000 || c.x1 == c.x2 || c.p1 < 0 || c.p1 > 100 || c.p2 < 0 || c.p2 > 100
        || (c.mode == 2 && c.from == c.to)) {
        server.send(400, "text/plain", "bad values");
        return;
    }
    pwmCfg = c;
    pwmSetFrequency();
    fs::File f = LittleFS.open("/pwm.bin", "w");
    bool ok = f && f.write((const uint8_t*)&pwmCfg, sizeof(pwmCfg)) == sizeof(pwmCfg);
    if (f) f.close();
    server.send(ok ? 200 : 500, "text/plain", ok ? "ok" : "write failed");
}

void pwmBegin() {
    fs::File f = LittleFS.open("/pwm.bin", "r");
    if (f) { if (f.size() == sizeof(pwmCfg)) f.read((uint8_t*)&pwmCfg, sizeof(pwmCfg)); f.close(); }
    pwmSetFrequency();
}

float durSensorValue(int idx);

float durSensorValue(int idx);

// =============================================================================
//  BATTERY CHARGER on a relay (current is limited by the resistor)
//  All limits are percent of: cells x standard cell voltage
// =============================================================================
struct ChgCfg { uint8_t on, type, mode, vSen, iSen, tSen; uint16_t spare; float rated, fullI; };  // 255 = no sensor
enum { CHG_IDLE, CHG_START, CHG_PRE, CHG_CHARGE, CHG_HOLD, CHG_KEEP, CHG_TRICKLE,
       CHG_DONE, CHG_TIME, CHG_HIGH, CHG_FAULT, CHG_TEMP };
struct ChgRun { uint8_t state, low; bool out, hot; unsigned long since, phase, charge, sample; float peak; };
static ChgCfg chgCfg[16];
static ChgRun chgRun[16];
//                                 lead    Li-ion  LiFePO4  NiMH
static const float CHG_CELL[]   = { 2.0f,   3.7f,   3.2f,    1.2f };
static const float CHG_PREPCT[] = {  87,     81,     78,      83  };   // below: gentle start
static const float CHG_TARGET[] = { 120,    111,    108,     125  };
static const float CHG_KEEPPCT[]= { 113,    107,    103,       0  };   // lead: hold, lithium: recharge below
static const float CHG_MAXPCT[] = { 125,    114,    114,     125  };

static float chgStd(const ChgCfg& c) {                 // standard voltage of the pack
    int cells = (int)(c.rated / CHG_CELL[c.type] + 0.5f);
    return (cells < 1 ? 1 : cells) * CHG_CELL[c.type];
}

bool chargerOn(int r) { return chgCfg[r].on; }

// longest charging time = Duration of the running plan (0 = no limit)
static uint32_t chgLimit(int r, uint8_t slotMask, uint8_t src) {
    for (int s = 0; s < 8; s++) {
        const DurCfg& d = durCfg[r][s];
        if ((src != 0 || (slotMask & (1 << s))) && d.enabled && !(d.mode == 1 && d.noLimit)) return d.maxS;
    }
    return 0;
}

static void chgState(ChgRun& k, uint8_t state) {
    k.state = state; k.phase = k.sample = millis(); k.peak = 0; k.low = 0;
}

static bool chgOut(ChgRun& k, bool on) {
    if (k.out != on) { k.out = on; k.since = millis(); }
    return on;
}

bool chargerGate(int r, bool signal, uint8_t slotMask, uint8_t src) {
    ChgRun& k = chgRun[r];
    const ChgCfg& c = chgCfg[r];
    durSrc[r] = src;
    if (!signal || (src == 0 && !slotMask)) {          // timer or conditions off: start again next time
        k = ChgRun(); durRunning[r] = false; durExpired[r] = false;
        return false;
    }
    durRunning[r] = true;                              // lets pulseTick() run us often
    uint32_t now = millis();
    if (k.state == CHG_IDLE) { chgState(k, CHG_START); k.since = k.charge = now; k.out = false; }
    if (k.state >= CHG_DONE && k.state != CHG_TEMP) return chgOut(k, false);

    const float std = chgStd(c), v = durSensorValue(c.vSen);
    if (isnan(v) || v < 0.3f * std)              { chgState(k, CHG_FAULT); return chgOut(k, false); }
    if (v > CHG_MAXPCT[c.type] / 100.0f * std)   { chgState(k, CHG_HIGH);  return chgOut(k, false); }
    k.hot = false;
    if (c.tSen != 255) {
        float t = durSensorValue(c.tSen);
        if (isnan(t))        { chgState(k, CHG_FAULT); return chgOut(k, false); }
        if (t < 0 || t > 45) { k.hot = true; return chgOut(k, false); }   // pause
    }
    const uint32_t limit = chgLimit(r, slotMask, src);
    if (limit && k.state >= CHG_START && k.state <= CHG_HOLD && now - k.charge >= limit * 1000UL) {
        chgState(k, CHG_TIME); durExpired[r] = true;
        return chgOut(k, false);
    }

    const float pct = v / std * 100.0f, target = CHG_TARGET[c.type], keep = CHG_KEEPPCT[c.type];
    const bool settled = now - k.since >= 3000;        // sensor values are cached for 1 s
    const bool pulse = (now - k.phase) % 10000UL >= 9000UL;               // 10 %: 1 s in 10 s
    const bool full = c.mode == 0;
    auto finish = [&]() { chgState(k, full ? CHG_DONE : CHG_KEEP); return chgOut(k, false); };

    switch (k.state) {
        case CHG_START:
            if (!settled) return chgOut(k, false);
            if (c.mode == 1)      chgState(k, CHG_TRICKLE);
            else if (c.mode == 2) chgState(k, CHG_KEEP);
            else if (pct < CHG_PREPCT[c.type]) chgState(k, CHG_PRE);
            else if (c.type == 0 && pct >= target) chgState(k, CHG_HOLD);
            else if (c.type != 3 && pct >= target) return finish();
            else chgState(k, CHG_CHARGE);
            return chgOut(k, false);
        case CHG_PRE:
            if (!k.out && settled && pct >= CHG_PREPCT[c.type]) chgState(k, CHG_CHARGE);
            return chgOut(k, pulse);
        case CHG_CHARGE:
            if (!k.out) return chgOut(k, true);
            if (!settled) return true;
            if (c.type == 0) { if (pct >= target) chgState(k, CHG_HOLD); }
            else if (c.type != 3) { if (pct >= target) return finish(); }
            else if (now - k.sample >= 30000UL) {      // NiMH: full when the voltage drops again
                k.sample = now;
                if (v > k.peak) { k.peak = v; k.low = 0; }
                else if (now - k.phase > 300000UL && k.peak - v >= 0.004f * std) { if (++k.low >= 3) return finish(); }
                else k.low = 0;
            }
            return true;
        case CHG_HOLD:                                 // lead acid: stay at the target for a while
            if (k.out && settled && c.iSen != 255 && pct >= 0.98f * target) {
                float a = durSensorValue(c.iSen);
                if (!isnan(a) && a <= c.fullI) return finish();
            }
            if (now - k.phase >= 7200000UL) return finish();
            return chgOut(k, settled ? pct < target : k.out);
        case CHG_KEEP:
            if (c.type == 0) return chgOut(k, settled ? pct < keep : k.out);
            if (c.type == 3) return chgOut(k, pulse);
            if (!k.out && now - k.since >= 60000UL && pct < keep) {       // resting voltage
                chgState(k, CHG_CHARGE); k.charge = now;
            }
            return chgOut(k, false);
        case CHG_TRICKLE:
            return chgOut(k, pulse && (c.type != 0 || k.out || pct < target));
    }
    return chgOut(k, false);
}

void handleGetCharger() {
    int r = constrain(server.arg("relay").toInt(), 0, 15);
    const ChgCfg& c = chgCfg[r];
    float v = c.on ? durSensorValue(c.vSen) : NAN;
    char val[16] = "null", j[240];
    if (!isnan(v)) snprintf(val, sizeof(val), "%.2f", v);
    snprintf(j, sizeof(j), "{\"on\":%u,\"type\":%u,\"mode\":%u,\"vs\":%u,\"is\":%u,\"ts\":%u,\"rated\":%g,\"fi\":%g,\"state\":%u,\"v\":%s}",
             c.on, c.type, c.mode, c.vSen, c.iSen, c.tSen, c.rated, c.fullI, chgRun[r].hot ? CHG_TEMP : chgRun[r].state, val);
    server.send(200, "application/json", j);
}

void handleSaveCharger() {
    int r = constrain(server.arg("relay").toInt(), 0, 15);
    ChgCfg c = {};
    c.on    = server.arg("on").toInt() ? 1 : 0;
    c.type  = constrain(server.arg("type").toInt(), 0, 3);
    c.mode  = constrain(server.arg("mode").toInt(), 0, 3);
    c.vSen  = constrain(server.arg("vs").toInt(), 0, 255);
    c.iSen  = constrain(server.arg("is").toInt(), 0, 255);
    c.tSen  = constrain(server.arg("ts").toInt(), 0, 255);
    c.rated = server.arg("rated").toFloat();
    c.fullI = server.arg("fi").toFloat();
    // no trickle charge for lithium
    if (c.on && (c.rated < 1 || c.rated > 100 || c.vSen >= MAX_SENSORS || (c.mode == 1 && (c.type == 1 || c.type == 2)))) {
        server.send(400, "text/plain", "bad values");
        return;
    }
    if (memcmp(&c, &chgCfg[r], sizeof(c)) != 0) {      // unchanged settings keep the charge running
        chgCfg[r] = c; chgRun[r] = ChgRun(); durRunning[r] = false; durExpired[r] = false;
    }
    fs::File f = LittleFS.open("/chg.bin", "w");
    bool ok = f && f.write((const uint8_t*)chgCfg, sizeof(chgCfg)) == sizeof(chgCfg);
    if (f) f.close();
    server.send(ok ? 200 : 500, "text/plain", ok ? "ok" : "write failed");
}

void chargerBegin() {
    fs::File f = LittleFS.open("/chg.bin", "r");
    if (f) { if (f.size() == sizeof(chgCfg)) f.read((uint8_t*)chgCfg, sizeof(chgCfg)); f.close(); }
}

void pulseTick() {
    static unsigned long last = 0;
    if (millis() - last < 20) return;
    last = millis();
    for (int i = 0; i < gpioConfig.count; i++) {
        if (!durRunning[i] || durSrc[i] != 0 || isRelayHidden(i) || buttonOverrideOn[i] || buttonForceOff[i]
            || relayConfigs[i].manualOverride || !lastDebouncedStateGlobal[i]
            || !(scheduleActiveCache[i] && scheduleConditionMet[i])) continue;
        bool out = durationGate(i, true, activeSlotMask[i]);
        if (out != lastRelayOutputs[i]) { setRelayOutput(i, out); lastRelayOutputs[i] = out; }
    }
}

float durSensorValue(int idx) {
    float raw = getSensorValue(idx);
    return isnan(raw) ? NAN : applySensorCalibration(idx, raw);
}

void processButtons() {
    if (!mcp2Present) return;
    uint8_t rawB = mcp2ReadReg(MCP_REG_GPIOA);
    uint8_t rawA = mcp2ReadReg(MCP_REG_GPIOB);
    uint16_t raw = (uint16_t)rawB | ((uint16_t)rawA << 8);
    unsigned long now = millis();
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        bool state = (raw & (1 << i)) != 0;   // HIGH = released
        if (state != buttonPrev[i]) {
            buttonDebounce[i] = now;
            buttonPrev[i] = state;
        }
        if (timeHasElapsed(now, buttonDebounce[i], 100) && state != buttonStable[i]) {
            buttonStable[i] = state;
            btnInput(i, !state, 1);
        }
    }
}

// =============================================================================
//  DISPLAY
// =============================================================================
uint16_t channelColor(uint8_t ch) {
    switch (ch & 0x03) {
        case 0: return COL_CYAN;
        case 1: return COL_GREEN;
        case 2: return COL_ORANGE;
        default: return COL_MAGENTA;
    }
}

void displayInit() {
    tft.init();
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK);

    spr.setAttribute(PSRAM_ENABLE, true);
    spr.setColorDepth(16); //8 bit for lower ram use
    if (spr.createSprite(320, 170) == nullptr) {
        Serial.println("Sprite allocation failed - display disabled");
        displayReady = false;
        return;
    }
    
    u8f.begin(spr);
    spr.fillSprite(COL_BLACK);
    spr.pushSprite(0, 0);

    displayReady = true;
    Serial.println("Display ready (8-bit sprite 320x170)");

    //tft.fillScreen(TFT_WHITE);
}

void drawStatusDots() {
    uint16_t wifiCol = wifiConnected ? COL_GREEN : COL_RED;
    uint16_t timeCol;
    if (timeSource == TIME_SOURCE_NTP && lastNTPSync > 0) timeCol = COL_GREEN;
    else if (rtcPresent && rtcTimeValid) timeCol = COL_GREEN;
    else if (rtcInitialized && internalEpoch > 0) timeCol = COL_AMBER;
    else timeCol = COL_RED;
    const int dotX = 310;
    const int row1 = 10;
    const int row2 = 26;

    drawUTF8(tr(STR_WIFI), dotX - 8, row1, MR_DATUM, 0, COL_GREY);
    drawUTF8(tr(STR_TIME), dotX - 8, row2, MR_DATUM, 0, COL_GREY);
    spr.fillCircle(dotX, row1, 4, wifiCol);
    spr.fillCircle(dotX, row2, 4, timeCol);
}

uint8_t countManualOn() {
    uint8_t n = 0;
    for (int i = 0; i < gpioConfig.count; i++) {
        if ((relayConfigs[i].manualOverride && relayConfigs[i].manualState) || buttonOverrideOn[i]) n++;
    }
    return n;
}

uint8_t countTimerActive() {
    uint8_t n = 0;
    for (int i = 0; i < gpioConfig.count; i++) {
        if (!relayConfigs[i].manualOverride && scheduleActiveCache[i]) n++;
    }
    return n;
}

int activeScheduleRemaining(uint8_t ch) {
    uint64_t utcEp = getCurrentEpoch();
    if (utcEp < MIN_UNIX_TIME_64) return -1;
    uint64_t localEp = getLocalEpoch(utcEp);
    struct tm* t = gmtime64(&localEp);
    if (!t) return -1;
    int cur = t->tm_hour * 3600 + t->tm_min * 60 + t->tm_sec;
    for (int s = 0; s < 8; s++) {
        if (!relayConfigs[ch].schedule.enabled[s]) continue;
        if (!isSingleScheduleSlotActive(utcEp, t->tm_wday, t->tm_mday, t->tm_mon, cur,
                                         relayConfigs[ch].schedule, s)) continue;
        int startS = relayConfigs[ch].schedule.startHour[s] * 3600 +
                     relayConfigs[ch].schedule.startMinute[s] * 60 +
                     relayConfigs[ch].schedule.startSecond[s];
        int stopS = relayConfigs[ch].schedule.stopHour[s] * 3600 +
                    relayConfigs[ch].schedule.stopMinute[s] * 60 +
                    relayConfigs[ch].schedule.stopSecond[s];
        if (startS == stopS || (relayConfigs[ch].schedule.monthMask[s] & 0x8000)) return -1;
        if (startS < stopS) return stopS - cur;
        if (cur >= startS) return (24 * 3600 - cur) + stopS;
        return stopS - cur;
    }
    return -1;
}

void drawClock() {
    spr.fillSprite(COL_BLACK);
    //spr.fillSprite(0xFFE0);
    drawStatusDots();

    uint64_t utcEp = getCurrentEpoch();
    if (utcEp < MIN_UNIX_TIME_64) {
        drawUTF8(tr(STR_NO_TIME), 160, 85, MC_DATUM, 1, COL_GREY);
        drawStatusDots();
        return;
    }
    uint64_t localEp = getLocalEpoch(utcEp);
    struct tm* t = gmtime64(&localEp);
    if (!t) {
      drawStatusDots();
      return;
    }
    

    char timebuf[12];
    snprintf(timebuf, sizeof(timebuf), "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(COL_WHITE, COL_BLACK);
    spr.drawString(timebuf, 160, 55, 6);

    char datebuf[16];
    snprintf(datebuf, sizeof(datebuf), "%02d.%02d.%04d", t->tm_mday,  t->tm_mon + 1, t->tm_year + 1900);
    spr.setTextColor(COL_GREY, COL_BLACK);
    spr.drawString(datebuf, 160, 124, 4);

    if (t->tm_wday >= 0 && t->tm_wday <= 6) {
        drawUTF8(trWday(t->tm_wday), 160, 156, MC_DATUM, 1, COL_WHITE);
    }
}

void drawChannelSetting(uint8_t ch) {
    spr.fillSprite(COL_BLACK);
    uint16_t chCol = channelColor(ch);
    drawStatusDots();
    spr.fillRect(0, 0, 6, 170, chCol);

    drawUTF8(relayConfigs[ch].name, 16, 8, TL_DATUM, 1, COL_WHITE);

    const char* badgePrefix;
    const char* badgeSuffix;
    uint16_t prefixCol;
    uint16_t suffixCol;
    if (buttonOverrideOn[ch]) {
        badgePrefix = tr(STR_BUTTON); badgeSuffix = tr(STR_ON);
        prefixCol = COL_AMBER; suffixCol = COL_GREEN;
    } else if (buttonForceOff[ch]) {
        badgePrefix = tr(STR_BUTTON); badgeSuffix = tr(STR_OFF);
        prefixCol = COL_AMBER; suffixCol = COL_RED;
    } else if (relayConfigs[ch].manualOverride) {
        badgePrefix = tr(STR_MANUAL);
        badgeSuffix = relayConfigs[ch].manualState ? tr(STR_ON) : tr(STR_OFF);
        prefixCol = relayConfigs[ch].manualState ? COL_AMBER : COL_ORANGE;
        suffixCol = relayConfigs[ch].manualState ? COL_GREEN : COL_RED;
    } else if (scheduleActiveCache[ch] && !scheduleConditionMet[ch]) {
        badgePrefix = tr(STR_BLOCKED); badgeSuffix = "";
        prefixCol = COL_RED; suffixCol = COL_RED;
    } else if (lastRelayOutputs[ch]) {
        badgePrefix = tr(STR_AUTO); badgeSuffix = tr(STR_ON);
        prefixCol = COL_GREEN; suffixCol = COL_GREEN;
    } else {
        badgePrefix = tr(STR_AUTO); badgeSuffix = tr(STR_OFF);
        prefixCol = COL_GREY; suffixCol = COL_RED;
    }
    if (strlen(badgeSuffix) > 0) {
        int16_t suffixW = u8fWidth(badgeSuffix, 1);
        int16_t spaceW  = u8fWidth(" ", 1);
        drawUTF8(badgeSuffix, 308, 52, MR_DATUM, 1, suffixCol);
        drawUTF8(badgePrefix, 308 - suffixW - spaceW, 52, MR_DATUM, 1, prefixCol);
    } else {
        drawUTF8(badgePrefix, 308, 52, MR_DATUM, 1, prefixCol);
    }

    int s = -1;
    for (int i = 0; i < 8; i++) {
        if (relayConfigs[ch].schedule.enabled[i]) { s = i; break; }
    }

    if (s < 0) {
        drawUTF8(tr(STR_NO_SCHED), 16, 78, TL_DATUM, 1, COL_DGREY);
    } else {
        char buf[24];
        snprintf(buf, sizeof(buf), "%02d:%02d - %02d:%02d",
                 relayConfigs[ch].schedule.startHour[s],
                 relayConfigs[ch].schedule.startMinute[s],
                 relayConfigs[ch].schedule.stopHour[s],
                 relayConfigs[ch].schedule.stopMinute[s]);
        drawUTF8((relayConfigs[ch].schedule.monthMask[s] & 0x8000) ? tr(STR_ALL_DAY) : buf, 16, 78, TL_DATUM, 1, COL_WHITE);

        for (int d = 0; d < 7; d++) {
            // Show weekday bits for the current calendar month (0=Jan … 11=Dec)
            int mon = 0;
            {
                uint64_t epoch = getCurrentEpoch();
                if (epoch >= MIN_UNIX_TIME_64) {
                    uint64_t localEpoch = getLocalEpoch(epoch);
                    struct tm* ti = gmtime64(&localEpoch);
                    if (ti) mon = ti->tm_mon;
                }
            }
            if (mon < 0) mon = 0;
            if (mon > 11) mon = 11;
            uint16_t dayCol = (relayConfigs[ch].schedule.days[s][mon] & (1 << d)) ? COL_GREEN : COL_DGREY;
            drawUTF8(trWdayShort(d), 20 + d * 42, 118, TC_DATUM, 0, dayCol);
        }
    }

    spr.setTextDatum(TL_DATUM);
    spr.setTextColor(COL_GREY, COL_BLACK);
    char foot[32];
    int pin = getRelayPin(ch);
    if (pin >= MCP1_PIN_BASE) {
        int idx = pin - MCP1_PIN_BASE;
        snprintf(foot, sizeof(foot), "MCP1 %c%d", (idx < 8) ? 'A' : 'B', idx & 7);
    } else {
        snprintf(foot, sizeof(foot), "GPIO %d", pin);
    }
    spr.drawString(foot, 16, 148, 2);
    if (durFault[ch]) drawUTF8(tr(STR_FAULT), 160, 160, MC_DATUM, 0, TFT_RED);
}

void drawTimerCountdown(uint8_t ch) {
    spr.fillSprite(COL_BLACK);
    drawStatusDots();
    uint16_t chCol = channelColor(ch);
    spr.fillRect(0, 0, 6, 170, chCol);

    drawUTF8(relayConfigs[ch].name, 16, 8, TL_DATUM, 1, COL_WHITE);

    int remaining = activeScheduleRemaining(ch);
    if (remaining < 0) {
        bool justEnded = (displayEventScreen == SCREEN_COUNTDOWN && displayEventChannel == ch);
        if (justEnded) {
            spr.setTextDatum(MC_DATUM);
            spr.setTextColor(COL_AMBER, COL_BLACK);
            spr.drawString("00:00:00", 160, 70, 7);
            int barX = 20, barY = 115, barW = 280, barH = 12;
            spr.fillRect(barX, barY, barW, barH, chCol);
            drawUTF8(tr(STR_FINISHED), 160, 150, MC_DATUM, 0, COL_GREY);
            return;
        }
        drawUTF8(tr(STR_TIMER_ACTIVE), 160, 85, MC_DATUM, 1, COL_AMBER);
        return;
    }

    int h = remaining / 3600;
    int m = (remaining % 3600) / 60;
    int sec = remaining % 60;
    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", h, m, sec);

    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(COL_AMBER, COL_BLACK);
    spr.drawString(buf, 160, 70, 7);

    int totalSec = 0;
    uint64_t utcEp = getCurrentEpoch();
    if (utcEp >= MIN_UNIX_TIME_64) {
        uint64_t localEp = getLocalEpoch(utcEp);
        struct tm* t = gmtime64(&localEp);
        if (t) {
            int cur = t->tm_hour * 3600 + t->tm_min * 60 + t->tm_sec;
            for (int s = 0; s < 8; s++) {
                if (!relayConfigs[ch].schedule.enabled[s]) continue;
                if (!isSingleScheduleSlotActive(utcEp, t->tm_wday, t->tm_mday, t->tm_mon, cur,
                                                 relayConfigs[ch].schedule, s)) continue;
                int startS = relayConfigs[ch].schedule.startHour[s] * 3600 +
                             relayConfigs[ch].schedule.startMinute[s] * 60 +
                             relayConfigs[ch].schedule.startSecond[s];
                int stopS = relayConfigs[ch].schedule.stopHour[s] * 3600 +
                            relayConfigs[ch].schedule.stopMinute[s] * 60 +
                            relayConfigs[ch].schedule.stopSecond[s];
                if (startS == stopS || (relayConfigs[ch].schedule.monthMask[s] & 0x8000)) { totalSec = 0; break; }
                if (startS < stopS) totalSec = stopS - startS;
                else totalSec = (24 * 3600 - startS) + stopS;
                break;
            }
        }
    }

    int barX = 20, barY = 115, barW = 280, barH = 12;
    spr.fillRect(barX, barY, barW, barH, COL_DGREY);
    if (totalSec > 0) {
        int elapsed = totalSec - remaining;
        if (elapsed < 0) elapsed = 0;
        if (elapsed > totalSec) elapsed = totalSec;
        int fillW = (elapsed * barW) / totalSec;
        spr.fillRect(barX, barY, fillW, barH, chCol);
    }

    drawUTF8(tr(STR_COUNTDOWN), 160, 150, MC_DATUM, 0, COL_GREY);
}

void drawBigManual(uint8_t ch, bool on) {
    spr.fillSprite(COL_BLACK);
    drawStatusDots();
    uint16_t chCol = channelColor(ch);
    spr.fillRect(0, 0, 6, 170, chCol);

    drawUTF8(relayConfigs[ch].name, 160, 20, TC_DATUM, 1, COL_WHITE);

    drawUTF8(tr(on ? STR_ON : STR_OFF), 160, 88, MC_DATUM, 2, on ? COL_GREEN : COL_RED);

    const char* modeText = tr(STR_AUTO_MODE);
    if (buttonOverrideOn[ch])                 modeText = tr(STR_BTN_ON);
    else if (buttonForceOff[ch])              modeText = tr(STR_BTN_OFF);
    else if (relayConfigs[ch].manualOverride) modeText = tr(STR_MANUAL_MODE);
    drawUTF8(modeText, 160, 160, BC_DATUM, 0, COL_GREY);
}

void drawConditionNotMet(uint8_t ch) {
    spr.fillSprite(COL_BLACK);
    drawStatusDots();
    uint16_t chCol = channelColor(ch);
    spr.fillRect(0, 0, 6, 170, chCol);

    drawUTF8(relayConfigs[ch].name, 160, 20, TC_DATUM, 1, COL_WHITE);

    drawUTF8(tr(STR_COND_L1), 160, 75, MC_DATUM, 1, COL_RED);
    drawUTF8(tr(STR_COND_L2), 160, 105, MC_DATUM, 1, COL_RED);

    drawUTF8(tr(STR_CANT_ON), 160, 155, BC_DATUM, 0, COL_GREY);
}

void drawMultiManualList() {
    spr.fillSprite(COL_BLACK);
    drawStatusDots();

    drawUTF8(tr(STR_CH_ON), 16, 8, TL_DATUM, 1, COL_WHITE);

    int y = 45;
    for (int i = 0; i < gpioConfig.count && y <= 150; i++) {
        if ((relayConfigs[i].manualOverride && relayConfigs[i].manualState) || buttonOverrideOn[i]) {
            spr.fillRect(0, y - 2, 6, 22, channelColor(i));
            drawUTF8(relayConfigs[i].name, 16, y, TL_DATUM, 0, COL_WHITE);
            y += 26;
        }
    }
}

static uint8_t dispSel[48];          // 1 = show this sensor on the display

// Collects up to 12 ticked, visible, connected sensors (3 pages of 4)
int dispList(int* out) {
    int n = 0;
    for (int i = 0; i < 48 && n < 12; i++)
        if (dispSel[i] && !sensors[i].hidden && !isnan(getSensorValue(i))) out[n++] = i;
    return n;
}

int sensorPageCount() {
    int list[12];
    return (dispList(list) + 3) / 4;
}

void drawSensorPage(int page) {
    int list[12], n = dispList(list);
    uint8_t oldDatum = spr.getTextDatum();
    spr.fillSprite(TFT_BLACK);
    for (int row = 0; row < 4 && page * 4 + row < n; row++) {
        int i = list[page * 4 + row], y = 10 + row * 42;
        float v = getSensorValue(i);
        char txt[24];
        if (i < 16) snprintf(txt, sizeof(txt), "%s", v > 0.5f ? tr(STR_HIGH) : tr(STR_LOW));
        else snprintf(txt, sizeof(txt), fabs(v) >= 100 ? "%.0f %s" : "%.1f %s", v, sensors[i].unit);
        drawUTF8(sensors[i].name, 6, y, TL_DATUM, 1, TFT_WHITE);
        drawUTF8(txt, 314, y, TR_DATUM, 1, TFT_GREEN);
    }
    spr.setTextDatum(oldDatum);
}


void registerDisplaySensors() {
    for (int i = 0; i < 48; i++) dispSel[i] = i >= 16;      // ON/OFF contacts start unticked
    fs::File f = LittleFS.open("/disp.bin", "r");
    if (f) { if (f.size() == sizeof(dispSel)) f.read(dispSel, sizeof(dispSel)); f.close(); }

    server.on("/api/display-sensors", HTTP_GET, []() {
        if (!ensureAuth()) return;
        char s[49];
        for (int i = 0; i < 48; i++) s[i] = dispSel[i] ? '1' : '0';
        s[48] = 0;
        server.send(200, "text/plain", s);
    });
    server.on("/api/display-sensors", HTTP_POST, []() {
        if (!ensureAuth()) return;
        int i = server.arg("i").toInt();
        if (i < 0 || i >= 48) { server.send(400, "text/plain", "bad"); return; }
        dispSel[i] = server.arg("v").toInt() ? 1 : 0;
        fs::File out = LittleFS.open("/disp.bin", "w");
        if (out) { out.write(dispSel, sizeof(dispSel)); out.close(); }
        server.send(200, "text/plain", "ok");
    });
}

// Loads the ticked sensors and adds the web addresses for the checkboxes
// =============================================================================
//  TOUCHSCREEN (CST816 on the T-Display S3 Touch, skipped if not fitted)
// =============================================================================
#define TOUCH_SDA   18
#define TOUCH_SCL   17
#define TOUCH_RST   21
#define TOUCH_ADDR  0x15
#define SWIPE_LEFT_IS_NEXT  true          // set false if swiping goes the wrong way
#define TOUCH_RESUME_MS     60000UL
#define SWIPE_PIXELS        15            // more movement than this is not a tap
#define RELEASE_MS          60            // finger must be gone this long to count as lifted
#define TAP_MIN_MS          30            // shorter contacts are ignored
#define HOLD_START_MS       150           // wait this long so a swipe is not a press

enum { HOLD_CLOCK, HOLD_SENSOR, HOLD_RELAY, HOLD_COUNTDOWN };
static bool     touchFound   = false;
static bool     touchStopped = false;     // rotation stopped
static uint8_t  holdType = HOLD_CLOCK, holdArg = 0;
static unsigned long lastTouchAt = 0;
static uint8_t  sensorPage = 0;           // rotation: 0 = none, 1..3

// roll on from the page that is on the screen
static void resumeRolling(unsigned long now) {
    touchStopped = false;
    sensorPage = 0;
    rotationStep = 0;                     // clock
    if (holdType >= HOLD_RELAY) rotationStep = holdArg + 1;
    if (holdType == HOLD_SENSOR) {
        sensorPage = holdArg;             // then the relays, as usual
        for (int r = 0; r < gpioConfig.count; r++)
            if (!isRelayHidden(r)) { rotationStep = r + 1; break; }
    }
    rotationStepStart = now;
    drawnScreen = 255;                    // redraw: removes the STOPPED label
}

static void touchWrite(uint8_t reg, uint8_t val) {
    Wire1.beginTransmission(TOUCH_ADDR);
    Wire1.write(reg);
    Wire1.write(val);
    Wire1.endTransmission();
}

void touchInit() {
    pinMode(TOUCH_RST, OUTPUT);
    digitalWrite(TOUCH_RST, LOW);
    delay(10);
    digitalWrite(TOUCH_RST, HIGH);
    delay(60);
    Wire1.begin(TOUCH_SDA, TOUCH_SCL, 400000);
    Wire1.setTimeOut(20);
    Wire1.beginTransmission(TOUCH_ADDR);
    touchFound = Wire1.endTransmission() == 0;
    if (!touchFound) {                     // board without touch: free the pins
        Wire1.end();
        pinMode(TOUCH_RST, INPUT);
        Serial.println("No touchscreen");
        return;
    }
    touchWrite(0xFE, 0x01);                // no auto sleep
    Serial.println("Touchscreen OK");
}

// true while a finger is on the screen; x = 0..319 across the landscape display
static bool touchRead(int &x, int &up) {
    Wire1.beginTransmission(TOUCH_ADDR);
    Wire1.write(0x01);
    if (Wire1.endTransmission(false) != 0) return false;
    if (Wire1.requestFrom((uint8_t)TOUCH_ADDR, (uint8_t)6) != 6) return false;
    uint8_t d[6];
    for (int i = 0; i < 6; i++) d[i] = Wire1.read();   // gesture, fingers, xh, xl, yh, yl
    int y = ((d[4] & 0x0F) << 8) | d[5];
    if (!d[1] || y > 319) return false;
    x = 319 - y;
    up = ((d[2] & 0x0F) << 8) | d[3];
    return true;
}

// the relay's first button; -1 if no button is assigned to it
static int firstButton(int r) {
    for (int b = 0; b < 16; b++) if (btnCfg[b].r == r && !isBtnHidden(b)) return b;
    return -1;
}

// short tap on a relay without any button: plain push on / push off
static void tapPlain(int r) {
    if (btnOwner[r] >= 0 || isRelayHidden(r)) return;
    updateScheduleCache();
    startRun(r, 0);
}

static bool eventShowing() {
    return displayEventScreen != 255 && !timeHasElapsed(millis(), displayEventTimestamp, 5000);
}

// stop the rotation on whatever is on the screen now
static void holdCurrent() {
    holdType = HOLD_CLOCK;
    holdArg = 0;
    if (eventShowing()) {
        if (displayEventScreen != SCREEN_LIST) {
            holdType = displayEventScreen == SCREEN_COUNTDOWN ? HOLD_COUNTDOWN : HOLD_RELAY;
            holdArg = displayEventChannel;
        }
        displayEventScreen = 255;
    } else if (drawnScreen == 200) {
        holdType = HOLD_SENSOR;
        holdArg = drawnArg;                // page 1..3
    } else if (drawnScreen >= 1 && drawnScreen <= 16) {
        holdType = HOLD_RELAY;
        holdArg = drawnScreen - 1;
    }
    touchStopped = true;
    drawnScreen = 255;
}

// order of the pages: clock, sensor pages, visible relays
static void swipePage(int step) {
    uint8_t type[20], arg[20];
    int n = 0, cur = 0;
    type[n] = HOLD_CLOCK; arg[n++] = 0;
    int pages = sensorPageCount();
    for (int p = 1; p <= pages; p++) { type[n] = HOLD_SENSOR; arg[n++] = p; }
    for (int r = 0; r < gpioConfig.count && n < 20; r++)
        if (!isRelayHidden(r)) { type[n] = HOLD_RELAY; arg[n++] = r; }
    uint8_t t = holdType == HOLD_COUNTDOWN ? HOLD_RELAY : holdType;
    for (int i = 0; i < n; i++) if (type[i] == t && arg[i] == holdArg) cur = i;
    cur = (cur + step + n) % n;
    holdType = type[cur];
    holdArg = arg[cur];
    displayEventScreen = 255;
    drawnScreen = 255;
}

void touchTick() {
    if (!touchFound) return;
    static unsigned long lastPoll = 0, downAt = 0;
    static bool down = false, swiped = false, used = false;
    static int startX = 0, lastX = 0, startY = 0, held = -1;
    static unsigned long lastSeen = 0;
    unsigned long now = millis();
    if (now - lastPoll < 10) return;
    lastPoll = now;
    int x = 0, y = 0;
    bool touching = touchRead(x, y);
    if (!pageVisited && nothingConnected()) return;     // start screen
    if (mcpListShowing && !down) return;                // no touching what is not visible

    if (touching) {
        lastTouchAt = now;
        lastSeen = now;
        if (!down) {
            down = true; swiped = false; used = false; held = -1;
            downAt = now;
            startX = lastX = x;
            startY = y;
            if (!touchStopped) { holdCurrent(); used = true; }   // first touch only stops
            return;
        }
        lastX = x;
        if (!swiped && (abs(x - startX) > SWIPE_PIXELS || abs(y - startY) > SWIPE_PIXELS)) {
            swiped = true;
            if (held >= 0) { btnCancel(held); held = -1; }
        }
        // ON while pressed and long press need the finger forwarded while it is down
        if (!swiped && !used && held < 0 && holdType == HOLD_RELAY && now - downAt >= HOLD_START_MS
            && !(eventShowing() && displayEventChannel != holdArg)) {
            int b = firstButton(holdArg);
            if (b >= 0 && (btnCfg[b].sa == 1 || (btnCfg[b].la != 5 && btnCfg[b].lt != NO_LONG))) {
                held = b;
                btnInput(b, true, 2);
                btnDownAt[b] = downAt;
            }
        }
        return;
    }

    if (down) {                                          // finger lifted
        if (now - lastSeen < RELEASE_MS) return;         // just a missed reading
        down = false;
        if (held >= 0) { btnInput(held, false, 2); held = -1; }
        else if (swiped) {
            if (!used && abs(lastX - startX) > SWIPE_PIXELS) swipePage((lastX < startX) == SWIPE_LEFT_IS_NEXT ? 1 : -1);
        } else if (!used && lastSeen - downAt >= TAP_MIN_MS) {
            if (eventShowing() && (displayEventScreen == SCREEN_LIST || holdType != HOLD_RELAY
                                   || displayEventChannel != holdArg)) {
                displayEventScreen = 255;                // first close another message
                drawnScreen = 255;
            } else if (holdType == HOLD_RELAY) {
                int b = firstButton(holdArg);
                if (b < 0) tapPlain(holdArg);
                else { btnInput(b, true, 2); btnInput(b, false, 2); }
            } else {
                resumeRolling(now);                      // roll again
            }
        }
        return;
    }

    if (touchStopped && now - lastTouchAt >= TOUCH_RESUME_MS) {
        for (int b = 0; b < 16; b++) if (btnDown[b]) return;   // something is held
        resumeRolling(now);
    }
}

// draws the page the user stopped on
// sends the picture to the screen, with the AM2320 message on top if needed
static void pushScreen() {
    if (amError) {
        spr.fillRect(0, 150, 320, 20, TFT_RED);
        drawUTF8(tr(STR_AMFAIL), 160, 160, MC_DATUM, 0, TFT_WHITE);
    }
    spr.pushSprite(0, 0);
}

static void drawHeldPage(unsigned long now) {
    if ((holdType >= HOLD_RELAY && isRelayHidden(holdArg)) ||
        (holdType == HOLD_SENSOR && holdArg > sensorPageCount())) { holdType = HOLD_CLOCK; holdArg = 0; }
    if (drawnScreen == 202 && !timeHasElapsed(now, lastRedrawAt, 500)) return;
    drawnScreen = 202;
    lastRedrawAt = now;
    if (holdType == HOLD_CLOCK)          drawClock();
    else if (holdType == HOLD_SENSOR)    drawSensorPage(holdArg - 1);
    else if (holdType == HOLD_COUNTDOWN) drawTimerCountdown(holdArg);
    else                                 drawChannelSetting(holdArg);
    spr.fillRect(298, 150, 4, 14, COL_GREY);             // pause mark
    spr.fillRect(306, 150, 4, 14, COL_GREY);
    pushScreen();
}

// red page: the MCP boards that are in use but do not answer
static void drawMcpList() {
    spr.fillSprite(TFT_RED);
    drawUTF8(tr(STR_NOCONN), 160, 24, MC_DATUM, 1, TFT_WHITE);
    int y = 70;
    for (int i = 0; i < 3; i++)
        if (mcpMissing & (1 << i)) { drawUTF8(tr(STR_MCP1 + i), 160, y, MC_DATUM, 1, TFT_WHITE); y += 32; }
}

void displayTick() {
    if (!displayReady) return;
    unsigned long now = millis();

    // missing MCP boards: the red list for 4 s, then the normal screen for 4 s
    if (mcpMissing && (now / 4000) % 2 == 0) {
        if (drawnScreen != 203 || drawnArg != mcpMissing) {
            drawnScreen = 203; drawnArg = mcpMissing;
            drawMcpList(); pushScreen();
        }
        mcpListShowing = true;
        rotationStepStart = now;             // the rotation waits
        return;
    }
    if (mcpListShowing) { mcpListShowing = false; drawnScreen = 255; }

    if (!pageVisited && nothingConnected()) {
        if (drawnScreen != 201) { drawnScreen = 201; drawStartScreen(); pushScreen(); }
        return;
    }

    // 1. Active transient event → show for 5s
    if (displayEventScreen != 255 && !timeHasElapsed(now, displayEventTimestamp, 5000)) {
        uint8_t wantScreen = displayEventScreen;
        uint8_t wantArg = displayEventChannel;
        static unsigned long lastCountdownTick = 0;
        bool needRedraw = (drawnScreen != wantScreen || drawnArg != wantArg);
        if (wantScreen == SCREEN_COUNTDOWN && timeHasElapsed(now, lastCountdownTick, 500)) {
            needRedraw = true;
            lastCountdownTick = now;
        }
        if (needRedraw) {
            drawnScreen = wantScreen;
            drawnArg = wantArg;
            switch (wantScreen) {
                case SCREEN_COUNTDOWN: drawTimerCountdown(wantArg); break;
                case SCREEN_BIG_ON:    drawBigManual(wantArg, true); break;
                case SCREEN_BIG_OFF:   drawBigManual(wantArg, false); break;
                case SCREEN_LIST:      drawMultiManualList(); break;
                case SCREEN_COND_FAIL: drawConditionNotMet(wantArg); break;
            }
            pushScreen();
        }
        rotationStep = 0;
        rotationStepStart = now;
        return;
    }

    // 2. Rotation
    if (touchStopped) { drawHeldPage(now); return; }
    if (sensorPage) {
        int pages = sensorPageCount();
        if (sensorPage <= pages && !timeHasElapsed(now, rotationStepStart, 4000)) {
            if (drawnScreen != 200 || drawnArg != sensorPage || timeHasElapsed(now, lastRedrawAt, 1000)) {
                drawnScreen = 200;
                drawnArg = sensorPage;
                lastRedrawAt = now;
                drawSensorPage(sensorPage - 1);
                pushScreen();
            }
            return;
        }
        rotationStepStart = now;
        if (sensorPage < pages) { sensorPage++; return; }
        sensorPage = 0;              // continue with the relays
    }

    uint8_t curScreen;
    uint8_t curArg;
    unsigned long refreshMs;
    if (rotationStep == 0) {
        curScreen = 0;
        curArg = 0;
        refreshMs = 1000;
    } else {
        curArg = rotationStep - 1;
        if (curArg >= gpioConfig.count) {
            rotationStep = 0;
            rotationStepStart = now;
            return;
        }
        curScreen = 1 + curArg;
        refreshMs = 0;
    }

    bool needRedraw = false;
    if (drawnScreen != curScreen || drawnArg != curArg) needRedraw = true;
    else if (refreshMs > 0 && timeHasElapsed(now, lastRedrawAt, refreshMs)) needRedraw = true;
    if (needRedraw) {
        drawnScreen = curScreen;
        drawnArg = curArg;
        lastRedrawAt = now;
        if (curScreen == 0) drawClock();
        else drawChannelSetting(curArg);
        pushScreen();
    }

    if (rotationStep == 0) {
        if (timeHasElapsed(now, rotationStepStart, 6000)) {
            rotationStep = 1;
            sensorPage = 1;
            while (rotationStep <= gpioConfig.count && isRelayHidden(rotationStep - 1)) rotationStep++;
            if (rotationStep > gpioConfig.count) rotationStep = 0;
            rotationStepStart = now;
        }
    } else {
        if (timeHasElapsed(now, rotationStepStart, 3000)) {
            rotationStep++;
            while (rotationStep <= gpioConfig.count && isRelayHidden(rotationStep - 1)) rotationStep++;
            rotationStepStart = now;
            if (rotationStep > gpioConfig.count) rotationStep = 0;
        }
    }
}

// =============================================================================
//  SENSOR SERIAL DEBUG (temporary - Phase 1a)
// =============================================================================
void printSensorStatus() {
    static unsigned long lastPrint = 0;
    if (!timeHasElapsed(millis(), lastPrint, 5000)) return;
    lastPrint = millis();
    uint16_t raw = mcp3ReadAll();
    Serial.print("MCP3 sensors: A[");
    for (int i = 0; i < 8; i++) Serial.print((raw >> i) & 1 ? 'H' : 'L');
    Serial.print("] B[");
    for (int i = 8; i < 16; i++) Serial.print((raw >> i) & 1 ? 'H' : 'L');
    Serial.println("]");
}

// =============================================================================
//  SENSOR CONFIG
// =============================================================================
void initSensorDefaults(int idx) {
    if (idx >= MAX_SENSORS) return;
    memset(&sensors[idx], 0, sizeof(SensorConfig));
    sensors[idx].hidden = false;
    sensors[idx].magic = SENSOR_MAGIC;

    if (idx < 16) {
        // MCP3 digital 0-15
        sensors[idx].type = SENSOR_TYPE_MCP3;
        sensors[idx].pin = idx;
        snprintf(sensors[idx].name, 16, "Sensor I2C %d", idx + 1);
        sensors[idx].rawLow = 0.0f; sensors[idx].rawHigh = 1.0f;
        sensors[idx].scaledLow = 0.0f; sensors[idx].scaledHigh = 1.0f;
        sensors[idx].unit[0] = '\0';
    } else if (idx == SENSOR_BASE_BME280_T) {
        sensors[idx].type = SENSOR_TYPE_BME280_T; sensors[idx].pin = 0;
        snprintf(sensors[idx].name, 16, "Sensor I2C 17");
        sensors[idx].rawLow = -40.0f; sensors[idx].rawHigh = 85.0f;
        sensors[idx].scaledLow = -40.0f; sensors[idx].scaledHigh = 85.0f;
        snprintf(sensors[idx].unit, 8, "C");
    } else if (idx == SENSOR_BASE_BME280_H) {
        sensors[idx].type = SENSOR_TYPE_BME280_H; sensors[idx].pin = 0;
        snprintf(sensors[idx].name, 16, "Sensor I2C 18");
        sensors[idx].rawLow = 0.0f; sensors[idx].rawHigh = 100.0f;
        sensors[idx].scaledLow = 0.0f; sensors[idx].scaledHigh = 100.0f;
        snprintf(sensors[idx].unit, 8, "%");
    } else if (idx == SENSOR_BASE_BME280_P) {
        sensors[idx].type = SENSOR_TYPE_BME280_P; sensors[idx].pin = 0;
        snprintf(sensors[idx].name, 16, "Sensor I2C 19");
        sensors[idx].rawLow = 300.0f; sensors[idx].rawHigh = 1100.0f;
        sensors[idx].scaledLow = 300.0f; sensors[idx].scaledHigh = 1100.0f;
        snprintf(sensors[idx].unit, 8, "hPa");
    } else if (idx == SENSOR_BASE_BH1750) {
        sensors[idx].type = SENSOR_TYPE_BH1750; sensors[idx].pin = 0;
        snprintf(sensors[idx].name, 16, "Sensor I2C 20");
        sensors[idx].rawLow = 0.0f; sensors[idx].rawHigh = 65535.0f;
        sensors[idx].scaledLow = 0.0f; sensors[idx].scaledHigh = 65535.0f;
        snprintf(sensors[idx].unit, 8, "lx");
    } else if (idx >= SENSOR_BASE_ADS1115 && idx < SENSOR_BASE_ADS1115 + 12) {
        sensors[idx].type = SENSOR_TYPE_ADS1115;
        sensors[idx].pin = idx - SENSOR_BASE_ADS1115;   // 0..11
        snprintf(sensors[idx].name, 16, "Sensor I2C %d", idx + 1);
        sensors[idx].rawLow = 0.0f; sensors[idx].rawHigh = 4.096f;
        sensors[idx].scaledLow = 0.0f; sensors[idx].scaledHigh = 4.096f;
        snprintf(sensors[idx].unit, 8, "V");
    } else if (idx == SENSOR_BASE_MAX31865) {
        sensors[idx].type = SENSOR_TYPE_MAX31865; sensors[idx].pin = 0;
        snprintf(sensors[idx].name, 16, "Sensor SPI 1");
        sensors[idx].rawLow = 0.0f; sensors[idx].rawHigh = 200.0f;
        sensors[idx].scaledLow = 0.0f; sensors[idx].scaledHigh = 200.0f;
        snprintf(sensors[idx].unit, 8, "C");
    } else if (idx >= SENSOR_BASE_MCP3008 && idx < SENSOR_BASE_MCP3008 + 8) {
        sensors[idx].type = SENSOR_TYPE_MCP3008;
        sensors[idx].pin = idx - SENSOR_BASE_MCP3008;   // 0..7
        snprintf(sensors[idx].name, 16, "Sensor SPI %d", idx - SENSOR_BASE_MCP3008 + 2);
        sensors[idx].rawLow = 0.0f; sensors[idx].rawHigh = 3.3f;
        sensors[idx].scaledLow = 0.0f; sensors[idx].scaledHigh = 3.3f;
        snprintf(sensors[idx].unit, 8, "V");
    } else if (idx == SENSOR_BASE_BME2_T) {
        sensors[idx].type = SENSOR_TYPE_BME2_T; sensors[idx].pin = 0;
        snprintf(sensors[idx].name, 16, "Temp 2");
        sensors[idx].rawLow = -40.0f; sensors[idx].rawHigh = 85.0f;
        sensors[idx].scaledLow = -40.0f; sensors[idx].scaledHigh = 85.0f;
        snprintf(sensors[idx].unit, 8, "C");
    } else if (idx == SENSOR_BASE_BME2_H) {
        sensors[idx].type = SENSOR_TYPE_BME2_H; sensors[idx].pin = 0;
        snprintf(sensors[idx].name, 16, "Humidity 2");
        sensors[idx].rawLow = 0.0f; sensors[idx].rawHigh = 100.0f;
        sensors[idx].scaledLow = 0.0f; sensors[idx].scaledHigh = 100.0f;
        snprintf(sensors[idx].unit, 8, "%");
    } else if (idx == SENSOR_BASE_AM_T) {
        sensors[idx].type = SENSOR_TYPE_AM_T; sensors[idx].pin = 0;
        snprintf(sensors[idx].name, 16, "Temp 3");
        sensors[idx].rawLow = -40.0f; sensors[idx].rawHigh = 80.0f;
        sensors[idx].scaledLow = -40.0f; sensors[idx].scaledHigh = 80.0f;
        snprintf(sensors[idx].unit, 8, "C");
    } else if (idx == SENSOR_BASE_AM_H) {
        sensors[idx].type = SENSOR_TYPE_AM_H; sensors[idx].pin = 0;
        snprintf(sensors[idx].name, 16, "Humidity 3");
        sensors[idx].rawLow = 0.0f; sensors[idx].rawHigh = 100.0f;
        sensors[idx].scaledLow = 0.0f; sensors[idx].scaledHigh = 100.0f;
        snprintf(sensors[idx].unit, 8, "%");
    } else {
        // spare 45-47
        sensors[idx].type = SENSOR_TYPE_MCP3;
        sensors[idx].pin = idx;
        snprintf(sensors[idx].name, 16, "Spare %d", idx + 1);
        sensors[idx].hidden = true;
        sensors[idx].rawLow = 0.0f; sensors[idx].rawHigh = 1.0f;
        sensors[idx].scaledLow = 0.0f; sensors[idx].scaledHigh = 1.0f;
        sensors[idx].unit[0] = '\0';
    }
}

void loadSensorConfigs() {
    preferences.begin(NVS_NAMESPACE, true);
    size_t len = preferences.getBytes("sensors", sensors, sizeof(SensorConfig) * MAX_SENSORS);
    preferences.end();
    if (len == sizeof(SensorConfig) * MAX_SENSORS) {
        bool valid = true;
        for (int i = 0; i < MAX_SENSORS; i++) {
            if (sensors[i].magic != SENSOR_MAGIC) { valid = false; break; }
        }
        if (valid) {
            if (sensors[SENSOR_BASE_AM_T].type != SENSOR_TYPE_AM_T) {     // spare before
                initSensorDefaults(SENSOR_BASE_AM_T);
                initSensorDefaults(SENSOR_BASE_AM_H);
                saveSensorConfigs();
            }
            // in older versions the second BME280 places were spare
            if (sensors[SENSOR_BASE_BME2_T].type != SENSOR_TYPE_BME2_T) {
                initSensorDefaults(SENSOR_BASE_BME2_T);
                initSensorDefaults(SENSOR_BASE_BME2_H);
                saveSensorConfigs();
            }
            return;
        }
        for (int i = 0; i < MAX_SENSORS; i++) initSensorDefaults(i);
        saveSensorConfigs();
        return;
    }
    if (len == sizeof(SensorConfig) * 16) {
        // Migrate from old 16-sensor format: slots 0-15 are valid
        bool oldValid = true;
        for (int i = 0; i < 16; i++) {
            if (sensors[i].magic != SENSOR_MAGIC) { oldValid = false; break; }
        }
        if (!oldValid) {
            for (int i = 0; i < 16; i++) initSensorDefaults(i);
        }
        for (int i = 16; i < MAX_SENSORS; i++) initSensorDefaults(i);
        saveSensorConfigs();
        Serial.println("Sensor config migrated from 16 to 48 slots");
        return;
    }
    for (int i = 0; i < MAX_SENSORS; i++) initSensorDefaults(i);
    saveSensorConfigs();
}

void saveSensorConfigs() {
    preferences.begin(NVS_NAMESPACE, false);
    preferences.putBytes("sensors", sensors, sizeof(SensorConfig) * MAX_SENSORS);
    preferences.end();
}

// =============================================================================
//  SENSOR DRIVERS
// =============================================================================
Adafruit_BME280    bme280;
bool               bme280Present = false;
Adafruit_BME280    bme280b;                 // second BME280
bool               bme280bPresent = false;
static uint8_t     bmeAddr = 0x76;          // address of the first one, the second uses the other
static bool i2cAnswers(uint8_t addr);

// true if this BME280 answers; starts it when it was just plugged in
static bool bmeReady(Adafruit_BME280& dev, bool& ok, uint8_t addr) {
    if (!i2cAnswers(addr)) { ok = false; return false; }
    if (!ok) ok = dev.begin(addr);
    return ok;
}

Adafruit_ADS1115   ads1115_dev[3];
bool               ads1115Present[3] = {false, false, false};

BH1750             bh1750;
bool               bh1750Present = false;

Adafruit_MAX31865  max31865(MAX31865_CS);
bool               max31865Present = false;

Adafruit_MCP3008   mcp3008;
bool               mcp3008Present = false;

static float         sensorCache[MAX_SENSORS];
static unsigned long sensorCacheTime[MAX_SENSORS];

void initSensorDrivers() {
    // SPI bus for MAX31865 + MCP3008
    SPI.begin(SPI_SCK_PIN, SPI_MISO_PIN, SPI_MOSI_PIN, -1);

    // BME280 on I2C: the first one keeps its address (0x76 or 0x77), so the two can never swap
    preferences.begin(NVS_NAMESPACE, true);
    uint8_t saved = preferences.getUChar("bme1", 0);
    preferences.end();
    if (saved == 0x76 || saved == 0x77) bmeAddr = saved;
    else if (i2cAnswers(0x76) || i2cAnswers(0x77)) {
        bmeAddr = i2cAnswers(0x76) ? 0x76 : 0x77;
        preferences.begin(NVS_NAMESPACE, false);
        preferences.putUChar("bme1", bmeAddr);
        preferences.end();
    }
    bool first  = bmeReady(bme280,  bme280Present,  bmeAddr);
    bool second = bmeReady(bme280b, bme280bPresent, bmeAddr ^ 1);   // 0x76 <-> 0x77
    Serial.printf("BME280 #1 at 0x%02X %s, #2 at 0x%02X %s\n",
                  bmeAddr, first ? "OK" : "not found", bmeAddr ^ 1, second ? "OK" : "not found");

    // ADS1115 at 0x48, 0x49, 0x4A
    const uint8_t adsAddrs[3] = {0x48, 0x49, 0x4A};
    for (int i = 0; i < 3; i++) {
        if (ads1115_dev[i].begin(adsAddrs[i])) {
            ads1115_dev[i].setGain(GAIN_ONE);   // ±4.096 V
            ads1115Present[i] = true;
            Serial.printf("ADS1115 #%d OK at 0x%02X\n", i + 1, adsAddrs[i]);
        } else {
            ads1115Present[i] = false;
            Serial.printf("ADS1115 #%d not found at 0x%02X\n", i + 1, adsAddrs[i]);
        }
    }

    // BH1750 at 0x23
    if (bh1750.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, 0x23)) {
        bh1750Present = true;
        Serial.println("BH1750 OK at 0x23");
    } else {
        bh1750Present = false;
        Serial.println("BH1750 not found");
    }

    // MAX31865 (PT100, 3-wire default; change if 2/4-wire)
    if (max31865.begin(MAX31865_3WIRE)) {
        max31865Present = true;
        Serial.println("MAX31865 OK");
    } else {
        max31865Present = false;
        Serial.println("MAX31865 not found");
    }

    // MCP3008
    mcp3008.begin(MCP3008_CS);
    mcp3008Present = true;   // Adafruit lib has no detection; assume present
    Serial.println("MCP3008 initialized");

    preferences.begin(NVS_NAMESPACE, true);
    amOn = preferences.getString("am_on", "0") == "1";
    preferences.end();
    pinMode(AM_PIN, INPUT_PULLUP);

    memset(sensorCacheTime, 0, sizeof(sensorCacheTime));
}

// true if the sensor's chip still answers (analog inputs themselves cannot be detected)
static bool i2cAnswers(uint8_t addr) {
    Wire.beginTransmission(addr);
    return Wire.endTransmission() == 0;
}

// =============================================================================
//  AM2320 in single-wire mode on AM_PIN (SCL of the sensor to GND)
// =============================================================================
bool  amOn = false, amError = false;
static float   amTemp = NAN, amHum = NAN;
static uint8_t amFails = 0;

// waits while the line stays at "level"; false if that takes too long
static bool amWait(int level, uint32_t maxUs) {
    uint32_t start = micros();
    while (digitalRead(AM_PIN) == level) if (micros() - start > maxUs) return false;
    return true;
}

static bool amRead(float& t, float& h) {
    uint8_t d[5] = {0};
    pinMode(AM_PIN, OUTPUT);                 // start signal
    digitalWrite(AM_PIN, LOW);
    delayMicroseconds(1200);
    pinMode(AM_PIN, INPUT_PULLUP);
    delayMicroseconds(10);
    noInterrupts();                          // about 5 ms, the bits are timed
    bool ok = amWait(HIGH, 100) && amWait(LOW, 120) && amWait(HIGH, 120);
    for (int i = 0; ok && i < 40; i++) {
        ok = amWait(LOW, 100);
        uint32_t start = micros();
        ok = ok && amWait(HIGH, 120);
        if (micros() - start > 45) d[i / 8] |= 0x80 >> (i % 8);   // long pulse = 1
    }
    interrupts();
    if (!ok || (uint8_t)(d[0] + d[1] + d[2] + d[3]) != d[4]) return false;
    float hum  = ((d[0] << 8) | d[1]) / 10.0f;
    float temp = (((d[2] & 0x7F) << 8) | d[3]) / 10.0f;
    if (d[2] & 0x80) temp = -temp;
    if (hum > 100.0f || temp > 85.0f || (hum == 0.0f && temp == 0.0f)) return false;
    t = temp; h = hum;
    return true;
}

static void amTick() {
    static unsigned long last = 0;
    if (!amOn || millis() - last < 3000) return;
    last = millis();
    float t, h;
    if (amRead(t, h)) {
        amTemp = t; amHum = h; amFails = 0;
        if (amError) { amError = false; drawnScreen = 255; }
        return;
    }
    if (amFails < 3) amFails++;
    if (amFails >= 3) {                      // three times in a row: report it
        amTemp = amHum = NAN;
        if (!amError) { amError = true; drawnScreen = 255; Serial.println("AM2320 not answering"); }
    }
}

static void amSend() {
    server.send(200, "application/json",
                String("{\"on\":") + (amOn ? "true" : "false") + ",\"error\":" + (amError ? "true" : "false") + "}");
}

static void amSet() {
    amOn = server.arg("on") == "1";
    amError = false; amFails = 0; amTemp = amHum = NAN; drawnScreen = 255;
    preferences.begin(NVS_NAMESPACE, false);
    preferences.putString("am_on", amOn ? "1" : "0");
    preferences.end();
    amSend();
}

static bool sensorAnswers(const SensorConfig& s) {
    static bool bhLost = false;                    // set up again after re-plugging
    switch (s.type) {
        case SENSOR_TYPE_MCP3:
            return i2cAnswers(MCP3_I2C_ADDR);
        case SENSOR_TYPE_BME280_T:
        case SENSOR_TYPE_BME280_H:
        case SENSOR_TYPE_BME280_P:
            return bmeReady(bme280, bme280Present, bmeAddr);
        case SENSOR_TYPE_BME2_T:
        case SENSOR_TYPE_BME2_H:
            return bmeReady(bme280b, bme280bPresent, bmeAddr ^ 1);
        case SENSOR_TYPE_AM_T:
        case SENSOR_TYPE_AM_H:
            return amOn && !isnan(amTemp);
        case SENSOR_TYPE_BH1750:
            if (!bh1750Present) return false;
            if (!i2cAnswers(0x23)) { bhLost = true; return false; }
            if (bhLost) bhLost = !bh1750.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, 0x23);
            return !bhLost;
        case SENSOR_TYPE_ADS1115:
            return s.pin < 12 && i2cAnswers(0x48 + s.pin / 4);
        case SENSOR_TYPE_MAX31865:
            if (!max31865Present) return false;
            if (max31865.readFault()) { max31865.clearFault(); return false; }   // broken or shorted PT100
            return true;
        default:
            return true;
    }
}

float readSensorRaw(int idx) {
    if (idx < 0 || idx >= MAX_SENSORS) return NAN;
    const SensorConfig& s = sensors[idx];
    if (!sensorAnswers(s)) return NAN;

    switch (s.type) {
        case SENSOR_TYPE_MCP3:
            if (!mcp3Present) return NAN;
            return ((mcp3CachedRaw >> s.pin) & 1) ? 1.0f : 0.0f;

        case SENSOR_TYPE_BME280_T:
            if (!bme280Present) return NAN;
            return bme280.readTemperature();
        case SENSOR_TYPE_BME280_H:
            if (!bme280Present) return NAN;
            return bme280.readHumidity();
        case SENSOR_TYPE_BME280_P:
            if (!bme280Present) return NAN;
            return bme280.readPressure() / 100.0f;   // Pa -> hPa
        case SENSOR_TYPE_BME2_T:
            return bme280b.readTemperature();
        case SENSOR_TYPE_BME2_H:
            return bme280b.readHumidity();
        case SENSOR_TYPE_AM_T:
            return amTemp;
        case SENSOR_TYPE_AM_H:
            return amHum;

        case SENSOR_TYPE_BH1750:
            if (!bh1750Present) return NAN;
            return bh1750.readLightLevel();

        case SENSOR_TYPE_ADS1115: {
            if (s.pin >= 12) return NAN;
            int dev = s.pin / 4;
            int ch  = s.pin % 4;
            if (!ads1115Present[dev]) return NAN;
            int16_t counts = ads1115_dev[dev].readADC_SingleEnded(ch);
            return ads1115_dev[dev].computeVolts(counts);
        }

        case SENSOR_TYPE_MAX31865:
            if (!max31865Present) return NAN;
            return max31865.temperature(100.0, 430.0);   // PT100, RREF=430

        case SENSOR_TYPE_MCP3008:
            if (!mcp3008Present) return NAN;
            return mcp3008.readADC(s.pin) * 3.3f / 1023.0f;
    }
    return NAN;
}

float getSensorValue(int idx) {
    if (idx < 0 || idx >= MAX_SENSORS) return NAN;
    unsigned long now = millis();
    if (sensorCacheTime[idx] == 0 ||
        timeHasElapsed(now, sensorCacheTime[idx], 1000UL)) {
        sensorCache[idx] = readSensorRaw(idx);
        sensorCacheTime[idx] = now;
    }
    return sensorCache[idx];
}

// =============================================================================
//  BUTTON NAME STORAGE
// =============================================================================
void initButtonNameDefaults() {
    for (int i = 0; i < 16; i++) {
        snprintf(buttonNameStore.names[i], 16, "Button %d", i + 1);
    }
    buttonNameStore.magic = BUTTON_NAMES_MAGIC;
}

void loadButtonNames() {
    preferences.begin(NVS_NAMESPACE, true);
    size_t len = preferences.getBytes("btnNames", &buttonNameStore, sizeof(ButtonNameStore));
    preferences.end();
    bool valid = (len == sizeof(ButtonNameStore)) && (buttonNameStore.magic == BUTTON_NAMES_MAGIC);
    if (!valid) {
        initButtonNameDefaults();
        saveButtonNames();
    }
}

void saveButtonNames() {
    preferences.begin(NVS_NAMESPACE, false);
    preferences.putBytes("btnNames", &buttonNameStore, sizeof(ButtonNameStore));
    preferences.end();
}

// =============================================================================
//  CONDITIONS STORAGE
// =============================================================================
void initConditionDefaults(int relayIdx) {
    for (int s = 0; s < 8; s++) {
        relayConditions[relayIdx].slots[s].count = 0;
        relayConditions[relayIdx].slots[s].magic = COND_MAGIC_V2;
        for (int l = 0; l < COND_LINES_MAX; l++) {
            relayConditions[relayIdx].slots[s].lines[l].enabled = 0;
            relayConditions[relayIdx].slots[s].lines[l].leftSource = 0;
            relayConditions[relayIdx].slots[s].lines[l].op = 0;
            relayConditions[relayIdx].slots[s].lines[l].rightSource = 0;
            relayConditions[relayIdx].slots[s].lines[l].rightVal1 = 0.0f;
            relayConditions[relayIdx].slots[s].lines[l].rightVal2 = 0.0f;
        }
    }
}

static uint8_t migrateConditionSourceByte(uint8_t src) {
    if (src >= COND_SRC_OLD_RELAY_CYCLES && src < COND_SRC_OLD_RELAY_CYCLES + 16) return src + 16;
    if (src >= COND_SRC_OLD_RELAY_DAYS_ON && src < COND_SRC_OLD_RELAY_DAYS_ON + 16) return src + 16;
    if (src == COND_SRC_OLD_CONSTANT) return src + 16;
    return src;
}

static void migrateConditionsToV2() {
    bool migrated = false;
    for (int r = 0; r < MAX_RELAYS; r++) {
        for (int s = 0; s < 8; s++) {
            ConditionSet& cs = relayConditions[r].slots[s];
            if (cs.magic != COND_MAGIC) continue;
            uint8_t cnt = cs.count;
            if (cnt > COND_LINES_MAX) cnt = COND_LINES_MAX;
            for (int l = 0; l < cnt; l++) {
                cs.lines[l].leftSource  = migrateConditionSourceByte(cs.lines[l].leftSource);
                cs.lines[l].rightSource = migrateConditionSourceByte(cs.lines[l].rightSource);
            }
            cs.magic = COND_MAGIC_V2;
            migrated = true;
        }
    }
    if (migrated) {
        saveConditions();
        Serial.println("Conditions migrated V1 -> V2");
    }
}

void loadConditions() {
    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS mount failed - conditions disabled");
        for (int r = 0; r < MAX_RELAYS; r++) initConditionDefaults(r);
        return;
    }
    size_t expected = sizeof(RelayConditions) * MAX_RELAYS;
    fs::File f = LittleFS.open("/conditions.bin", "r");
    if (!f || f.size() != expected) {
        if (f) f.close();
        Serial.println("Conditions file missing or wrong size - initializing defaults");
        for (int r = 0; r < MAX_RELAYS; r++) initConditionDefaults(r);
        saveConditions();
        return;
    }
    f.read((uint8_t*)relayConditions, expected);
    f.close();
    bool valid = true;
    for (int r = 0; r < MAX_RELAYS && valid; r++) {
        for (int s = 0; s < 8 && valid; s++) {
            uint16_t m = relayConditions[r].slots[s].magic;
            if (m != COND_MAGIC && m != COND_MAGIC_V2) valid = false;
        }
    }
    if (!valid) {
        Serial.println("Conditions magic mismatch - reinitializing");
        for (int r = 0; r < MAX_RELAYS; r++) initConditionDefaults(r);
        saveConditions();
    } else {
        Serial.println("Conditions loaded from LittleFS");
        migrateConditionsToV2();
    }
}

void saveConditions() {
    fs::File f = LittleFS.open("/conditions.bin", "w");
    if (!f) {
        Serial.println("Failed to open conditions file for writing");
        return;
    }
    f.write((const uint8_t*)relayConditions, sizeof(RelayConditions) * MAX_RELAYS);
    f.close();
}

// =============================================================================
//  RELAY COUNTERS STORAGE
// =============================================================================
void initRelayCounters() {
    memset(&relayCounters, 0, sizeof(RelayCounters));
    relayCounters.magic = RELAY_COUNTER_MAGIC;
}

void loadRelayCounters() {
    preferences.begin(NVS_NAMESPACE, true);
    size_t len = preferences.getBytes("relayCounters", &relayCounters, sizeof(RelayCounters));
    preferences.end();
    bool valid = (len == sizeof(RelayCounters)) && (relayCounters.magic == RELAY_COUNTER_MAGIC);
    if (!valid) {
        initRelayCounters();
        saveRelayCounters();
    }
}

void saveRelayCounters() {
    preferences.begin(NVS_NAMESPACE, false);
    preferences.putBytes("relayCounters", &relayCounters, sizeof(RelayCounters));
    preferences.end();
}

// =============================================================================
//  SENSOR CALIBRATION
// =============================================================================
float applySensorCalibration(int idx, float raw) {
    if (idx < 0 || idx >= MAX_SENSORS) return raw;
    const SensorConfig& s = sensors[idx];
    float rawSpan = s.rawHigh - s.rawLow;
    if (fabsf(rawSpan) < 1e-6f) return s.scaledLow;
    float t = (raw - s.rawLow) / rawSpan;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return s.scaledLow + t * (s.scaledHigh - s.scaledLow);
}

static float getSourceMidpoint(uint8_t source) {
    if (source >= COND_SRC_SENSOR && source < COND_SRC_SENSOR + MAX_SENSORS) {
        int idx = source - COND_SRC_SENSOR;
        if (idx < MAX_SENSORS && sensors[idx].type == SENSOR_TYPE_MCP3) {
            return (sensors[idx].scaledLow + sensors[idx].scaledHigh) * 0.5f;
        }
    }
    return 0.5f;
}

// =============================================================================
//  CONDITION EVALUATION
// =============================================================================
float getSourceValue(uint8_t source) {
    if (source >= COND_SRC_RELAY && source < COND_SRC_RELAY + 16) {
        int idx = source - COND_SRC_RELAY;
        if (idx >= gpioConfig.count) return 0.0f;
        return lastRelayOutputs[idx] ? 1.0f : 0.0f;
    }
    if (source >= COND_SRC_BTN_OVR && source < COND_SRC_BTN_OVR + 16) {
        int idx = source - COND_SRC_BTN_OVR;
        if (idx >= gpioConfig.count) return 0.0f;
        return buttonOverrideOn[idx] ? 1.0f : 0.0f;
    }
    if (source >= COND_SRC_SENSOR && source < COND_SRC_SENSOR + MAX_SENSORS) {
        int idx = source - COND_SRC_SENSOR;
        if (idx >= MAX_SENSORS) return 0.0f;
        float raw = getSensorValue(idx);
        if (isnan(raw)) return 0.0f;
        return applySensorCalibration(idx, raw);
    }
    if (source >= COND_SRC_RELAY_CYCLES && source < COND_SRC_RELAY_CYCLES + 16) {
        int idx = source - COND_SRC_RELAY_CYCLES;
        return (float)relayCounters.cycles[idx];
    }
    if (source >= COND_SRC_RELAY_DAYS_ON && source < COND_SRC_RELAY_DAYS_ON + 16) {
        int idx = source - COND_SRC_RELAY_DAYS_ON;
        if (relayCounters.lastOnEpoch[idx] == 0) return 999999.0f;
        uint64_t now = getCurrentEpoch();
        if (now < relayCounters.lastOnEpoch[idx]) return 0.0f;
        return (float)((now - relayCounters.lastOnEpoch[idx]) / 86400);
    }
    return 0.0f;
}

bool evalConditionLine(const ConditionLine& l) {
    if (!l.enabled) return true;

    // Sensor presence guards — fail closed if a sensor source points at
    // missing hardware. getSensorValue() returns NAN for absent devices;
    // getSourceValue() converts NAN to 0.0f. For IS_LOW (leftVal <= mid) a
    // NAN-as-zero would wrongly evaluate true, so check here first.
    if (l.leftSource >= COND_SRC_SENSOR && l.leftSource < COND_SRC_SENSOR + MAX_SENSORS) {
        int idx = l.leftSource - COND_SRC_SENSOR;
        if (idx < MAX_SENSORS && isnan(getSensorValue(idx))) return false;
    }
    if (l.op == COND_OP_OK) return true;      // it delivered a value: not faulty
    if (l.rightSource >= COND_SRC_SENSOR && l.rightSource < COND_SRC_SENSOR + MAX_SENSORS) {
        int idx = l.rightSource - COND_SRC_SENSOR;
        if (idx < MAX_SENSORS && isnan(getSensorValue(idx))) return false;
    }

    float leftVal = getSourceValue(l.leftSource);
    float mid = getSourceMidpoint(l.leftSource);
    if (l.op == COND_OP_IS_HIGH) return leftVal > mid;
    if (l.op == COND_OP_IS_LOW)  return leftVal <= mid;
    float rightVal = (l.rightSource == COND_SRC_CONSTANT) ? l.rightVal1 : getSourceValue(l.rightSource);
    switch (l.op) {
        case COND_OP_EQ: return fabs(leftVal - rightVal) < 0.01f;
        case COND_OP_NE: return fabs(leftVal - rightVal) >= 0.01f;
        case COND_OP_LT: return leftVal < rightVal;
        case COND_OP_LE: return leftVal <= rightVal;
        case COND_OP_GT: return leftVal > rightVal;
        case COND_OP_GE: return leftVal >= rightVal;
        case COND_OP_BETWEEN: return (leftVal >= l.rightVal1 && leftVal <= l.rightVal2);
    }
    return true;
}

bool checkSlotConditions(int relay, int slot) {
    ConditionSet& cs = relayConditions[relay].slots[slot];
    if (cs.count == 0) return true;
    uint8_t cnt = cs.count;
    if (cnt > COND_LINES_MAX) cnt = COND_LINES_MAX;
    for (int l = 0; l < cnt; l++) {
        if (!evalConditionLine(cs.lines[l])) return false;
    }
    return true;
}

// =============================================================================
//  SETUP
// =============================================================================
void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("\n\n=== T-Display S3 Incubator Boot ===");

    pinMode(15, OUTPUT);
    digitalWrite(15, HIGH);
    delay(100);

    initRTC();
    initButtons();
    initSensorExpander();
    initSensorDrivers();     // ← initialize BME280, ADS1115, BH1750, MAX31865, MCP3008
    loadGPIOConfig();
    loadSensorConfigs();
    loadButtonNames();
    loadConditions();
    loadBtnCfg();
    loadRelayCounters();
    displayInit();
    touchInit();
    for (int i = 0; i < MAX_RELAYS; i++) {
        initScheduleDefaults(i);
    }
    loadConfiguration();
    loadExtConfig();
    loadHiddenMask();
    loadBtnHidden();
    initRelayExpander();   // ← moved: now gpioConfig.activeLow, global_active_mode, and relayConfigs.manualOverride are all loaded
    for (int i = 0; i < gpioConfig.count; i++) {
        int pin = getRelayPin(i);
        if (pin < 0) continue;
        bool initial = relayConfigs[i].manualOverride ? relayConfigs[i].manualState : false;
        if (pin < MCP1_PIN_BASE) {
            pinMode(pin, OUTPUT);
            digitalWrite(pin, isActiveLow(i) ? !initial : initial);
        }
        setRelayOutput(i, initial);
        lastRelayOutputs[i] = initial;
        lastDebouncedStateGlobal[i] = initial;
        lastStateChangeGlobal[i] = 0;
    }
    bool timeInitialized = false;
    if (loadRTCFromDS3231()) {
        timeInitialized = true;
    }
    if (!timeInitialized) {
        loadRTCState();
        if (rtcInitialized) {
            timeInitialized = true;
        }
    }
    if (!timeInitialized) {
        driftCompensation = 1.0f;
        rtcInitialized = false;
        timeSource = TIME_SOURCE_NONE;
    } else {
        if (rtcPresent && !rtcTimeValid && internalEpoch > 0) {
            healer.recoverRTC();
        }
    }
    WiFi.mode(WIFI_AP_STA);
    if (extConfig.sta_enabled && strlen(sysConfig.sta_ssid) > 0) {
        WiFi.disconnect(false, false);
        delay(100);
        applyStaNetworkConfig();
        WiFi.begin(sysConfig.sta_ssid, sysConfig.sta_password);
        wifiConnecting = true;
        wifiConnectStart = millis();
    } else if (!extConfig.sta_enabled) {
        WiFi.mode(WIFI_AP);
    }
    uint8_t ch = extConfig.ap_channel;
    if (ch < 1 || ch > 13) {
        ch = 6;
        extConfig.ap_channel = 6;
        saveExtConfig();
    }
    uint8_t hidden = extConfig.ap_hidden ? 1 : 0;
    WiFi.softAPdisconnect(true);
    delay(100);
    bool apOk = false;
    if (strlen(sysConfig.ap_password) > 0) {
        apOk = WiFi.softAP(sysConfig.ap_ssid, sysConfig.ap_password, ch, hidden);
    } else {
        apOk = WiFi.softAP(sysConfig.ap_ssid, NULL, ch, hidden);
    }
    if (!apOk) {
        WiFi.softAP(sysConfig.ap_ssid,
                    strlen(sysConfig.ap_password) > 0 ? sysConfig.ap_password : NULL,
                    6, hidden);
    }
    startMDNS();
    if (WiFi.softAPIP() != IPAddress(0, 0, 0, 0)) {
        dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());
    }
    loadWebPassword();
    setupWebServer();
    updateScheduleCache();
    lastMemoryCleanup = millis();
    lastHeapCheck = millis();
    lastInternalRTCSave = millis();
}

// =============================================================================
//  LOOP
// =============================================================================
// =============================================================================
//  Parts plugged in (or back) while running: look every 3 s, only for parts in use
// =============================================================================
static bool relayUsed(int r) { return r < gpioConfig.count && r < 16 && !isRelayHidden(r); }

// MCP1 came (back): put the relays straight to what they should be right now
static void restoreRelayExpander() {
    uint8_t a = 0, b = 0;
    for (int i = 0; i < gpioConfig.count; i++) {
        int pin = getRelayPin(i);
        if (pin < MCP1_PIN_BASE) continue;
        uint8_t idx = pin - MCP1_PIN_BASE;
        bool logic = isActiveLow(i) ? !lastRelayOutputs[i] : lastRelayOutputs[i];
        if (!logic) continue;
        if (idx < 8) a |= 1 << idx; else b |= 1 << (idx - 8);
    }
    mcp1WriteReg(MCP_REG_GPIOA, a);          // first the levels ...
    mcp1WriteReg(MCP_REG_GPIOB, b);
    mcp1WriteReg(MCP_REG_IODIRA, 0x00);      // ... then switch the pins to outputs
    mcp1WriteReg(MCP_REG_IODIRB, 0x00);
    mcp1Present = true;
    Serial.println("MCP1 found - relays restored");
}

static void partsTick() {
    static unsigned long last = 0;
    if (millis() - last < 3000) return;
    last = millis();

    // what is in use?
    bool relays = false, buttons = false, inputs = false, light = false, analog[3] = {false, false, false};
    for (int r = 0; r < 16; r++)
        if (relayUsed(r) && getRelayPin(r) >= MCP1_PIN_BASE) relays = true;
    for (int b = 0; b < 16; b++) {
        if (!isBtnHidden(b)) buttons = true;
        if (relayUsed(btnCfg[b].r) && btnCfg[b].ss < 16) inputs = true;   // end switch, also of a hidden button
    }
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (sensors[i].hidden) continue;
        if (sensors[i].type == SENSOR_TYPE_MCP3 && sensors[i].pin < 16) inputs = true;
        if (sensors[i].type == SENSOR_TYPE_BH1750) light = true;
        if (sensors[i].type == SENSOR_TYPE_ADS1115 && sensors[i].pin < 12) analog[sensors[i].pin / 4] = true;
    }

    mcpUsed = (relays ? 1 : 0) | (buttons ? 2 : 0) | (inputs ? 4 : 0);
    mcpMissing = (relays  && !i2cAnswers(MCP1_I2C_ADDR) ? 1 : 0)
               | (buttons && !i2cAnswers(MCP2_I2C_ADDR) ? 2 : 0)
               | (inputs  && !i2cAnswers(MCP3_I2C_ADDR) ? 4 : 0);

    // a chip that lost power answers again, but its pins are back to the start setting
    if (relays) {
        if (!i2cAnswers(MCP1_I2C_ADDR)) mcp1Present = false;
        else if (!mcp1Present || mcp1ReadReg(MCP_REG_IODIRA) != 0x00 || mcp1ReadReg(MCP_REG_IODIRB) != 0x00) {
            restoreRelayExpander();
            drawnScreen = 255;
        }
    }
    if (buttons && i2cAnswers(MCP2_I2C_ADDR) && (!mcp2Present || mcp2ReadReg(MCP_REG_GPPUA) != 0xFF)) {
        initButtons();
        drawnScreen = 255;
    }
    if (inputs) {
        if (!i2cAnswers(MCP3_I2C_ADDR)) mcp3Present = false;
        else if (!mcp3Present || mcp3ReadReg(MCP_REG_GPPUA) != 0xFF) {
            initSensorExpander();
            drawnScreen = 255;
        }
    }
    if (light && !bh1750Present && i2cAnswers(0x23)) {
        bh1750Present = bh1750.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, 0x23);
        drawnScreen = 255;
    }
    for (int d = 0; d < 3; d++)
        if (analog[d] && !ads1115Present[d] && i2cAnswers(0x48 + d) && ads1115_dev[d].begin(0x48 + d)) {
            ads1115_dev[d].setGain(GAIN_ONE);
            ads1115Present[d] = true;
            drawnScreen = 255;
        }
}

void loop() {
    server.handleClient();
    dnsServer.processNextRequest();
    server.handleClient();   // second pass: reduce stalled browser tabs
    static unsigned long lastConnectionCleanup = 0;
    static unsigned long lastHealingCheck = 0;
    static unsigned long lastDstInvalidate = 0;
    unsigned long now = millis();
    if (timeHasElapsed(now, lastDstInvalidate, DST_CACHE_INVALIDATE_INTERVAL)) {
        lastDstInvalidate = now;
        invalidateDstCache();
    }
    if (timeHasElapsed(now, lastConnectionCleanup, 60000)) {
        lastConnectionCleanup = now;
        if (!scanInProgress) {
            WiFi.scanDelete();
        }
    }
    static unsigned long lastMemClean = 0;
    if (timeHasElapsed(now, lastMemClean, MEMORY_CLEANUP_INTERVAL)) {
        lastMemClean = now;
        cleanupStaleResources();
    }
    if (timeHasElapsed(now, lastHealingCheck, 10000)) {
        lastHealingCheck = now;
        healer.smartRecovery();
    }
    checkAndCleanMemory();
    bool ntpIsFresh = (timeSource == TIME_SOURCE_NTP) &&
                      (lastNTPSync > 0) &&
                      !timeHasElapsed(now, lastNTPSync, getNTPInterval() * 2UL);
    if (rtcPresent && rtcTimeValid && rtcInitialized && !ntpIsFresh) {
        if (timeHasElapsed(now, lastRTCDSync, DS3231_SYNC_INTERVAL)) {
            if (rtc.begin()) {
                DateTime nowDS = rtc.now();
                if (nowDS.year() >= 2020 && nowDS.year() <= 2100) {
                    uint64_t dsEpoch = rtcDateTimeToUint64(nowDS);
                    if (VALID_UNIX_TIME_64(dsEpoch)) {
                        lastRTCDSync = now;
                        internalEpoch = dsEpoch;
                        driftCompensation = 1.0f;
                        rtcMicrosAtLastSync = micros();
                        lastRTCRebase = millis();
                        timeSource = TIME_SOURCE_RTC;
                    }
                }
            } else {
                rtcPresent = false;
                rtcTimeValid = false;
            }
        }
    }
    autoSaveInternalRTC();
    if (scanInProgress) {
        if (timeHasElapsed(now, scanStartTime, 10000UL)) {
            WiFi.scanDelete();
            scanInProgress = false;
            scanResultCount = -1;
        }
    }
    if (wifiConnecting) {
        wl_status_t status = WiFi.status();
        yield();
        server.handleClient();
        if (status == WL_CONNECTED) {
            wifiConnecting = false;
            wifiConnected = true;
            wifiReconnectAttempts = 0;
            wifiGiveUpUntil = 0;
            wifiPausedForScan = false;
            if (ntpAsyncStage == 0 && ntpAsyncState != NTP_STATE_CONNECTING) {
                lastNTPSync = 0;
            }
            tryNTPSync();
        } else if (timeHasElapsed(now, wifiConnectStart, WIFI_CONNECT_TIMEOUT)) {
            wifiConnecting = false;
            wifiConnected = false;
            if (wifiReconnectAttempts >= MAX_RECONNECT) {
                wifiGiveUpUntil = now + 300000UL;
                wifiReconnectAttempts = 0;
            }
        }
    }
    if (wifiPausedForScan && isTimeReached(now, wifiPauseUntil)) {
        wifiPausedForScan = false;
        wifiReconnectAttempts = 0;
        wifiGiveUpUntil = 0;
    }
    if (wifiPausedForScan && timeHasElapsed(now, lastScanAttempt, 30000)) {
        wifiPausedForScan = false;
    }
    if (timeHasElapsed(now, lastWiFiCheck, WIFI_CHECK_INTERVAL)) {
        lastWiFiCheck = now;
        bool shouldReconnect = false;
        if (!wifiPausedForScan && extConfig.sta_enabled) {
            if (!wifiConnecting && !wifiConnected && strlen(sysConfig.sta_ssid) > 0 &&
                (wifiGiveUpUntil == 0 || isTimeReached(now, wifiGiveUpUntil))) {
                shouldReconnect = true;
            }
            if (!wifiConnecting && WiFi.status() != WL_CONNECTED && wifiConnected) {
                wifiConnected = false;
                shouldReconnect = true;
            }
            if (shouldReconnect) {
                beginWiFiConnect();
            }
        }
        if (!wifiConnecting && WiFi.status() == WL_CONNECTED && !wifiConnected && extConfig.sta_enabled) {
            wifiConnected = true;
            wifiReconnectAttempts = 0;
            wifiPausedForScan = false;
            if (ntpAsyncStage == 0 && ntpAsyncState != NTP_STATE_CONNECTING) {
                lastNTPSync = 0;
            }
            tryNTPSync();
        }
    }
    if (wifiConnected && extConfig.sta_enabled) {
        bool doSync = false;
        if (lastNTPSync == 0) {
            doSync = true;
        } else if (ntpFailCount > 0 && timeHasElapsed(now, lastNTPAttempt, NTP_RETRY_INTERVAL)) {
            doSync = true;
        } else if (timeHasElapsed(now, lastNTPSync, getNTPInterval())) {
            doSync = true;
        }
        if (doSync) {
            tryNTPSync();
        }
    } else if (ntpAsyncStage != 0 || ntpAsyncState == NTP_STATE_CONNECTING) {
        if (ntpAsyncStage == 0 || ntpAsyncStage == 1) {
            ntpUDP.stop();
        }
        ntpAsyncStage = 0;
        ntpAsyncState = NTP_STATE_IDLE;
        ntpRetryCount = 0;
    }
    if (ntpAsyncStage != 0 || ntpAsyncState == NTP_STATE_CONNECTING) {
        updateNTPSync();
    }
        if (timeHasElapsed(now, lastScheduleProcess, SCHEDULE_PROCESS_INTERVAL)) {
        lastScheduleProcess = now;
        processRelaySchedules();
    }
    processButtons();
    btnTick();
    pulseTick();
    pwmTick();
    histTick();
    amTick();
    partsTick();
    touchTick();
    server.handleClient();
    displayTick();
    server.handleClient();
    printSensorStatus();
    printPinStatus();
    yield();
}
// =============================================================================
//  CONFIGURATION
// =============================================================================
void initDefaults() {
    memset(&sysConfig, 0, sizeof(SystemConfig));
    sysConfig.magic           = EEPROM_MAGIC;
    sysConfig.version         = EEPROM_VERSION;
    strcpy(sysConfig.ap_ssid,     "ESP32S3_16CH_Timer_Switch");
    strcpy(sysConfig.ap_password, "12345678");
    strcpy(sysConfig.ntp_server,  "time.google.com");
    sysConfig.gmt_offset      = 3600;
    sysConfig.daylight_offset = 0;
    sysConfig.last_rtc_epoch  = 0;
    strcpy(sysConfig.tz_name, "Europe/Berlin");
    sysConfig.tz_rule_id      = findTzByName("Europe/Berlin");
    if (sysConfig.tz_rule_id >= TZ_TABLE_SIZE) sysConfig.tz_rule_id = 0;
    sysConfig.tz_auto_dst     = 1;
    sysConfig.tz_reserved[0]  = 0;
    sysConfig.tz_reserved[1]  = 0;
    for (int i = 0; i < MAX_RELAYS; i++) {
        initScheduleDefaults(i);
    }
        // gpioConfig is managed by loadGPIOConfig() - do not touch here
    //gpioConfig.count = 4;
    //    gpioConfig.magic = GPIO_CONFIG_MAGIC;
    //    memcpy(gpioConfig.pins, DEFAULT_RELAY_PINS, sizeof(DEFAULT_RELAY_PINS));
    //for (int i = 0; i < MAX_RELAYS; i++) {
    //    gpioConfig.activeLow[i] = true;
    //}
    timeSource = TIME_SOURCE_NONE;
    lastBrowserSync = 0;
    driftCompensation = 1.0f;
    saveConfiguration();
    saveGPIOConfig();
}

void loadConfiguration() {
    preferences.begin(NVS_NAMESPACE, true);
    size_t sysLen   = preferences.getBytes("sysConfig",    &sysConfig,    sizeof(SystemConfig));
    preferences.end();

    size_t relayLen = 0;
    fs::File f = LittleFS.open("/relays.bin", "r");
    if (f) {
        relayLen = f.read((uint8_t*)relayConfigs, sizeof(RelayConfig) * MAX_RELAYS);
        f.close();
    }
    if (relayLen != sizeof(RelayConfig) * MAX_RELAYS) {
        // No file yet: read the old copy from the settings partition
        preferences.begin(NVS_NAMESPACE, true);
        relayLen = preferences.getBytes("relayConfigs", relayConfigs, sizeof(RelayConfig) * MAX_RELAYS);
        preferences.end();
    }

    bool sysValid = true;
    if (sysLen != sizeof(SystemConfig))      sysValid = false;
    if (sysConfig.magic != EEPROM_MAGIC)     sysValid = false;
    if (sysConfig.version != EEPROM_VERSION) sysValid = false;

    bool relayValid = true;
    if (relayLen != sizeof(RelayConfig) * MAX_RELAYS) {
        relayValid = false;
    } else {
        for (int i = 0; i < MAX_RELAYS; i++) {
            if (relayConfigs[i].magic != RELAY_CONFIG_MAGIC) {
                relayValid = false;
                break;
            }
        }
    }

    Serial.printf("loadConfiguration: sysValid=%d relayValid=%d sysLen=%u needSys=%u relayLen=%u needRelay=%u ver=%u magic=0x%04X\n",
        (int)sysValid,
        (int)relayValid,
        (unsigned)sysLen,
        (unsigned)sizeof(SystemConfig),
        (unsigned)relayLen,
        (unsigned)(sizeof(RelayConfig) * MAX_RELAYS),
        (unsigned)sysConfig.version,
        (unsigned)sysConfig.magic);

    if (!sysValid) {
        Serial.println("loadConfiguration: sysConfig invalid -> initDefaults() (WiFi will reset)");
        initDefaults();
    } else if (!relayValid) {
        Serial.println("loadConfiguration: relayConfigs invalid -> initScheduleDefaults only (WiFi kept)");
        for (int i = 0; i < MAX_RELAYS; i++) {
            initScheduleDefaults(i);
            relayConfigs[i].manualOverride = true;
            relayConfigs[i].manualState = false;
        }
        saveConfiguration();
    } else {
        Serial.println("loadConfiguration: both OK");
    }
}

void saveConfiguration() {
    size_t written = 0;
    fs::File f = LittleFS.open("/relays.bin", "w");
    if (f) {
        written = f.write((const uint8_t*)relayConfigs, sizeof(RelayConfig) * MAX_RELAYS);
        f.close();
    }
    Serial.printf("saveConfiguration: relays.bin wrote %u of %u bytes\n",
        (unsigned)written, (unsigned)(sizeof(RelayConfig) * MAX_RELAYS));

    preferences.begin(NVS_NAMESPACE, false);
    if (written == sizeof(RelayConfig) * MAX_RELAYS && preferences.isKey("relayConfigs")) {
        preferences.remove("relayConfigs");
    }
    preferences.putBytes("sysConfig", &sysConfig, sizeof(SystemConfig));
    preferences.end();
}

void loadExtConfig() {
    preferences.begin(NVS_NAMESPACE, true);
    size_t len = preferences.getBytes("extConfig", &extConfig, sizeof(ExtConfig));
    preferences.end();
    bool valid = (len == sizeof(ExtConfig)) && (extConfig.magic == EXT_CFG_MAGIC);
    if (!valid) {
        memset(&extConfig, 0, sizeof(ExtConfig));
        extConfig.magic              = EXT_CFG_MAGIC;
        extConfig.ap_channel         = 6;
        extConfig.ntp_sync_hours     = 1;
        extConfig.ap_hidden          = 0;
        extConfig.global_active_mode = 0;
        extConfig.sta_enabled        = 1;
        saveExtConfig();
        return;
    }
    if (extConfig.ap_channel < 1 || extConfig.ap_channel > 13) {
        extConfig.ap_channel = 6;
    }
    if (extConfig.ntp_sync_hours < 1 || extConfig.ntp_sync_hours > 24) {
        extConfig.ntp_sync_hours = 1;
    }
    if (extConfig.global_active_mode > 2) {
        extConfig.global_active_mode = 0;
    }
    if (extConfig.sta_enabled > 1) {
        extConfig.sta_enabled = 1;
    }
    currentLang = (extConfig.reserved[19] < LANG_COUNT) ? extConfig.reserved[19] : LANG_EN;
}

void saveExtConfig() {
    // Always keep hidden mask and language in sync with reserved bytes
    extConfig.reserved[0] = relayHiddenMask & 0xFF;
    extConfig.reserved[1] = (relayHiddenMask >> 8) & 0xFF;
    extConfig.reserved[19] = safeLang();
    preferences.begin(NVS_NAMESPACE, false);
    preferences.putBytes("extConfig", &extConfig, sizeof(ExtConfig));
    preferences.end();
}

// =============================================================================
//  WEB SERVER SETUP
// =============================================================================
void loadWebPassword() {
    preferences.begin(NVS_NAMESPACE, true);
    String p = preferences.getString("web_pass", "");
    String u = preferences.getString("web_user", WEB_AUTH_USER);
    strlcpy(webUser, u.length() ? u.c_str() : WEB_AUTH_USER, sizeof(webUser));
    preferences.end();
    webPass[0] = '\0';
    if (p.length() >= 4 && p.length() <= 16) {
        strncpy(webPass, p.c_str(), 16);
        webPass[16] = '\0';
    }
}

void saveWebPassword(const char* pass) {
    preferences.begin(NVS_NAMESPACE, false);
    if (!pass || pass[0] == '\0') {
        preferences.remove("web_pass");
        webPass[0] = '\0';
    } else {
        preferences.putString("web_pass", pass);
        strncpy(webPass, pass, 16);
        webPass[16] = '\0';
    }
    preferences.end();
}

// Returns false if response already sent (401). Empty password = open access.
bool ensureAuth() {
    if (webPass[0] == '\0') return true;
    if (server.authenticate(webUser, webPass)) return true;
    server.requestAuthentication(BASIC_AUTH, "ESP32 Relay");
    return false;
}

void handleSaveWebPassword() {
    if (!ensureAuth()) return;
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<192> doc;
    if (deserializeJson(doc, server.arg("plain"))) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    // clear: { "password": "" }
    // set:   { "password": "1234" }
    if (!doc.containsKey("password")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing password\"}");
        return;
    }
    const char* pw = doc["password"] | "";
    size_t n = strlen(pw);
    if (n == 0) {
        saveWebPassword("");
        server.send(200, "application/json", "{\"success\":true,\"enabled\":false}");
        return;
    }
    if (n < 4 || n > 16) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"Password must be 4-16 characters\"}");
        return;
    }
    for (size_t i = 0; i < n; i++) {
        char c = pw[i];
        bool ok = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
                  (c >= 'A' && c <= 'Z');
        if (!ok) {
            server.send(400, "application/json",
                "{\"success\":false,\"error\":\"Use only letters and numbers\"}");
            return;
        }
    }
    const char* user = doc["user"] | "";
    size_t un = strlen(user);
    if (un) {
        bool good = un <= 16;
        for (size_t i = 0; i < un; i++) good = good && isalnum((unsigned char)user[i]);
        if (!good) {
            server.send(400, "application/json", "{\"success\":false,\"error\":\"Use only letters and numbers\"}");
            return;
        }
        preferences.begin(NVS_NAMESPACE, false);
        preferences.putString("web_user", user);
        preferences.end();
        strlcpy(webUser, user, sizeof(webUser));
    }
    saveWebPassword(pw);
    server.send(200, "application/json", "{\"success\":true,\"enabled\":true}");
}

#include "board_images.h"

// =============================================================================
//  BACKUP / RESTORE of all settings, and firmware update over WiFi
// =============================================================================
//  File: "R16BAK1\n", u16 settings version, entries, type 0, u32 checksum
//  Entry: u8 type (1 = NVS data, 2 = NVS text, 3 = file), u8 name length, name, u32 length, data
static const char* const BK_BLOBS[] = { "sysConfig", "gpioConfig", "sensors", "btnNames", "relayCounters", "extConfig" };
static const char* const BK_TEXTS[] = { "web_pass", "web_user", "mdns_host", "am_on", "btn_hid" };
static const char* const BK_FILES[] = { "/relays.bin", "/conditions.bin", "/dur.bin", "/adj.bin", "/chg.bin",
                                        "/pwm.bin", "/disp.bin", "/btn.bin", "/btn2.bin", "/graphs.json" };
#define BK_TMP  "/restore.tmp"
#define BK_MAX  200000UL
#define BK_BLOB 16384

static uint32_t bkSum;
static void bkHash(const uint8_t* d, size_t n) { while (n--) { bkSum ^= *d++; bkSum *= 16777619UL; } }

static void bkSend(const void* d, size_t n) {
    if (!n) return;
    bkHash((const uint8_t*)d, n);
    server.sendContent((const char*)d, n);
}

static void bkHead(uint8_t type, const char* name, uint32_t len) {
    uint8_t h[2] = { type, (uint8_t)strlen(name) };
    bkSend(h, 2);
    bkSend(name, h[1]);
    bkSend(&len, 4);
}

void handleBackup() {
    saveRelayCounters();
    uint8_t* buf = (uint8_t*)malloc(BK_BLOB);
    if (!buf) { server.send(500, "text/plain", "Out of memory"); return; }
    server.sendHeader("Content-Disposition", "attachment; filename=\"relaytimer-backup.r16\"");
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "application/octet-stream", "");
    bkSum = 2166136261UL;
    uint16_t ver = EEPROM_VERSION;
    bkSend("R16BAK1\n", 8);
    bkSend(&ver, 2);
    preferences.begin(NVS_NAMESPACE, true);
    for (const char* k : BK_BLOBS) {
        if (!preferences.isKey(k)) continue;
        size_t n = preferences.getBytesLength(k);
        if (!n || n > BK_BLOB) continue;
        preferences.getBytes(k, buf, n);
        bkHead(1, k, n);
        bkSend(buf, n);
    }
    for (const char* k : BK_TEXTS) {
        if (!preferences.isKey(k)) continue;
        String s = preferences.getString(k, "");
        bkHead(2, k, s.length());
        bkSend(s.c_str(), s.length());
    }
    preferences.end();
    for (const char* name : BK_FILES) {
        if (!LittleFS.exists(name)) continue;
        fs::File f = LittleFS.open(name, "r");
        if (!f) continue;
        uint32_t left = f.size();
        bkHead(3, name, left);
        while (left) {
            size_t n = f.read(buf, left < 1024 ? left : 1024);
            if (!n) break;
            bkSend(buf, n);
            left -= n;
        }
        f.close();
    }
    uint8_t end = 0;
    bkSend(&end, 1);
    uint32_t sum = bkSum;
    server.sendContent((const char*)&sum, 4);
    server.sendContent("");
    free(buf);
}

// ---------------- restore ----------------
static fs::File bkUp;
static bool     bkUpOk = false;

void handleRestoreUpload() {
    HTTPUpload& up = server.upload();
    if (up.status == UPLOAD_FILE_START) {
        bkUpOk = (webPass[0] == '\0') || server.authenticate(webUser, webPass);
        if (bkUpOk) { bkUp = LittleFS.open(BK_TMP, "w"); bkUpOk = (bool)bkUp; }
    } else if (up.status == UPLOAD_FILE_WRITE && bkUpOk) {
        if (up.totalSize + up.currentSize > BK_MAX || bkUp.write(up.buf, up.currentSize) != up.currentSize) bkUpOk = false;
    } else if (up.status == UPLOAD_FILE_END || up.status == UPLOAD_FILE_ABORTED) {
        if (bkUp) bkUp.close();
        if (up.status == UPLOAD_FILE_ABORTED) bkUpOk = false;
    }
}

static bool bkKnown(const char* name, const char* const* list, size_t n) {
    for (size_t i = 0; i < n; i++) if (!strcmp(name, list[i])) return true;
    return false;
}
#define BK_KNOWN(name, list) bkKnown(name, list, sizeof(list) / sizeof(list[0]))

// apply = false only checks the file. Returns nullptr or a translation key.
static const char* bkRead(fs::File& f, uint8_t* buf, bool apply) {
    uint32_t size = f.size();
    if (size < 15) return "bk_bad";
    if (!apply) {
        uint32_t left = size - 4, sum = 0;
        bkSum = 2166136261UL;
        f.seek(0);
        while (left) {
            size_t n = f.read(buf, left < 1024 ? left : 1024);
            if (!n) return "bk_bad";
            bkHash(buf, n);
            left -= n;
        }
        if (f.read((uint8_t*)&sum, 4) != 4 || sum != bkSum) return "bk_bad";
    }
    f.seek(0);
    uint16_t ver = 0;
    if (f.read(buf, 8) != 8 || memcmp(buf, "R16BAK1\n", 8) || f.read((uint8_t*)&ver, 2) != 2) return "bk_bad";
    if (ver != EEPROM_VERSION) return "bk_ver";
    for (;;) {
        uint8_t type = 0, nl = 0;
        char name[32];
        uint32_t len = 0;
        if (f.read(&type, 1) != 1) return "bk_bad";
        if (type == 0) return f.position() + 4 == size ? nullptr : "bk_bad";
        if (f.read(&nl, 1) != 1 || nl >= sizeof(name) || f.read((uint8_t*)name, nl) != nl) return "bk_bad";
        name[nl] = '\0';
        if (f.read((uint8_t*)&len, 4) != 4 || len > size - f.position()) return "bk_bad";
        bool ok = (type == 1 && BK_KNOWN(name, BK_BLOBS) && len > 0 && len <= BK_BLOB) ||
                  (type == 2 && BK_KNOWN(name, BK_TEXTS) && len < 128) ||
                  (type == 3 && BK_KNOWN(name, BK_FILES));
        if (!ok) return "bk_bad";
        if (!apply) { f.seek(f.position() + len); continue; }
        if (type == 3) {
            fs::File out = LittleFS.open(name, "w");
            if (!out) return "bk_bad";
            for (uint32_t left = len; left; ) {
                size_t n = f.read(buf, left < 1024 ? left : 1024);
                if (!n || out.write(buf, n) != n) { out.close(); return "bk_bad"; }
                left -= n;
            }
            out.close();
        } else {
            if (f.read(buf, len) != len) return "bk_bad";
            if (type == 1) preferences.putBytes(name, buf, len);
            else { buf[len] = '\0'; preferences.putString(name, (const char*)buf); }
        }
    }
}

void handleRestore() {
    if (!ensureAuth()) return;
    uint8_t* buf = (uint8_t*)malloc(BK_BLOB + 1);
    fs::File f;
    const char* err = "bk_bad";
    if (bkUpOk && buf) {
        f = LittleFS.open(BK_TMP, "r");
        if (f) err = bkRead(f, buf, false);      // check everything before anything is erased
    }
    bkUpOk = false;
    bool changed = false;
    if (!err) {
        changed = true;
        preferences.begin(NVS_NAMESPACE, false);
        preferences.clear();
        for (const char* name : BK_FILES) if (LittleFS.exists(name)) LittleFS.remove(name);
        err = bkRead(f, buf, true);
        preferences.end();
    }
    if (f) f.close();
    free(buf);
    LittleFS.remove(BK_TMP);
    String resp = err ? String("{\"success\":false,\"error\":\"") + err + "\"}" : String("{\"success\":true}");
    server.send(200, "application/json", resp);
    if (changed) {
        server.client().flush();
        delay(800);
        ESP.restart();       // load the restored settings; nothing may be saved over them first
    }
}

// ---------------- firmware update ----------------
static bool updStarted = false;   // flash writing began, relays are off
static bool updOk = false;

void handleUpdateUpload() {
    HTTPUpload& up = server.upload();
    if (up.status == UPLOAD_FILE_START) {
        updStarted = updOk = false;
    } else if (up.status == UPLOAD_FILE_WRITE) {
        if (!updStarted) {
            if (up.totalSize != 0 || up.currentSize < 36) return;
            if (webPass[0] != '\0' && !server.authenticate(webUser, webPass)) return;
            uint32_t magic;
            memcpy(&magic, up.buf + 32, 4);
            // only a program file (firmware.bin) for the ESP32-S3, not a merged image
            if (up.buf[0] != 0xE9 || up.buf[12] != 9 || magic != 0xABCD5432UL) return;
            if (!Update.begin(UPDATE_SIZE_UNKNOWN)) return;
            updStarted = updOk = true;
            for (int i = 0; i < gpioConfig.count; i++) setRelayOutput(i, false);
            ledcWrite(PWM_CHANNEL, 0);
        }
        if (updOk && Update.write(up.buf, up.currentSize) != up.currentSize) updOk = false;
    } else if (up.status == UPLOAD_FILE_END) {
        if (updOk) updOk = Update.end(true);
    } else if (up.status == UPLOAD_FILE_ABORTED && updStarted) {
        Update.abort();
        ESP.restart();       // old firmware stays, relays follow their settings again
    }
}

void handleUpdate() {
    if (!ensureAuth()) return;
    if (updStarted && !updOk) Update.abort();
    server.send(200, "application/json", updOk ? "{\"success\":true}" : "{\"success\":false}");
    if (updStarted) {
        saveRelayCounters();
        server.client().flush();
        delay(800);
        ESP.restart();
    }
}

// the program that ran before the last web update is still in the other flash slot
void handleRollback() {
    bool ok = Update.canRollBack() && Update.rollBack();
    server.send(200, "application/json", ok ? "{\"success\":true}" : "{\"success\":false}");
    if (ok) {
        saveRelayCounters();
        server.client().flush();
        delay(800);
        ESP.restart();
    }
}

// =============================================================================
//  UPDATE FROM GITHUB: look once a day, install only on button press
// =============================================================================
#define GH_LATEST "https://api.github.com/repos/Tinkermaid/Timer-Relay-16-Channel/releases/latest"

// public root certificates, so the download really comes from GitHub
static const char GH_ROOTS[] = R"pem(
-----BEGIN CERTIFICATE-----
MIICjzCCAhWgAwIBAgIQXIuZxVqUxdJxVt7NiYDMJjAKBggqhkjOPQQDAzCBiDEL
MAkGA1UEBhMCVVMxEzARBgNVBAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0plcnNl
eSBDaXR5MR4wHAYDVQQKExVUaGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNVBAMT
JVVTRVJUcnVzdCBFQ0MgQ2VydGlmaWNhdGlvbiBBdXRob3JpdHkwHhcNMTAwMjAx
MDAwMDAwWhcNMzgwMTE4MjM1OTU5WjCBiDELMAkGA1UEBhMCVVMxEzARBgNVBAgT
Ck5ldyBKZXJzZXkxFDASBgNVBAcTC0plcnNleSBDaXR5MR4wHAYDVQQKExVUaGUg
VVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNVBAMTJVVTRVJUcnVzdCBFQ0MgQ2VydGlm
aWNhdGlvbiBBdXRob3JpdHkwdjAQBgcqhkjOPQIBBgUrgQQAIgNiAAQarFRaqflo
I+d61SRvU8Za2EurxtW20eZzca7dnNYMYf3boIkDuAUU7FfO7l0/4iGzzvfUinng
o4N+LZfQYcTxmdwlkWOrfzCjtHDix6EznPO/LlxTsV+zfTJ/ijTjeXmjQjBAMB0G
A1UdDgQWBBQ64QmG1M8ZwpZ2dEl23OA1xmNjmjAOBgNVHQ8BAf8EBAMCAQYwDwYD
VR0TAQH/BAUwAwEB/zAKBggqhkjOPQQDAwNoADBlAjA2Z6EWCNzklwBBHU6+4WMB
zzuqQhFkoJ2UOQIReVx7Hfpkue4WQrO/isIJxOzksU0CMQDpKmFHjFJKS04YcPbW
RNZu9YO6bVi9JNlWSOrvxKJGgYhqOkbRqZtNyWHa0V1Xahg=
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIF3jCCA8agAwIBAgIQAf1tMPyjylGoG7xkDjUDLTANBgkqhkiG9w0BAQwFADCB
iDELMAkGA1UEBhMCVVMxEzARBgNVBAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0pl
cnNleSBDaXR5MR4wHAYDVQQKExVUaGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNV
BAMTJVVTRVJUcnVzdCBSU0EgQ2VydGlmaWNhdGlvbiBBdXRob3JpdHkwHhcNMTAw
MjAxMDAwMDAwWhcNMzgwMTE4MjM1OTU5WjCBiDELMAkGA1UEBhMCVVMxEzARBgNV
BAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0plcnNleSBDaXR5MR4wHAYDVQQKExVU
aGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNVBAMTJVVTRVJUcnVzdCBSU0EgQ2Vy
dGlmaWNhdGlvbiBBdXRob3JpdHkwggIiMA0GCSqGSIb3DQEBAQUAA4ICDwAwggIK
AoICAQCAEmUXNg7D2wiz0KxXDXbtzSfTTK1Qg2HiqiBNCS1kCdzOiZ/MPans9s/B
3PHTsdZ7NygRK0faOca8Ohm0X6a9fZ2jY0K2dvKpOyuR+OJv0OwWIJAJPuLodMkY
tJHUYmTbf6MG8YgYapAiPLz+E/CHFHv25B+O1ORRxhFnRghRy4YUVD+8M/5+bJz/
Fp0YvVGONaanZshyZ9shZrHUm3gDwFA66Mzw3LyeTP6vBZY1H1dat//O+T23LLb2
VN3I5xI6Ta5MirdcmrS3ID3KfyI0rn47aGYBROcBTkZTmzNg95S+UzeQc0PzMsNT
79uq/nROacdrjGCT3sTHDN/hMq7MkztReJVni+49Vv4M0GkPGw/zJSZrM233bkf6
c0Plfg6lZrEpfDKEY1WJxA3Bk1QwGROs0303p+tdOmw1XNtB1xLaqUkL39iAigmT
Yo61Zs8liM2EuLE/pDkP2QKe6xJMlXzzawWpXhaDzLhn4ugTncxbgtNMs+1b/97l
c6wjOy0AvzVVdAlJ2ElYGn+SNuZRkg7zJn0cTRe8yexDJtC/QV9AqURE9JnnV4ee
UB9XVKg+/XRjL7FQZQnmWEIuQxpMtPAlR1n6BB6T1CZGSlCBst6+eLf8ZxXhyVeE
Hg9j1uliutZfVS7qXMYoCAQlObgOK6nyTJccBz8NUvXt7y+CDwIDAQABo0IwQDAd
BgNVHQ4EFgQUU3m/WqorSs9UgOHYm8Cd8rIDZsswDgYDVR0PAQH/BAQDAgEGMA8G
A1UdEwEB/wQFMAMBAf8wDQYJKoZIhvcNAQEMBQADggIBAFzUfA3P9wF9QZllDHPF
Up/L+M+ZBn8b2kMVn54CVVeWFPFSPCeHlCjtHzoBN6J2/FNQwISbxmtOuowhT6KO
VWKR82kV2LyI48SqC/3vqOlLVSoGIG1VeCkZ7l8wXEskEVX/JJpuXior7gtNn3/3
ATiUFJVDBwn7YKnuHKsSjKCaXqeYalltiz8I+8jRRa8YFWSQEg9zKC7F4iRO/Fjs
8PRF/iKz6y+O0tlFYQXBl2+odnKPi4w2r78NBc5xjeambx9spnFixdjQg3IM8WcR
iQycE0xyNN+81XHfqnHd4blsjDwSXWXavVcStkNr/+XeTWYRUc+ZruwXtuhxkYze
Sf7dNXGiFSeUHM9h4ya7b6NnJSFd5t0dCy5oGzuCr+yDZ4XUmFF0sbmZgIn/f3gZ
XHlKYC6SQK5MNyosycdiyA5d9zZbyuAlJQG03RoHnHcAP9Dc1ew91Pq7P8yF1m9/
qS3fuQL39ZeatTXaw2ewh0qpKJ4jjv9cJ2vhsE/zB+4ALtRZh8tSQZXq9EfX7mRB
VXyNWQKV3WKdwrnuWih0hKWbt5DHDAff9Yk2dDLWKMGwsAvgnEzDHNb842m1R0aB
L6KCq9NjRHDEjf8tM7qtj3u1cIiuPhnPQCjY/MiQu12ZIvVS5ljFH4gxQ+6IHdfG
jjxDah2nGN59PRbxYvnKkKj9
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIICOjCCAcGgAwIBAgIQQvLM2htpN0RfFf51KBC49DAKBggqhkjOPQQDAzBfMQsw
CQYDVQQGEwJHQjEYMBYGA1UEChMPU2VjdGlnbyBMaW1pdGVkMTYwNAYDVQQDEy1T
ZWN0aWdvIFB1YmxpYyBTZXJ2ZXIgQXV0aGVudGljYXRpb24gUm9vdCBFNDYwHhcN
MjEwMzIyMDAwMDAwWhcNNDYwMzIxMjM1OTU5WjBfMQswCQYDVQQGEwJHQjEYMBYG
A1UEChMPU2VjdGlnbyBMaW1pdGVkMTYwNAYDVQQDEy1TZWN0aWdvIFB1YmxpYyBT
ZXJ2ZXIgQXV0aGVudGljYXRpb24gUm9vdCBFNDYwdjAQBgcqhkjOPQIBBgUrgQQA
IgNiAAR2+pmpbiDt+dd34wc7qNs9Xzjoq1WmVk/WSOrsfy2qw7LFeeyZYX8QeccC
WvkEN/U0NSt3zn8gj1KjAIns1aeibVvjS5KToID1AZTc8GgHHs3u/iVStSBDHBv+
6xnOQ6OjQjBAMB0GA1UdDgQWBBTRItpMWfFLXyY4qp3W7usNw/upYTAOBgNVHQ8B
Af8EBAMCAYYwDwYDVR0TAQH/BAUwAwEB/zAKBggqhkjOPQQDAwNnADBkAjAn7qRa
qCG76UeXlImldCBteU/IvZNeWBj7LRoAasm4PdCkT0RHlAFWovgzJQxC36oCMB3q
4S6ILuH5px0CMk7yn2xVdOOurvulGu7t0vzCAxHrRVxgED1cf5kDW21USAGKcw==
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIFijCCA3KgAwIBAgIQdY39i658BwD6qSWn4cetFDANBgkqhkiG9w0BAQwFADBf
MQswCQYDVQQGEwJHQjEYMBYGA1UEChMPU2VjdGlnbyBMaW1pdGVkMTYwNAYDVQQD
Ey1TZWN0aWdvIFB1YmxpYyBTZXJ2ZXIgQXV0aGVudGljYXRpb24gUm9vdCBSNDYw
HhcNMjEwMzIyMDAwMDAwWhcNNDYwMzIxMjM1OTU5WjBfMQswCQYDVQQGEwJHQjEY
MBYGA1UEChMPU2VjdGlnbyBMaW1pdGVkMTYwNAYDVQQDEy1TZWN0aWdvIFB1Ymxp
YyBTZXJ2ZXIgQXV0aGVudGljYXRpb24gUm9vdCBSNDYwggIiMA0GCSqGSIb3DQEB
AQUAA4ICDwAwggIKAoICAQCTvtU2UnXYASOgHEdCSe5jtrch/cSV1UgrJnwUUxDa
ef0rty2k1Cz66jLdScK5vQ9IPXtamFSvnl0xdE8H/FAh3aTPaE8bEmNtJZlMKpnz
SDBh+oF8HqcIStw+KxwfGExxqjWMrfhu6DtK2eWUAtaJhBOqbchPM8xQljeSM9xf
iOefVNlI8JhD1mb9nxc4Q8UBUQvX4yMPFF1bFOdLvt30yNoDN9HWOaEhUTCDsG3X
ME6WW5HwcCSrv0WBZEMNvSE6Lzzpng3LILVCJ8zab5vuZDCQOc2TZYEhMbUjUDM3
IuM47fgxMMxF/mL50V0yeUKH32rMVhlATc6qu/m1dkmU8Sf4kaWD5QazYw6A3OAS
VYCmO2a0OYctyPDQ0RTp5A1NDvZdV3LFOxxHVp3i1fuBYYzMTYCQNFu31xR13NgE
SJ/AwSiItOkcyqex8Va3e0lMWeUgFaiEAin6OJRpmkkGj80feRQXEgyDet4fsZfu
+Zd4KKTIRJLpfSYFplhym3kT2BFfrsU4YjRosoYwjviQYZ4ybPUHNs2iTG7sijbt
8uaZFURww3y8nDnAtOFr94MlI1fZEoDlSfB1D++N6xybVCi0ITz8fAr/73trdf+L
HaAZBav6+CuBQug4urv7qv094PPK306Xlynt8xhW6aWWrL3DkJiy4Pmi1KZHQ3xt
zwIDAQABo0IwQDAdBgNVHQ4EFgQUVnNYZJX5khqwEioEYnmhQBWIIUkwDgYDVR0P
AQH/BAQDAgGGMA8GA1UdEwEB/wQFMAMBAf8wDQYJKoZIhvcNAQEMBQADggIBAC9c
mTz8Bl6MlC5w6tIyMY208FHVvArzZJ8HXtXBc2hkeqK5Duj5XYUtqDdFqij0lgVQ
YKlJfp/imTYpE0RHap1VIDzYm/EDMrraQKFz6oOht0SmDpkBm+S8f74TlH7Kph52
gDY9hAaLMyZlbcp+nv4fjFg4exqDsQ+8FxG75gbMY/qB8oFM2gsQa6H61SilzwZA
Fv97fRheORKkU55+MkIQpiGRqRxOF3yEvJ+M0ejf5lG5Nkc/kLnHvALcWxxPDkjB
JYOcCj+esQMzEhonrPcibCTRAUH4WAP+JWgiH5paPHxsnnVI84HxZmduTILA7rpX
DhjvLpr3Etiga+kFpaHpaPi8TD8SHkXoUsCjvxInebnMMTzD9joiFgOgyY9mpFui
TdaBJQbpdqQACj7LzTWb4OE4y2BThihCQRxEV+ioratF4yUQvNs+ZUH7G6aXD+u5
dHn5HrwdVw1Hr8Mvn4dGp+smWg9WY7ViYG4A++MnESLn/pmPNPW56MORcr3Ywx65
LvKRRFHQV80MNNVIIb/bE/FmJUNS0nAiNs2fxBx1IK1jcmMGDw4nztJqDby1ORrp
0XZ60Vzk50lJLVU3aPAaOpg+VBeHVOmmJ1CJeyAvP/+/oYtKR5j/K3tJPsMpRmAY
QqszKbrAKbkTidOIijlBO8n9pu0f9GBj39ItVQGL
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIDjjCCAnagAwIBAgIQAzrx5qcRqaC7KGSxHQn65TANBgkqhkiG9w0BAQsFADBh
MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3
d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBH
MjAeFw0xMzA4MDExMjAwMDBaFw0zODAxMTUxMjAwMDBaMGExCzAJBgNVBAYTAlVT
MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j
b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IEcyMIIBIjANBgkqhkiG
9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuzfNNNx7a8myaJCtSnX/RrohCgiN9RlUyfuI
2/Ou8jqJkTx65qsGGmvPrC3oXgkkRLpimn7Wo6h+4FR1IAWsULecYxpsMNzaHxmx
1x7e/dfgy5SDN67sH0NO3Xss0r0upS/kqbitOtSZpLYl6ZtrAGCSYP9PIUkY92eQ
q2EGnI/yuum06ZIya7XzV+hdG82MHauVBJVJ8zUtluNJbd134/tJS7SsVQepj5Wz
tCO7TG1F8PapspUwtP1MVYwnSlcUfIKdzXOS0xZKBgyMUNGPHgm+F6HmIcr9g+UQ
vIOlCsRnKPZzFBQ9RnbDhxSJITRNrw9FDKZJobq7nMWxM4MphQIDAQABo0IwQDAP
BgNVHRMBAf8EBTADAQH/MA4GA1UdDwEB/wQEAwIBhjAdBgNVHQ4EFgQUTiJUIBiV
5uNu5g/6+rkS7QYXjzkwDQYJKoZIhvcNAQELBQADggEBAGBnKJRvDkhj6zHd6mcY
1Yl9PMWLSn/pvtsrF9+wX3N3KjITOYFnQoQj8kVnNeyIv/iPsGEMNKSuIEyExtv4
NeF22d+mQrvHRAiGfzZ0JFrabA0UWTW98kndth/Jsw1HKj2ZL7tcu7XUIOGZX1NG
Fdtom/DzMNU+MeKNhJ7jitralj41E6Vf8PlwUHBHQRFXGU7Aj64GxJUTFy8bJZ91
8rGOmaFvE7FBcf6IKshPECBV1/MUReXgRPTqh5Uykw7+U0b6LJ3/iyK5S9kJRaTe
pLiaWN0bfVKfjllDiIGknibVb63dDcY3fe0Dkhvld1927jyNxF1WW6LZZm6zNTfl
MrY=
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIICPzCCAcWgAwIBAgIQBVVWvPJepDU1w6QP1atFcjAKBggqhkjOPQQDAzBhMQsw
CQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3d3cu
ZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBHMzAe
Fw0xMzA4MDExMjAwMDBaFw0zODAxMTUxMjAwMDBaMGExCzAJBgNVBAYTAlVTMRUw
EwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5jb20x
IDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IEczMHYwEAYHKoZIzj0CAQYF
K4EEACIDYgAE3afZu4q4C/sLfyHS8L6+c/MzXRq8NOrexpu80JX28MzQC7phW1FG
fp4tn+6OYwwX7Adw9c+ELkCDnOg/QW07rdOkFFk2eJ0DQ+4QE2xy3q6Ip6FrtUPO
Z9wj/wMco+I+o0IwQDAPBgNVHRMBAf8EBTADAQH/MA4GA1UdDwEB/wQEAwIBhjAd
BgNVHQ4EFgQUs9tIpPmhxdiuNkHMEWNpYim8S8YwCgYIKoZIzj0EAwMDaAAwZQIx
AK288mw/EkrRLTnDCgmXc/SINoyIJ7vmiI1Qhadj+Z4y3maTD/HMsQmP3Wyr+mt/
oAIwOWZbwmSNuJ5Q3KjVSaLtx9zRSX8XAbjIho9OjIgrqJqpisXRAL34VOKa5Vt8
sycX
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIICGzCCAaGgAwIBAgIQQdKd0XLq7qeAwSxs6S+HUjAKBggqhkjOPQQDAzBPMQsw
CQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJuZXQgU2VjdXJpdHkgUmVzZWFyY2gg
R3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBYMjAeFw0yMDA5MDQwMDAwMDBaFw00
MDA5MTcxNjAwMDBaME8xCzAJBgNVBAYTAlVTMSkwJwYDVQQKEyBJbnRlcm5ldCBT
ZWN1cml0eSBSZXNlYXJjaCBHcm91cDEVMBMGA1UEAxMMSVNSRyBSb290IFgyMHYw
EAYHKoZIzj0CAQYFK4EEACIDYgAEzZvVn4CDCuwJSvMWSj5cz3es3mcFDR0HttwW
+1qLFNvicWDEukWVEYmO6gbf9yoWHKS5xcUy4APgHoIYOIvXRdgKam7mAHf7AlF9
ItgKbppbd9/w+kHsOdx1ymgHDB/qo0IwQDAOBgNVHQ8BAf8EBAMCAQYwDwYDVR0T
AQH/BAUwAwEB/zAdBgNVHQ4EFgQUfEKWrt5LSDv6kviejM9ti6lyN5UwCgYIKoZI
zj0EAwMDaAAwZQIwe3lORlCEwkSHRhtFcP9Ymd70/aTSVaYgLXTWNLxBo1BfASdW
tL4ndQavEi51mI38AjEAi/V3bNTIZargCyzuFJ0nN6T5U6VR5CmD1/iQMVtCnwr1
/q4AaOeMSQ+2b1tbFfLn
-----END CERTIFICATE-----
)pem";

enum { GH_NONE, GH_CHECKING, GH_CURRENT, GH_NEWER, GH_NORELEASE, GH_OFFLINE, GH_FAILED };
static volatile uint8_t ghState  = GH_NONE;
static volatile bool    ghWanted = false;
static char ghLatest[16] = "";
static char ghUrl[256]   = "";

static uint32_t ghNumber(const char* v) {          // "v1.2.3" -> 1002003
    unsigned a = 0, b = 0, c = 0;
    if (*v == 'v' || *v == 'V') v++;
    sscanf(v, "%u.%u.%u", &a, &b, &c);
    return a * 1000000UL + b * 1000UL + c;
}

static void ghCheck() {
    ghState = GH_CHECKING;
    if (WiFi.status() != WL_CONNECTED) { ghState = GH_OFFLINE; return; }
    WiFiClientSecure client;
    client.setCACert(GH_ROOTS);
    HTTPClient http;
    http.setTimeout(10000);
    if (!http.begin(client, GH_LATEST)) { ghState = GH_FAILED; return; }
    http.addHeader("User-Agent", "relay-timer");
    int code = http.GET();
    if (code != 200) {
        http.end();
        ghState = code == 404 ? GH_NORELEASE : GH_FAILED;
        return;
    }
    StaticJsonDocument<192> filter;
    filter["tag_name"] = true;
    filter["assets"][0]["name"] = true;
    filter["assets"][0]["browser_download_url"] = true;
    DynamicJsonDocument doc(4096);
    DeserializationError e = deserializeJson(doc, http.getString(), DeserializationOption::Filter(filter));
    http.end();
    if (e) { ghState = GH_FAILED; return; }
    strlcpy(ghLatest, doc["tag_name"] | "", sizeof(ghLatest));
    ghUrl[0] = '\0';
    for (JsonObject a : doc["assets"].as<JsonArray>())
        if (!strcmp(a["name"] | "", "firmware.bin")) strlcpy(ghUrl, a["browser_download_url"] | "", sizeof(ghUrl));
    if (!ghUrl[0] || !ghLatest[0]) ghState = GH_NORELEASE;
    else ghState = ghNumber(ghLatest) > ghNumber(FW_VERSION) ? GH_NEWER : GH_CURRENT;
}

// runs beside the main loop, so relays and buttons are never held up by the internet
static void ghTask(void*) {
    uint32_t next = 30000;                          // first look 30 s after start
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(500));
        bool due = (int32_t)(millis() - next) >= 0 && WiFi.status() == WL_CONNECTED;
        if (!ghWanted && !due) continue;
        ghCheck();
        ghWanted = false;
        next = millis() + (ghState == GH_FAILED ? 3600000UL : 86400000UL);
    }
}

void handleGitHubState() {
    StaticJsonDocument<192> doc;
    doc["version"] = FW_VERSION;
    doc["latest"]  = (const char*)ghLatest;
    doc["state"]   = ghWanted ? GH_CHECKING : ghState;
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleGitHubCheck() {
    ghWanted = true;
    server.send(200, "application/json", "{\"success\":true}");
}

// Downloads and flashes. Returns false if nothing or only part was written.
static bool ghDownload(bool& started) {
    WiFiClientSecure client;
    client.setCACert(GH_ROOTS);
    HTTPClient http;
    http.setTimeout(15000);
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    if (!http.begin(client, ghUrl)) return false;
    http.addHeader("User-Agent", "relay-timer");
    if (http.GET() != 200) return false;
    int left = http.getSize();
    WiFiClient* in = http.getStreamPtr();
    uint8_t buf[1024];
    uint32_t magic = 0;
    if (left < 36 || in->readBytes(buf, 36) != 36) return false;
    memcpy(&magic, buf + 32, 4);
    if (buf[0] != 0xE9 || buf[12] != 9 || magic != 0xABCD5432UL) return false;   // not an ESP32-S3 program
    if (!Update.begin(left)) return false;
    started = true;
    for (int i = 0; i < gpioConfig.count; i++) setRelayOutput(i, false);
    ledcWrite(PWM_CHANNEL, 0);
    if (Update.write(buf, 36) != 36) return false;
    left -= 36;
    while (left > 0) {
        size_t n = in->readBytes(buf, left < (int)sizeof(buf) ? left : sizeof(buf));
        if (!n || Update.write(buf, n) != n) return false;
        left -= n;
        delay(1);
    }
    return Update.end(true);
}

void handleGitHubInstall() {
    bool started = false;
    bool ok = !ghWanted && ghState == GH_NEWER && ghDownload(started);
    if (started && !ok) Update.abort();
    server.send(200, "application/json", ok ? "{\"success\":true}" : "{\"success\":false}");
    if (started) {                                  // relays were switched off: always restart
        saveRelayCounters();
        server.client().flush();
        delay(800);
        ESP.restart();
    }
}

// =============================================================================
//  HISTORY: one sample per minute + switch points, for the History page
// =============================================================================
//  Series ids: 0..47 sensor, 64..79 relay, 80..95 button, 96..99 PWM (duty, Hz, high, low),
//  112 charger stage, 128 pulse ON, 144 pulse OFF, 160 charger volts, 176 charging minutes
//  (these blocks: + relay number), 192 WiFi signal, 193 free memory, 194 clock chip temperature
//  Files /h_<day>.bin:  'S' u32 time, u8 n, n x (u8 id, float value)
//                       'E' u32 time, u8 id, u8 state
#define HIST_DAYS   30
#define HIST_CFG    "/graphs.json"
#define HIST_QUEUE  960          // bytes of switch points waiting for the next write
#define HIST_MAXEV  10           // switch points per item and minute, then only the bar

static uint8_t  histWant[32];    // one bit per series id: shown in at least one graph
static bool     histLoaded = false;
static uint8_t  histLast[128];   // last on/off state, 255 = not known yet
static uint32_t histOnMs[128];
static uint8_t  histEvents[128];
static uint8_t  histQueue[HIST_QUEUE];
static uint16_t histQueued = 0;
static uint32_t histSpan = 0;    // milliseconds collected for the current minute

static inline bool histWanted(int id) { return histWant[id >> 3] & (1 << (id & 7)); }
static String histFile(uint32_t day) { return String("/h_") + String(day) + ".bin"; }

// remembers which series the graphs need
static bool histUse(const String& json) {
    DynamicJsonDocument doc(32768);
    if (deserializeJson(doc, json) || !doc["g"].is<JsonArray>() || doc["g"].as<JsonArray>().size() > 16) return false;
    memset(histWant, 0, sizeof(histWant));
    for (JsonObject g : doc["g"].as<JsonArray>())
        for (JsonVariant v : g["i"].as<JsonArray>()) {
            int id = v | -1;
            if (id >= 0 && id < 255) histWant[id >> 3] |= 1 << (id & 7);
        }
    memset(histLast, 255, sizeof(histLast));
    return true;
}

static void histLoad() {
    histLoaded = true;
    memset(histLast, 255, sizeof(histLast));
    fs::File f = LittleFS.open(HIST_CFG, "r");
    if (!f) return;
    String s = f.readString();
    f.close();
    histUse(s);
}

// deletes days older than 30, and the oldest day when the memory gets full
static void histClean(uint32_t day) {
    for (uint32_t d = day - HIST_DAYS - 35; d <= day - HIST_DAYS; d++)
        if (LittleFS.exists(histFile(d))) LittleFS.remove(histFile(d));
    if (LittleFS.totalBytes() - LittleFS.usedBytes() >= 262144) return;
    for (uint32_t d = day - HIST_DAYS + 1; d < day; d++)
        if (LittleFS.exists(histFile(d))) { LittleFS.remove(histFile(d)); return; }
}

static void histWrite(uint32_t t, const uint8_t* sample, size_t len) {
    static uint32_t cleanedDay = 0;
    uint32_t day = t / 86400UL;
    if (day != cleanedDay || LittleFS.totalBytes() - LittleFS.usedBytes() < 262144) {
        histClean(day);
        cleanedDay = day;
    }
    fs::File f = LittleFS.open(histFile(day), "a");
    if (!f) return;
    if (histQueued) f.write(histQueue, histQueued);
    if (len) f.write(sample, len);
    f.close();
    histQueued = 0;
}

static void histSwitch(int id, bool on, uint32_t t, uint32_t dt) {
    if (on) histOnMs[id] += dt;
    if (histLast[id] == (uint8_t)on) return;
    bool first = histLast[id] == 255;
    histLast[id] = on;
    if (first || histEvents[id] >= HIST_MAXEV) return;
    histEvents[id]++;
    if (histQueued + 7 > HIST_QUEUE) histWrite(t, nullptr, 0);
    if (histQueued + 7 > HIST_QUEUE) return;
    histQueue[histQueued++] = 'E';
    memcpy(histQueue + histQueued, &t, 4); histQueued += 4;
    histQueue[histQueued++] = (uint8_t)id;
    histQueue[histQueued++] = (uint8_t)on;
}

void histTick() {
    if (!histLoaded) histLoad();
    static uint32_t lastPass = 0, lastInputs = 0, minute = 0;
    uint32_t ms = millis();
    uint32_t dt = ms - lastPass;
    lastPass = ms;
    uint64_t epoch = getCurrentEpoch();
    if (epoch < MIN_UNIX_TIME_64) return;              // clock not set yet
    uint32_t t = (uint32_t)epoch;
    if (dt > 2000) dt = 0;

    for (int i = 0; i < 16; i++) {
        if (histWanted(64 + i)) histSwitch(64 + i, lastRelayOutputs[i], t, dt);
        if (histWanted(80 + i)) histSwitch(80 + i, btnDown[i] && !btnIgnored[i], t, dt);
    }
    if (mcp3Present && ms - lastInputs >= 100) {       // H/L sensors
        uint32_t step = ms - lastInputs > 2000 ? 0 : ms - lastInputs;
        lastInputs = ms;
        bool read = false;
        uint16_t raw = 0;
        for (int i = 0; i < MAX_SENSORS; i++) {
            if (sensors[i].type != SENSOR_TYPE_MCP3 || !histWanted(i)) continue;
            if (!read) { raw = mcp3ReadAll(); read = true; }
            histSwitch(i, (raw >> sensors[i].pin) & 1, t, step);
        }
    }
    histSpan += dt;

    if (t / 60 == minute) return;
    bool first = minute == 0;
    minute = t / 60;
    if (!first) {
        static uint8_t rec[6 + 255 * 5];
        size_t p = 6;
        uint8_t n = 0;
        auto add = [&](int id, float v) {
            if (isnan(v)) return;
            rec[p++] = (uint8_t)id;
            memcpy(rec + p, &v, 4); p += 4;
            n++;
        };
        float span = histSpan ? (float)histSpan : 60000.0f;
        for (int id = 0; id < 255; id++) {
            if (!histWanted(id)) continue;
            bool onOff = (id >= 64 && id < 96) || (id < MAX_SENSORS && sensors[id].type == SENSOR_TYPE_MCP3);
            if (onOff) {
                if (histLast[id] != 255) add(id, min(100.0f, histOnMs[id] * 100.0f / span));
            } else if (id < MAX_SENSORS) {
                float v = getSensorValue(id);
                if (!isnan(v)) add(id, applySensorCalibration(id, v));
            } else if (id >= 96 && id <= 99) {
                if (!pwmCfg.on || !pwmCfg.freq) continue;
                float period = 1000.0f / pwmCfg.freq, high = period * pwmDuty / 100.0f;
                add(id, id == 96 ? pwmDuty : id == 97 ? (float)pwmCfg.freq : id == 98 ? high : period - high);
            } else if (id >= 112 && id < 128) {
                if (chgCfg[id - 112].on) add(id, chgRun[id - 112].state);
            } else if (id >= 128 && id < 160) {        // pulse times of a relay pulsed by a sensor
                int r = id & 15;
                if (cycLen[r]) add(id, (id < 144 ? cycOn[r] : cycLen[r] - cycOn[r]) / 1000.0f);
            } else if (id >= 160 && id < 176) {
                int r = id - 160;
                if (chgCfg[r].on && chgCfg[r].vSen != 255) add(id, durSensorValue(chgCfg[r].vSen));
            } else if (id >= 176 && id < 192) {
                const ChgRun& k = chgRun[id - 176];
                bool charging = (k.state >= CHG_START && k.state <= CHG_HOLD) || k.state == CHG_TRICKLE;
                if (chgCfg[id - 176].on && charging) add(id, (millis() - k.charge) / 60000UL);
            } else if (id == 192) {
                if (WiFi.status() == WL_CONNECTED) add(id, WiFi.RSSI());
            } else if (id == 193) {
                add(id, ESP.getFreeHeap() / 1024);
            } else if (id == 194) {
                add(id, getRTCTemperature());
            }
        }
        rec[0] = 'S';
        memcpy(rec + 1, &t, 4);
        rec[5] = n;
        if (n || histQueued) histWrite(t, n ? rec : nullptr, n ? p : 0);
    }
    memset(histOnMs, 0, sizeof(histOnMs));
    memset(histEvents, 0, sizeof(histEvents));
    histSpan = 0;
}

void histWipe() {
    for (;;) {                                          // delete one file per pass through the list
        String victim;
        fs::File root = LittleFS.open("/");
        for (fs::File f = root.openNextFile(); f; f = root.openNextFile()) {
            String n = f.name();
            if (n.startsWith("/")) n.remove(0, 1);
            if (n.startsWith("h_")) { victim = "/" + n; break; }
        }
        root.close();
        if (!victim.length() || !LittleFS.remove(victim)) return;
    }
}

// only the items that are in use are offered
void handleGetHistory() {
    if (!histLoaded) histLoad();
    DynamicJsonDocument doc(32768);
    JsonArray items = doc.createNestedArray("items");
    auto item = [&](int id, const char* name, const char* kind, const char* unit) {
        JsonObject o = items.createNestedObject();
        o["id"] = id;
        o["n"] = String(name);
        o["k"] = kind;
        o["u"] = String(unit);
    };
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (sensors[i].hidden) continue;
        char unit[9] = {0};
        memcpy(unit, sensors[i].unit, 8);
        if (sensors[i].type == SENSOR_TYPE_MCP3) item(i, sensors[i].name, "d", "");
        else item(i, sensors[i].name, "s", unit);
    }
    for (int i = 0; i < gpioConfig.count && i < 16; i++)
        if (!isRelayHidden(i)) item(64 + i, relayConfigs[i].name, "r", "");
    for (int i = 0; i < 16; i++) {
        int r = btnCfg[i].r;
        if (r < gpioConfig.count && !isRelayHidden(r) && !isBtnHidden(i)) item(80 + i, buttonNameStore.names[i], "b", "");
    }
    if (pwmCfg.on) {
        item(96, "", "p", "%");
        item(97, "", "p", "Hz");
        item(98, "", "p", "ms");
        item(99, "", "p", "ms");
    }
    for (int i = 0; i < gpioConfig.count && i < 16; i++) {
        if (isRelayHidden(i)) continue;
        bool pulsed = false;
        for (int s = 0; s < 8; s++) pulsed = pulsed || adjCfg[i][s].on;
        if (pulsed) {
            item(128 + i, relayConfigs[i].name, "q", "s");
            item(144 + i, relayConfigs[i].name, "q", "s");
        }
        if (chgCfg[i].on) {
            item(112 + i, relayConfigs[i].name, "c", "");
            if (chgCfg[i].vSen != 255) item(160 + i, relayConfigs[i].name, "v", "V");
            item(176 + i, relayConfigs[i].name, "t", "min");
        }
    }
    item(192, "", "h", "dBm");
    item(193, "", "h", "KB");
    if (rtcPresent) item(194, "", "h", "\u00b0C");

    // limits: conditions that compare a sensor with a fixed value
    JsonArray lim = doc.createNestedArray("lim");
    auto limit = [&](int sensor, const char* op, float v, const char* relay) {
        for (JsonObject o : lim) if (o["s"] == sensor && o["v"] == v && !strcmp(o["op"] | "", op)) return;
        if (lim.size() >= 40) return;
        JsonObject o = lim.createNestedObject();
        o["s"] = sensor;
        o["op"] = op;
        o["v"] = v;
        o["r"] = String(relay);
    };
    for (int r = 0; r < gpioConfig.count && r < 16; r++) {
        if (isRelayHidden(r)) continue;
        for (int s = 0; s < 8; s++) {
            const ConditionSet& cs = relayConditions[r].slots[s];
            for (int l = 0; l < cs.count && l < COND_LINES_MAX; l++) {
                const ConditionLine& c = cs.lines[l];
                int sensor = c.leftSource - COND_SRC_SENSOR;
                if (!c.enabled || sensor < 0 || sensor >= MAX_SENSORS) continue;
                float v = c.rightVal1;
                if (c.op == COND_OP_BETWEEN) {
                    limit(sensor, "\u2265", v, relayConfigs[r].name);
                    limit(sensor, "\u2264", c.rightVal2, relayConfigs[r].name);
                } else if (c.rightSource == COND_SRC_CONSTANT) {
                    const char* op = c.op == COND_OP_LT ? "<" : c.op == COND_OP_LE ? "\u2264" :
                                     c.op == COND_OP_GT ? ">" : c.op == COND_OP_GE ? "\u2265" :
                                     c.op == COND_OP_EQ ? "=" : nullptr;
                    if (op) limit(sensor, op, v, relayConfigs[r].name);
                }
            }
        }
    }

    uint64_t epoch = getCurrentEpoch();
    uint32_t t = epoch >= MIN_UNIX_TIME_64 ? (uint32_t)epoch : 0;
    doc["now"] = t;
    JsonArray days = doc.createNestedArray("days");
    if (t) for (uint32_t d = t / 86400UL - HIST_DAYS + 1; d <= t / 86400UL; d++)
        if (LittleFS.exists(histFile(d))) days.add(d);

    String cfg = "{\"g\":[]}";
    fs::File f = LittleFS.open(HIST_CFG, "r");
    if (f) { String s = f.readString(); f.close(); if (s.length()) cfg = s; }
    doc["cfg"] = serialized(cfg);
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleSaveHistory() {
    String body = server.arg("plain");
    if (body.length() == 0 || body.length() > 6000 || !histUse(body)) {
        server.send(400, "application/json", "{\"success\":false}");
        return;
    }
    histLoaded = true;
    fs::File f = LittleFS.open(HIST_CFG, "w");
    bool ok = f && f.print(body) == body.length();
    if (f) f.close();
    server.send(200, "application/json", ok ? "{\"success\":true}" : "{\"success\":false}");
}

// one day per request, so the relays are never held up for long
void handleHistoryDay() {
    uint32_t day = strtoul(server.arg("d").c_str(), nullptr, 10);
    fs::File f = LittleFS.open(histFile(day), "r");
    if (!f) { server.send(404, "text/plain", ""); return; }
    server.streamFile(f, "application/octet-stream");
    f.close();
}

void setupWebServer() {
    server.on("/", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", index_html);
    });
    server.on("/wifi", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", wifi_html);
    });
    server.on("/ntp", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", ntp_html);
    });
    server.on("/ap", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", ap_html);
    });
    server.on("/gpio", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", gpio_html);
    });
    server.on("/system", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", system_html);
    });
    registerHelp(server, ensureAuth);
    server.on("/rename", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", rename_html);
    });
    server.on("/sensors", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", sensor_html);
    });
    server.on("/conditions", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", condition_html);
    });
    // CSS must stay public so the UI still looks correct after login
    server.on("/style.css", HTTP_GET, []() {
        server.send_P(200, "text/css", style_css);
    });
    server.on("/lang.js", HTTP_GET, []() {
        server.sendHeader("Cache-Control", "no-store");
        String js;
        js.reserve(5600);
        js += FPSTR(getLangJs(safeLang()));
        js += FPSTR(lang_common_js);
        server.send(200, "application/javascript; charset=utf-8", js);
    });
    server.on("/api/lang", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send(200, "application/json", String("{\"lang\":\"") + LANG_CODES[safeLang()] + "\"}");
    });
    server.on("/api/lang", HTTP_POST, []() {
        if (!ensureAuth()) return;
        if (!server.hasArg("plain")) { server.send(400, "application/json", "{\"success\":false}"); return; }
        StaticJsonDocument<96> doc;
        if (deserializeJson(doc, server.arg("plain")) || !doc.containsKey("lang")) {
            server.send(400, "application/json", "{\"success\":false}"); return;
        }
        currentLang = langFromCode(doc["lang"] | "en");
        saveExtConfig();
        drawnScreen = 255;
        server.send(200, "application/json", String("{\"success\":true,\"lang\":\"") + LANG_CODES[safeLang()] + "\"}");
    });

    #define AUTH_WRAP(fn) [](){ if (!ensureAuth()) return; fn(); }
    server.on("/api/sensors", HTTP_GET, AUTH_WRAP(handleGetSensors));
    server.on("/api/am2320", HTTP_GET, AUTH_WRAP(amSend));
    server.on("/api/am2320", HTTP_POST, AUTH_WRAP(amSet));
    server.on("/api/sensor/hide", HTTP_POST, AUTH_WRAP(handleSensorHide));
    server.on("/api/sensor/name", HTTP_POST, AUTH_WRAP(handleSensorName));
    server.on("/api/sensor/calibrate", HTTP_POST, AUTH_WRAP(handleSensorCalibrate));
    server.on("/api/buttons", HTTP_GET, AUTH_WRAP(handleGetButtons));
    server.on("/api/button/name", HTTP_POST, AUTH_WRAP(handleButtonName));
    server.on("/button", HTTP_GET, AUTH_WRAP(handleButtonPage));
    server.on("/api/button/hide", HTTP_POST, AUTH_WRAP(handleButtonHide));
    server.on("/api/btncfg", HTTP_GET, AUTH_WRAP(handleGetBtnCfg));
    server.on("/api/btncfg", HTTP_POST, AUTH_WRAP(handleSetBtnCfg));
    server.on("/api/conditions", HTTP_GET, AUTH_WRAP(handleGetConditions));
    server.on("/api/conditions/save", HTTP_POST, AUTH_WRAP(handleSaveConditions));
    server.on("/api/relays", HTTP_GET, AUTH_WRAP(handleGetRelays));
    server.on("/api/relay/manual", HTTP_POST, AUTH_WRAP(handleManualControl));
    server.on("/api/relay/reset", HTTP_POST, AUTH_WRAP(handleResetManual));
    server.on("/api/relay/save", HTTP_POST, AUTH_WRAP(handleSaveRelay));
    server.on("/api/relay/name", HTTP_POST, AUTH_WRAP(handleRelayName));
    server.on("/api/time", HTTP_GET, AUTH_WRAP(handleGetTime));
    server.on("/api/time/browser-sync", HTTP_POST, AUTH_WRAP(handleBrowserTimeSync));
    server.on("/api/wifi", HTTP_GET, AUTH_WRAP(handleGetWiFi));
    server.on("/api/wifi", HTTP_POST, AUTH_WRAP(handleSaveWiFi));
    server.on("/api/wifi/scan", HTTP_POST, AUTH_WRAP(handleWiFiScanStart));
    server.on("/api/wifi/scan", HTTP_GET, AUTH_WRAP(handleWiFiScanResults));
    server.on("/api/ntp", HTTP_GET, AUTH_WRAP(handleGetNTP));
    server.on("/api/ntp", HTTP_POST, AUTH_WRAP(handleSaveNTP));
    server.on("/api/ntp/sync", HTTP_POST, AUTH_WRAP(handleSyncNTP));
    server.on("/api/timezones", HTTP_GET, []() {
        DynamicJsonDocument doc(4096);
        JsonArray zones = doc.createNestedArray("timezones");
        for (uint8_t i = 0; i < TZ_TABLE_SIZE; i++) {
            JsonObject z = zones.createNestedObject();
            z["id"]     = i;
            z["name"]   = TZ_TABLE[i].name;
            z["offset"] = TZ_TABLE[i].std_offset;
            z["dst"]    = (TZ_TABLE[i].dst_offset != 0);
        }
        String resp;
        serializeJson(doc, resp);
        server.send(200, "application/json", resp);
    });
    server.on("/api/ap", HTTP_GET, AUTH_WRAP(handleGetAP));
    server.on("/api/ap", HTTP_POST, AUTH_WRAP(handleSaveAP));
    server.on("/api/gpio", HTTP_GET, AUTH_WRAP(handleGetGPIOConfig));
    server.on("/api/gpio/hide", HTTP_POST, AUTH_WRAP(handleHideGPIO));
    server.on("/api/gpio/toggle-active-low", HTTP_POST, AUTH_WRAP(handleToggleActiveLow));
    server.on("/api/gpio/global-mode", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send(200, "application/json",
            "{\"mode\":" + String(extConfig.global_active_mode) + "}");
    });
    server.on("/api/gpio/global-mode", HTTP_POST, AUTH_WRAP(handleGlobalActiveMode));
    server.on("/api/system", HTTP_GET, AUTH_WRAP(handleGetSystem));
    server.on("/api/password", HTTP_POST, handleSaveWebPassword);
    server.on("/api/reset", HTTP_POST, AUTH_WRAP(handleReset));
    xTaskCreatePinnedToCore(ghTask, "github", 12288, nullptr, 1, nullptr, 0);
    server.on("/api/github", HTTP_GET, AUTH_WRAP(handleGitHubState));
    server.on("/api/github/check", HTTP_POST, AUTH_WRAP(handleGitHubCheck));
    server.on("/api/github/install", HTTP_POST, AUTH_WRAP(handleGitHubInstall));
    server.on("/history", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", history_html);
    });
    server.on("/api/history", HTTP_GET, AUTH_WRAP(handleGetHistory));
    server.on("/api/history/config", HTTP_POST, AUTH_WRAP(handleSaveHistory));
    server.on("/api/history/day", HTTP_GET, AUTH_WRAP(handleHistoryDay));
    server.on("/api/backup", HTTP_GET, AUTH_WRAP(handleBackup));
    server.on("/api/restore", HTTP_POST, handleRestore, handleRestoreUpload);
    server.on("/api/update", HTTP_POST, handleUpdate, handleUpdateUpload);
    server.on("/api/rollback", HTTP_POST, AUTH_WRAP(handleRollback));
    server.on("/api/factory-reset", HTTP_POST, AUTH_WRAP(handleFactoryReset));
    server.on("/hotspot-detect.html", HTTP_GET, []() {
        server.send(200, "text/html",
            "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>");
    });
    server.on("/library/test/success.html", HTTP_GET, []() {
        server.send(200, "text/html",
            "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>");
    });
    server.on("/generate_204", HTTP_GET, []() {
        server.sendHeader("Location", "http://" + WiFi.softAPIP().toString() + "/", true);
        server.send(302, "text/plain", "");
    });
    server.on("/success.txt",   HTTP_GET, []() { server.send(200, "text/plain", "success\n"); });
    server.on("/canonical.html", HTTP_GET, []() {
        server.sendHeader("Location", "http://" + WiFi.softAPIP().toString() + "/", true);
        server.send(302, "text/plain", "");
    });
    server.on("/connecttest.txt", HTTP_GET, []() {
        server.send(200, "text/plain", "Microsoft Connect Test");
    });
    server.on("/ncsi.txt", HTTP_GET, []() {
        server.send(200, "text/plain", "Microsoft NCSI");
    });
    server.on("/redirect", HTTP_GET, []() {
        server.sendHeader("Location", "http://" + WiFi.softAPIP().toString() + "/", true);
        server.send(302, "text/plain", "");
    });
    // Avoid browsers hammering onNotFound
    server.on("/favicon.ico", HTTP_GET, []() {
        server.send(204);
    });
    server.onNotFound([]() {
        // Captive portal only when the client is talking to the SoftAP
        IPAddress apIP = WiFi.softAPIP();
        IPAddress ifIP = server.client().localIP();   // interface the client connected to
        if (ifIP == apIP) {
            server.sendHeader("Location", "http://" + apIP.toString() + "/", true);
            server.send(302, "text/plain", "");
        } else {
            // Access via STA / LAN: do not bounce to 192.168.4.1
            server.send(404, "text/plain", "Not Found");
        }
    });
    registerBoardImages(server);
    registerDuration(server, ensureAuth);
    chargerBegin();
    server.on("/api/charger", HTTP_GET,  [](){ if (!ensureAuth()) return; handleGetCharger(); });
    server.on("/api/charger", HTTP_POST, [](){ if (!ensureAuth()) return; handleSaveCharger(); });
    pwmBegin();
    server.on("/api/pwm", HTTP_GET,  [](){ if (!ensureAuth()) return; handleGetPwm(); });
    server.on("/api/pwm", HTTP_POST, [](){ if (!ensureAuth()) return; handleSavePwm(); });
    registerDisplaySensors();
        server.begin();
}

// =============================================================================
//  API HANDLERS
// =============================================================================
void handleGetRelays() {
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "application/json", "");
    server.sendContent("[");
    if (gpioConfig.count > 0) {
        DynamicJsonDocument relayDoc(16384);
        for (int i = 0; i < gpioConfig.count; i++) {
            relayDoc.clear();
            if (i > 0) server.sendContent(",");
            relayDoc["state"] = lastRelayOutputs[i];
            relayDoc["manual"] = relayConfigs[i].manualOverride;
            relayDoc["override"] = buttonOverrideOn[i];
            relayDoc["forceOff"] = buttonForceOff[i];
            relayDoc["maxTime"] = durExpired[i];
            relayDoc["name"] = String(relayConfigs[i].name);
            relayDoc["pin"] = getRelayPin(i);
            relayDoc["hidden"] = isRelayHidden(i);
            JsonArray schedules = relayDoc.createNestedArray("schedules");
            for (int s = 0; s < 8; s++) {
                JsonObject sch = schedules.createNestedObject();
                sch["startHour"] = relayConfigs[i].schedule.startHour[s];
                sch["startMinute"] = relayConfigs[i].schedule.startMinute[s];
                sch["startSecond"] = relayConfigs[i].schedule.startSecond[s];
                sch["stopHour"] = relayConfigs[i].schedule.stopHour[s];
                sch["stopMinute"] = relayConfigs[i].schedule.stopMinute[s];
                sch["stopSecond"] = relayConfigs[i].schedule.stopSecond[s];
                sch["enabled"] = relayConfigs[i].schedule.enabled[s];
                {
                    JsonArray dArr = sch.createNestedArray("daysByMonth");
                    JsonArray mdArr = sch.createNestedArray("monthDaysByMonth");
                    for (int m = 0; m < 12; m++) {
                        dArr.add(relayConfigs[i].schedule.days[s][m]);
                        mdArr.add(relayConfigs[i].schedule.monthDays[s][m]);
                    }
                }
                // legacy single fields = month 0 (compat)
                sch["days"] = relayConfigs[i].schedule.days[s][0];
                sch["monthDays"] = relayConfigs[i].schedule.monthDays[s][0];
                sch["monthMask"] = relayConfigs[i].schedule.monthMask[s] & 0x0FFF;
                sch["allDay"] = (relayConfigs[i].schedule.monthMask[s] & 0x8000) != 0;
            }
            String chunk;
            size_t written = serializeJson(relayDoc, chunk);
            if (written == 0) {
                server.sendContent("{}");
            } else {
                server.sendContent(chunk);
            }
            yield();
        }
    }
    server.sendContent("]");
}

void handleManualControl() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<128> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("relay") || !doc["relay"].is<int>() ||
        !doc.containsKey("state") || !doc["state"].is<bool>()) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"Missing or invalid relay/state\"}");
        return;
    }
    int relay = doc["relay"];
    bool state = doc["state"];
    if (relay >= 0 && relay < gpioConfig.count && !isRelayHidden(relay)) {
        bool needsSave = (!relayConfigs[relay].manualOverride) ||
                         (relayConfigs[relay].manualState != state);
        relayConfigs[relay].manualOverride = true;
        relayConfigs[relay].manualState    = state;
        durationReset(relay);
        buttonOverrideOn[relay] = false;
        buttonForceOff[relay]   = false;
        scheduleActiveCache[relay] = false;
        setRelayOutput(relay, state);
        lastRelayOutputs[relay] = state;
        lastDebouncedStateGlobal[relay] = state;
        lastStateChangeGlobal[relay] = millis();
        if (needsSave) {
            saveConfiguration();
        }
        triggerManualDisplayEvent(relay);
        drawnScreen = 255;
        server.send(200, "application/json", "{\"success\":true}");
    } else {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid relay\"}");
    }
}

void handleResetManual() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<64> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("relay") || !doc["relay"].is<int>()) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"Missing or invalid relay\"}");
        return;
    }
    int relay = doc["relay"];
    if (relay >= 0 && relay < gpioConfig.count && !isRelayHidden(relay)) {
        relayConfigs[relay].manualOverride = false;
        buttonOverrideOn[relay] = false;
        buttonForceOff[relay]   = false;
        updateScheduleCache();
        bool targetState = scheduleActiveCache[relay] && scheduleConditionMet[relay];
        setRelayOutput(relay, targetState);
        lastRelayOutputs[relay] = targetState;
        lastDebouncedStateGlobal[relay] = targetState;
        lastStateChangeGlobal[relay] = millis();
        saveConfiguration();
        triggerManualDisplayEvent(relay);
        drawnScreen = 255;
        server.send(200, "application/json", "{\"success\":true}");
    } else {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid relay\"}");
    }
}

void handleSaveRelay() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    DynamicJsonDocument doc(16384);
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json",
            String("{\"success\":false,\"error\":\"Bad JSON: ") + err.c_str() + "\"}");
        return;
    }
    if (!doc.containsKey("relay") || !doc["relay"].is<int>()) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"Missing or invalid relay\"}");
        return;
    }
    int relay = doc["relay"];
    if (relay < 0 || relay >= gpioConfig.count) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid relay\"}");
        return;
    }
    if (!doc.containsKey("schedules") || !doc["schedules"].is<JsonArray>()) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"Missing or invalid schedules\"}");
        return;
    }
    JsonArray schedules = doc["schedules"].as<JsonArray>();
    int s = 0;
    for (JsonObject sch : schedules) {
        if (s >= 8) break;
        int32_t shRaw = sch["startHour"]   | 0;
        int32_t smRaw = sch["startMinute"] | 0;
        int32_t ssRaw = sch["startSecond"] | 0;
        int32_t ehRaw = sch["stopHour"]    | 0;
        int32_t emRaw = sch["stopMinute"]  | 0;
        int32_t esRaw = sch["stopSecond"]  | 0;
        uint8_t sh = (uint8_t)((shRaw < 0) ? 0 : (shRaw > 23) ? 23 : shRaw);
        uint8_t sm = (uint8_t)((smRaw < 0) ? 0 : (smRaw > 59) ? 59 : smRaw);
        uint8_t ss = (uint8_t)((ssRaw < 0) ? 0 : (ssRaw > 59) ? 59 : ssRaw);
        uint8_t eh = (uint8_t)((ehRaw < 0) ? 0 : (ehRaw > 23) ? 23 : ehRaw);
        uint8_t em = (uint8_t)((emRaw < 0) ? 0 : (emRaw > 59) ? 59 : emRaw);
        uint8_t es = (uint8_t)((esRaw < 0) ? 0 : (esRaw > 59) ? 59 : esRaw);
        relayConfigs[relay].schedule.startHour[s]   = sh;
        relayConfigs[relay].schedule.startMinute[s] = sm;
        relayConfigs[relay].schedule.startSecond[s] = ss;
        relayConfigs[relay].schedule.stopHour[s]    = eh;
        relayConfigs[relay].schedule.stopMinute[s]  = em;
        relayConfigs[relay].schedule.stopSecond[s]  = es;
        if (sch.containsKey("enabled")) {
            relayConfigs[relay].schedule.enabled[s] = sch["enabled"].as<bool>();
        } else {
            relayConfigs[relay].schedule.enabled[s] = false;
        }
        if (sch["daysByMonth"].is<JsonArray>() && sch["monthDaysByMonth"].is<JsonArray>()) {
            JsonArray dArr = sch["daysByMonth"].as<JsonArray>();
            JsonArray mdArr = sch["monthDaysByMonth"].as<JsonArray>();
            for (int m = 0; m < 12; m++) {
                relayConfigs[relay].schedule.days[s][m] =
                    (m < (int)dArr.size()) ? (dArr[m].as<uint8_t>() & 0x7F) : 0;
                relayConfigs[relay].schedule.monthDays[s][m] =
                    (m < (int)mdArr.size()) ? (mdArr[m].as<uint32_t>() & 0x7FFFFFFFUL) : 0;
            }
        } else {
            // Legacy: one mask → copy into every month
            uint8_t d = sch.containsKey("days") ? (sch["days"].as<uint8_t>() & 0x7F) : 0;
            uint32_t md = 0;
            if (sch.containsKey("monthDays")) md = sch["monthDays"].as<uint32_t>() & 0x7FFFFFFFUL;
            for (int m = 0; m < 12; m++) {
                relayConfigs[relay].schedule.days[s][m] = d;
                relayConfigs[relay].schedule.monthDays[s][m] = md;
            }
        }
        if (sch.containsKey("monthMask")) {
            relayConfigs[relay].schedule.monthMask[s] = sch["monthMask"].as<uint16_t>() & 0x0FFF;
        } else {
            relayConfigs[relay].schedule.monthMask[s] = MONTH_ALL;
        }
        if (sch["allDay"] | false) relayConfigs[relay].schedule.monthMask[s] |= 0x8000;
        s++;
    }
    for (; s < 8; s++) {
        relayConfigs[relay].schedule.startHour[s]   = 0;
        relayConfigs[relay].schedule.startMinute[s] = 0;
        relayConfigs[relay].schedule.startSecond[s] = 0;
        relayConfigs[relay].schedule.stopHour[s]    = 0;
        relayConfigs[relay].schedule.stopMinute[s]  = 0;
        relayConfigs[relay].schedule.stopSecond[s]  = 0;
        relayConfigs[relay].schedule.enabled[s]     = false;
        for (int m = 0; m < 12; m++) {
            relayConfigs[relay].schedule.days[s][m] = 0;
            relayConfigs[relay].schedule.monthDays[s][m] = 0;
        }
        relayConfigs[relay].schedule.monthMask[s] = 0;
    }
    saveConfiguration();
    // New timer settings cancel Button ON/OFF mode
    buttonOverrideOn[relay] = false;
    buttonForceOff[relay]   = false;
    drawnScreen = 255;
    updateScheduleCache();
    server.send(200, "application/json", "{\"success\":true}");
}

void handleRelayName() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<128> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("relay") || !doc["relay"].is<int>()) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"Missing or invalid relay\"}");
        return;
    }
    int relay = doc["relay"];
    const char* name = doc["name"];
    if (relay >= 0 && relay < gpioConfig.count && name) {
        size_t nlen = strlen(name);
        if (nlen == 0) {
            server.send(400, "application/json",
                "{\"success\":false,\"error\":\"Name cannot be empty\"}");
            return;
        }
        if (nlen > 15) {
            nlen = 15;
            while (nlen > 0 && (((uint8_t)name[nlen]) & 0xC0) == 0x80) {
                nlen--;
            }
            if (nlen == 0) {
                const char* def = "Relay";
                memcpy(relayConfigs[relay].name, def, strlen(def));
                relayConfigs[relay].name[strlen(def)] = '\0';
                saveConfiguration();
                server.send(200, "application/json", "{\"success\":true}");
                return;
            }
        }
        memcpy(relayConfigs[relay].name, name, nlen);
        relayConfigs[relay].name[nlen] = '\0';
        saveConfiguration();
        server.send(200, "application/json", "{\"success\":true}");
    } else {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid data\"}");
    }
}

void handleGetTime() {
    pageVisited = true;
    String ts = "--:--:--";
    String ds = "--.--.----";
    String ws = "";
    uint64_t utcEp = getCurrentEpoch();
    if (utcEp >= MIN_UNIX_TIME_64) {
        uint64_t localEp = getLocalEpoch(utcEp);
        struct tm* t = gmtime64(&localEp);
        if (t) {
            char buf[12];
            sprintf(buf, "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
            ts = buf;
            char dbuf[16];
            snprintf(dbuf, sizeof(dbuf), "%02d.%02d.%04d", t->tm_mday, t->tm_mon + 1,
                     t->tm_year + 1900);
            ds = dbuf;
            ws = trWday(t->tm_wday);
        }
    }
    String timeSourceStr = "none";
    if (timeSource == TIME_SOURCE_NTP) timeSourceStr = "ntp";
    else if (timeSource == TIME_SOURCE_BROWSER) timeSourceStr = "browser";
    else if (timeSource == TIME_SOURCE_RTC) timeSourceStr = "rtc";
    unsigned long rtcSyncAge = (lastRTCDSync > 0)
        ? (millis() - lastRTCDSync) / 1000UL
        : 0xFFFFFFFFUL;
    unsigned long ntpSyncAge = (lastNTPSync > 0)
        ? (millis() - lastNTPSync) / 1000UL
        : 0xFFFFFFFFUL;
    String authorityStr = "none";
    if (utcEp < MIN_UNIX_TIME_64) {
        authorityStr = "none";
    } else if (timeSource == TIME_SOURCE_NTP && lastNTPSync > 0 &&
               !timeHasElapsed(millis(), lastNTPSync, getNTPInterval() * 2UL)) {
        authorityStr = "ntp";
    } else if (timeSource == TIME_SOURCE_BROWSER && lastBrowserSync > 0 &&
               !timeHasElapsed(millis(), lastBrowserSync, 86400000UL)) {
        authorityStr = "browser";
    } else if (rtcPresent && rtcTimeValid) {
        authorityStr = "ds3231";
    } else if (rtcInitialized && internalEpoch > 0) {
        authorityStr = "internal_rtc";
    } else {
        authorityStr = "none";
    }
    bool authorityStale = false;
    if (authorityStr == "ntp" && ntpSyncAge != 0xFFFFFFFFUL &&
        timeHasElapsed(millis(), lastNTPSync, getNTPInterval())) {
        authorityStale = true;
    }
    int32_t dstOff = (utcEp >= MIN_UNIX_TIME_64) ? currentDstOffset(utcEp) : 0;
    bool dstOn = (dstOff != 0);
    String tzName = String(sysConfig.tz_name);
    String resp = "{\"time\":\"" + ts + "\",\"date\":\"" + ds + "\",\"weekday\":\"" + ws + "\",\"wifi\":" +
                  String(wifiConnected ? "true" : "false") + ",\"ntp\":" +
                  String((timeSource == TIME_SOURCE_NTP) ? "true" : "false") +
                  ",\"timeSource\":\"" + timeSourceStr +
                  "\",\"authority\":\"" + authorityStr +
                  "\",\"authorityStale\":" + String(authorityStale ? "true" : "false") +
                  ",\"rtcPresent\":" + String(rtcPresent ? "true" : "false") +
                  ",\"rtcSynced\":" + String(rtcTimeValid ? "true" : "false") +
                  ",\"rtcSyncAge\":" + String(rtcSyncAge) +
                  ",\"ntpSyncAge\":" + String(ntpSyncAge) +
                  ",\"dstActive\":" + String(dstOn ? "true" : "false") +
                  ",\"dstOffset\":" + String(dstOff) +
                  ",\"tzName\":\"" + tzName + "\"}";
    server.send(200, "application/json", resp);
}

void handleGetWiFi() {
    DynamicJsonDocument doc(512);
    doc["ssid"] = sysConfig.sta_ssid;
    doc["connected"] = wifiConnected;
    doc["ip"] = WiFi.localIP().toString();
    doc["rssi"] = wifiConnected ? (int)WiFi.RSSI() : 0;
    doc["sta_enabled"] = extConfig.sta_enabled ? true : false;
    doc["useStatic"] = extConfig.reserved[2] ? true : false;
    char buf[16];
    snprintf(buf, sizeof(buf), "%u.%u.%u.%u",
        extConfig.reserved[3], extConfig.reserved[4],
        extConfig.reserved[5], extConfig.reserved[6]);
    doc["staticIp"] = buf;
    snprintf(buf, sizeof(buf), "%u.%u.%u.%u",
        extConfig.reserved[7], extConfig.reserved[8],
        extConfig.reserved[9], extConfig.reserved[10]);
    doc["gateway"] = buf;
    snprintf(buf, sizeof(buf), "%u.%u.%u.%u",
        extConfig.reserved[11], extConfig.reserved[12],
        extConfig.reserved[13], extConfig.reserved[14]);
    doc["subnet"] = buf;
    snprintf(buf, sizeof(buf), "%u.%u.%u.%u",
        extConfig.reserved[15], extConfig.reserved[16],
        extConfig.reserved[17], extConfig.reserved[18]);
    doc["dns"] = buf;
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

// Parse "a.b.c.d" into 4 bytes; return false if invalid
static bool parseIPv4(const char* s, uint8_t out[4]) {
    if (!s || !s[0]) return false;
    int a, b, c, d;
    if (sscanf(s, "%d.%d.%d.%d", &a, &b, &c, &d) != 4) return false;
    if (a < 0 || a > 255 || b < 0 || b > 255 || c < 0 || c > 255 || d < 0 || d > 255) return false;
    out[0] = (uint8_t)a; out[1] = (uint8_t)b; out[2] = (uint8_t)c; out[3] = (uint8_t)d;
    return true;
}

void handleSaveWiFi() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<512> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (doc.containsKey("sta_enabled")) {
        bool enable = doc["sta_enabled"];
        setWiFiStationEnabled(enable);
        server.send(200, "application/json", "{\"success\":true,\"sta_enabled\":" + String(enable ? "true" : "false") + "}");
        return;
    }
    const char* ssidRaw = doc["ssid"];
    if (!ssidRaw) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid SSID\"}");
        return;
    }
    char ssidTrim[64];
    size_t rawLen = strlen(ssidRaw);
    if (rawLen >= sizeof(ssidTrim)) rawLen = sizeof(ssidTrim) - 1;
    size_t s0 = 0;
    while (s0 < rawLen && isspace((unsigned char)ssidRaw[s0])) s0++;
    size_t s1 = rawLen;
    while (s1 > s0 && isspace((unsigned char)ssidRaw[s1 - 1])) s1--;
    size_t outLen = s1 - s0;
    memcpy(ssidTrim, ssidRaw + s0, outLen);
    ssidTrim[outLen] = '\0';
    const char* ssid = ssidTrim;
    if (strlen(ssid) > 0 && strlen(ssid) < 32) {
        bool ssidChanged = (strcmp(sysConfig.sta_ssid, ssid) != 0);
        bool passChanged = false;
        strncpy(sysConfig.sta_ssid, ssid, 31);
        sysConfig.sta_ssid[31] = '\0';
        if (doc.containsKey("password")) {
            if (doc["password"].is<const char*>()) {
                const char* pw = doc["password"];
                if (pw && strlen(pw) > 0) {
                    passChanged = (strcmp(sysConfig.sta_password, pw) != 0);
                    strncpy(sysConfig.sta_password, pw, 63);
                    sysConfig.sta_password[63] = '\0';
                } else {
                    passChanged = (sysConfig.sta_password[0] != '\0');
                    sysConfig.sta_password[0] = '\0';
                }
            } else {
                passChanged = (sysConfig.sta_password[0] != '\0');
                sysConfig.sta_password[0] = '\0';
            }
        } else if (ssidChanged) {
            passChanged = (sysConfig.sta_password[0] != '\0');
            sysConfig.sta_password[0] = '\0';
        }
        // Optional static IP / DHCP settings in same save
        bool ipConfigChanged = false;
        if (doc.containsKey("useStatic")) {
            bool useStatic = doc["useStatic"] | false;
            uint8_t newFlag = useStatic ? 1 : 0;
            if (extConfig.reserved[2] != newFlag) {
                extConfig.reserved[2] = newFlag;
                ipConfigChanged = true;
            }
            if (useStatic) {
                uint8_t ip[4], gw[4], sn[4], dns[4];
                const char* sip  = doc["staticIp"] | "";
                const char* sgw  = doc["gateway"]  | "";
                const char* ssn  = doc["subnet"]   | "255.255.255.0";
                const char* sdns = doc["dns"]      | "";
                if (!parseIPv4(sip, ip) || !parseIPv4(sgw, gw) || !parseIPv4(ssn, sn)) {
                    server.send(400, "application/json",
                        "{\"success\":false,\"error\":\"Invalid IP, gateway or subnet\"}");
                    return;
                }
                if (!parseIPv4(sdns, dns)) {
                    // default DNS = gateway
                    memcpy(dns, gw, 4);
                }
                if (memcmp(&extConfig.reserved[3],  ip,  4) ||
                    memcmp(&extConfig.reserved[7],  gw,  4) ||
                    memcmp(&extConfig.reserved[11], sn,  4) ||
                    memcmp(&extConfig.reserved[15], dns, 4)) {
                    memcpy(&extConfig.reserved[3],  ip,  4);
                    memcpy(&extConfig.reserved[7],  gw,  4);
                    memcpy(&extConfig.reserved[11], sn,  4);
                    memcpy(&extConfig.reserved[15], dns, 4);
                    ipConfigChanged = true;
                }
            }
            if (ipConfigChanged) saveExtConfig();
        }
        saveConfiguration();
        if (extConfig.sta_enabled && (ssidChanged || passChanged || ipConfigChanged)) {
            wifiPausedForScan = false;
            WiFi.disconnect(false, false);
            delay(500);
            wifiConnected = false;
            wifiConnecting = true;
            wifiConnectStart = millis();
            wifiReconnectAttempts = 0;
            wifiGiveUpUntil = 0;
            if (WiFi.getMode() != WIFI_AP_STA) {
                WiFi.mode(WIFI_AP_STA);
            }
            applyStaNetworkConfig();
            WiFi.begin(sysConfig.sta_ssid, sysConfig.sta_password);
        }
        server.send(200, "application/json", "{\"success\":true}");
    } else {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid SSID\"}");
    }
}

void handleWiFiScanStart() {
    if (!extConfig.sta_enabled) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"WiFi station is disabled\"}");
        return;
    }
    if (wifiConnecting && !wifiConnected && !wifiPausedForScan) {
        pauseWiFiForScan();
    }
    if (!scanInProgress) {
        scanInProgress  = true;
        scanResultCount = -1;
        scanStartTime   = millis();
        if (WiFi.getMode() == WIFI_AP) {
            WiFi.mode(WIFI_AP_STA);
        }
        WiFi.scanNetworks(true, true);
    }
    server.send(202, "application/json", "{\"scanning\":true}");
}

void handleWiFiScanResults() {
    if (scanInProgress) {
        int n = WiFi.scanComplete();
        if (n == WIFI_SCAN_RUNNING) {
            server.send(200, "application/json", "{\"scanning\":true}");
            return;
        }
        scanResultCount = (n >= 0) ? n : -1;
        scanInProgress  = false;
        if (wifiPausedForScan) {
            wifiPauseUntil = millis() + 5000;
        }
    }
    if (scanResultCount < 0) {
        server.send(200, "application/json", "{\"scanning\":false,\"networks\":[]}");
        return;
    }
    DynamicJsonDocument doc(8192);
    doc["scanning"] = false;
    JsonArray nets = doc.createNestedArray("networks");
    for (int i = 0; i < scanResultCount && i < 30; i++) {
        String ssid = WiFi.SSID(i);
        if (ssid.length() == 0) continue;
        JsonObject n = nets.createNestedObject();
        n["ssid"] = ssid;
        n["rssi"] = WiFi.RSSI(i);
        n["enc"]  = (WiFi.encryptionType(i) != WIFI_AUTH_OPEN);
    }
    WiFi.scanDelete();
    scanResultCount = -1;
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleGetNTP() {
    DynamicJsonDocument doc(512);
    doc["ntpServer"] = sysConfig.ntp_server;
    doc["gmtOffset"] = sysConfig.gmt_offset;
    doc["daylightOffset"] = sysConfig.daylight_offset;
    doc["syncHours"] = extConfig.ntp_sync_hours;
    doc["globalActiveMode"] = extConfig.global_active_mode;
    doc["tzName"] = sysConfig.tz_name;
    doc["tzRuleId"] = sysConfig.tz_rule_id;
    doc["tzAutoDst"] = sysConfig.tz_auto_dst ? 1 : 0;
    uint64_t now = getCurrentEpoch();
    int32_t dstOff = (now >= MIN_UNIX_TIME_64) ? currentDstOffset(now) : 0;
    doc["dstOffset"] = dstOff;
    doc["dstActive"] = (dstOff != 0);
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleSaveNTP() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<384> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    bool hasNtpServer = doc.containsKey("ntpServer");
    bool hasTzName    = doc.containsKey("tzName");
    bool hasGmtOffset = doc.containsKey("gmtOffset") && !hasTzName;
    bool hasDstOffset = doc.containsKey("daylightOffset") && !hasTzName;
    bool hasSyncHours = doc.containsKey("syncHours");
    if (hasNtpServer) {
        const char* srv = doc["ntpServer"];
        if (!srv || strlen(srv) == 0 || strlen(srv) >= 48) {
            server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid NTP server\"}");
            return;
        }
    }
    uint8_t newTzId = 0;
    const char* newTzName = nullptr;
    if (hasTzName) {
        newTzName = doc["tzName"];
        if (!newTzName || strlen(newTzName) == 0 || strlen(newTzName) >= 32) {
            server.send(400, "application/json",
                "{\"success\":false,\"error\":\"Invalid timezone name\"}");
            return;
        }
        if (strcmp(newTzName, "Manual") != 0) {
            newTzId = findTzByName(newTzName);
            if (newTzId >= TZ_TABLE_SIZE) {
                server.send(400, "application/json",
                    "{\"success\":false,\"error\":\"Unknown timezone\"}");
                return;
            }
        } else {
            newTzId = TZ_TABLE_SIZE;
        }
    }
    int32_t newGmtOffset = 0;
    if (hasGmtOffset) {
        newGmtOffset = doc["gmtOffset"] | 0;
        if (newGmtOffset > 50400) newGmtOffset = 50400;
        if (newGmtOffset < -50400) newGmtOffset = -50400;
    }
    int32_t newDstOffset = 0;
    if (hasDstOffset) {
        newDstOffset = doc["daylightOffset"] | 0;
        if (newDstOffset > 7200) newDstOffset = 7200;
        if (newDstOffset < -7200) newDstOffset = -7200;
    }
    uint8_t newSyncHours = 0;
    if (hasSyncHours) {
        int32_t syncHoursRaw = doc["syncHours"] | 0;
        if (syncHoursRaw < 1 || syncHoursRaw > 24) {
            server.send(400, "application/json",
                "{\"success\":false,\"error\":\"syncHours must be 1-24\"}");
            return;
        }
        newSyncHours = (uint8_t)syncHoursRaw;
    }
    bool changed = false;
    bool tzChanged = false;
    if (hasNtpServer) {
        strncpy(sysConfig.ntp_server, doc["ntpServer"], 47);
        sysConfig.ntp_server[47] = '\0';
        changed = true;
    }
    if (newTzName) {
        strncpy(sysConfig.tz_name, newTzName, 31);
        sysConfig.tz_name[31] = '\0';
        if (newTzId < TZ_TABLE_SIZE) {
            sysConfig.tz_rule_id  = newTzId;
            sysConfig.gmt_offset  = TZ_TABLE[newTzId].std_offset;
            sysConfig.daylight_offset = 0;
            sysConfig.tz_auto_dst = 1;
        } else {
            sysConfig.tz_rule_id  = TZ_TABLE_SIZE;
            sysConfig.tz_auto_dst = 0;
            sysConfig.daylight_offset = 0;
        }
        changed = true;
        tzChanged = true;
    }
    if (hasGmtOffset) {
        sysConfig.gmt_offset = newGmtOffset;
        strcpy(sysConfig.tz_name, "Manual");
        sysConfig.tz_auto_dst = 0;
        changed = true;
        tzChanged = true;
    }
    if (hasDstOffset) {
        sysConfig.daylight_offset = newDstOffset;
        changed = true;
        tzChanged = true;
    }
    if (hasSyncHours) {
        extConfig.ntp_sync_hours = newSyncHours;
        saveExtConfig();
        changed = true;
    }
    if (!changed) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No fields to update\"}");
        return;
    }
    saveConfiguration();
    if (tzChanged) {
        invalidateDstCache();
        updateScheduleCache();
    }
    if (hasNtpServer) {
        ntpAsyncStage = 0;
        ntpAsyncState = NTP_STATE_IDLE;
        ntpRetryCount = 0;
        lastNTPSync = 0;
        lastNTPAttempt = 0;
    }
    server.send(200, "application/json", "{\"success\":true}");
}

void handleSyncNTP() {
    if (!wifiConnected || !extConfig.sta_enabled) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"WiFi not connected or station disabled\"}");
        return;
    }
    if (ntpAsyncStage != 0 || ntpAsyncState == NTP_STATE_CONNECTING) {
        server.send(200, "application/json",
            "{\"success\":true,\"message\":\"NTP sync already in progress\"}");
        return;
    }
    lastNTPSync = 0;
    lastNTPAttempt = 0;
    server.send(200, "application/json", "{\"success\":true,\"message\":\"NTP sync initiated\"}");
}

void handleGetAP() {
    DynamicJsonDocument doc(256);
    doc["ap_ssid"] = sysConfig.ap_ssid;
    doc["ap_password"] = "";
    doc["ap_channel"] = extConfig.ap_channel;
    doc["ap_hidden"] = extConfig.ap_hidden ? true : false;
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleSaveAP() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<512> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    const char* ssid = doc["ap_ssid"];
    const char* pw   = doc["ap_password"];
    bool ssidChanged = false;
    bool passChanged = false;
    bool channelChanged = false;
    bool hiddenChanged = false;
    if (ssid && strlen(ssid) > 0 && strlen(ssid) < 32) {
        ssidChanged = (strcmp(sysConfig.ap_ssid, ssid) != 0);
        strncpy(sysConfig.ap_ssid, ssid, 31);
        sysConfig.ap_ssid[31] = '\0';
    } else if (ssid && strlen(ssid) == 0) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"SSID cannot be empty\"}");
        return;
    } else if (ssid && strlen(ssid) >= 32) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"SSID must be 31 characters or less\"}");
        return;
    }
    if (pw) {
        size_t pwLen = strlen(pw);
        if (pwLen == 0) {
            if (doc.containsKey("ap_password")) {
                passChanged = (sysConfig.ap_password[0] != '\0');
                sysConfig.ap_password[0] = '\0';
            }
        } else if (pwLen >= 8 && pwLen <= 31) {
            passChanged = (strcmp(sysConfig.ap_password, pw) != 0);
            strncpy(sysConfig.ap_password, pw, 31);
            sysConfig.ap_password[31] = '\0';
        } else if (pwLen > 31) {
            server.send(400, "application/json",
                "{\"success\":false,\"error\":\"Password must be 31 characters or less\"}");
            return;
        } else {
            server.send(400, "application/json",
                "{\"success\":false,\"error\":\"Password must be 8-31 characters or empty\"}");
            return;
        }
    }
    if (doc.containsKey("ap_channel")) {
        int chRaw = doc["ap_channel"] | 0;
        if (chRaw < 1 || chRaw > 13) {
            server.send(400, "application/json",
                "{\"success\":false,\"error\":\"Channel must be 1-13\"}");
            return;
        }
        uint8_t ch = (uint8_t)chRaw;
        if (ch != extConfig.ap_channel) {
            extConfig.ap_channel = ch;
            channelChanged = true;
        }
    }
    if (doc.containsKey("ap_hidden")) {
        bool newHidden = doc["ap_hidden"] ? 1 : 0;
        if (newHidden != extConfig.ap_hidden) {
            extConfig.ap_hidden = newHidden;
            hiddenChanged = true;
        }
    }
    if (ssidChanged || passChanged) saveConfiguration();
    if (channelChanged || hiddenChanged) saveExtConfig();
    bool needsRestart = ssidChanged || passChanged || channelChanged || hiddenChanged;
    if (needsRestart) {
        server.send(200, "application/json", "{\"success\":true,\"restarted\":true}");
        server.client().flush();
        delay(200);
        yield();
        server.client().flush();
        delay(1200);
        yield();
        server.client().flush();
        healer.restartAPIfNeeded(true);
    } else {
        server.send(200, "application/json", "{\"success\":true,\"restarted\":false}");
    }
}

void handleGetSystem() {
    server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    server.sendHeader("Pragma", "no-cache");
    server.sendHeader("Expires", "0");
    DynamicJsonDocument doc(3584);
    doc["ip"] = WiFi.localIP().toString();
    doc["ap_ip"] = WiFi.softAPIP().toString();
    doc["uptime"] = (uint64_t)(esp_timer_get_time() / 1000000ULL);
    doc["freeHeap"] = ESP.getFreeHeap();
    char epochStr[32];
    snprintf(epochStr, sizeof(epochStr), "%llu", (unsigned long long)getCurrentEpoch());
    doc["utcEpoch"] = epochStr;
    String timeSourceStr = "None";
    if (timeSource == TIME_SOURCE_NTP) timeSourceStr = "NTP";
    else if (timeSource == TIME_SOURCE_BROWSER) timeSourceStr = "Browser";
    else if (timeSource == TIME_SOURCE_RTC) timeSourceStr = rtcPresent ? "DS3231" : "Internal RTC";
    doc["timeSource"] = timeSourceStr;
    uint64_t _authNowEp = getCurrentEpoch();
    String authorityStr = "none";
    bool authorityStale = false;
    if (_authNowEp < MIN_UNIX_TIME_64) {
        authorityStr = "none";
    } else if (timeSource == TIME_SOURCE_NTP && lastNTPSync > 0 &&
               !timeHasElapsed(millis(), lastNTPSync, getNTPInterval() * 2UL)) {
        authorityStr = "ntp";
        if (timeHasElapsed(millis(), lastNTPSync, getNTPInterval())) authorityStale = true;
    } else if (timeSource == TIME_SOURCE_BROWSER && lastBrowserSync > 0 &&
               !timeHasElapsed(millis(), lastBrowserSync, 86400000UL)) {
        authorityStr = "browser";
    } else if (rtcPresent && rtcTimeValid) {
        authorityStr = "ds3231";
    } else if (rtcInitialized && internalEpoch > 0) {
        authorityStr = "internal_rtc";
    } else {
        authorityStr = "none";
    }
    doc["authority"] = authorityStr;
    doc["authorityStale"] = authorityStale;
    if (timeSource == TIME_SOURCE_NTP) {
        doc["syncDirection"] = rtcPresent ? "NTP \u2192 RTC \u2192 DS3231" : "NTP \u2192 Internal RTC";
    } else if (timeSource == TIME_SOURCE_BROWSER) {
        doc["syncDirection"] = rtcPresent ? "Browser \u2192 RTC \u2192 DS3231" : "Browser \u2192 Internal RTC";
    } else if (timeSource == TIME_SOURCE_RTC && rtcPresent) {
        doc["syncDirection"] = "DS3231 \u2192 Internal RTC";
    } else if (timeSource == TIME_SOURCE_RTC && !rtcPresent) {
        doc["syncDirection"] = "Internal RTC (NVS)";
    } else {
        doc["syncDirection"] = "None";
    }
    doc["ntpServer"] = sysConfig.ntp_server;
    doc["ntpSyncAge"] = lastNTPSync > 0 ? (unsigned long)((millis() - lastNTPSync) / 1000UL) : (unsigned long)0xFFFFFFFF;
    doc["browserSyncAge"] = lastBrowserSync > 0 ? (unsigned long)((millis() - lastBrowserSync) / 1000UL) : (unsigned long)0xFFFFFFFF;
    doc["rtcSyncAge"] = lastRTCDSync > 0 ? (unsigned long)((millis() - lastRTCDSync) / 1000UL) : (unsigned long)0xFFFFFFFF;
    doc["wifiConnected"] = wifiConnected;
    doc["wifiSSID"] = sysConfig.sta_ssid;
    doc["rssi"] = wifiConnected ? (int)WiFi.RSSI() : 0;
    doc["version"] = EEPROM_VERSION;
#if defined(ESP_ARDUINO_VERSION_MAJOR) && defined(ESP_ARDUINO_VERSION_MINOR)
  #if (ESP_ARDUINO_VERSION_MAJOR > 2) || \
      (ESP_ARDUINO_VERSION_MAJOR == 2 && ESP_ARDUINO_VERSION_MINOR >= 1)
    {
        const char* cm = ESP.getChipModel();
        doc["chipModel"] = (cm && cm[0]) ? cm : "ESP32S3";
    }
  #else
    doc["chipModel"] = "ESP32S3";
  #endif
#else
    doc["chipModel"] = "ESP32S3";
#endif
    doc["mdnsHostname"] = getMDNSHostname();
    doc["mdnsStarted"] = mdnsStarted;
    doc["relayCount"] = gpioConfig.count;
    doc["maxRelays"] = MAX_RELAYS;
    doc["gmtOffset"] = sysConfig.gmt_offset;
    doc["driftComp"] = driftCompensation;
    doc["globalActiveMode"] = extConfig.global_active_mode;
    doc["rtcPresent"] = rtcPresent;
    // 0 = not used, 1 = present, 2 = not detected
    const uint8_t mcpAddr[3] = {MCP1_I2C_ADDR, MCP2_I2C_ADDR, MCP3_I2C_ADDR};
    const char* mcpKey[3] = {"mcp1", "mcp2", "mcp3"};
    for (int i = 0; i < 3; i++)
        doc[mcpKey[i]] = !(mcpUsed & (1 << i)) ? 0 : i2cAnswers(mcpAddr[i]) ? 1 : 2;
    int active = 0;
    for (int i = 0; i < gpioConfig.count; i++) if (!isRelayHidden(i)) active++;
    doc["relayActive"] = active;
    doc["staEnabled"] = extConfig.sta_enabled ? true : false;
    doc["authEnabled"] = webPass[0] != '\0';
    doc["webUser"] = (const char*)webUser;
    doc["lang"] = LANG_CODES[safeLang()];
    doc["tzName"] = sysConfig.tz_name;
    doc["tzAutoDst"] = sysConfig.tz_auto_dst ? 1 : 0;
    uint64_t nowEp = getCurrentEpoch();
    int32_t dstOff = (nowEp >= MIN_UNIX_TIME_64) ? currentDstOffset(nowEp) : 0;
    doc["dstActive"] = (dstOff != 0);
    doc["dstOffset"] = dstOff;
    float rtcTempVal = getRTCTemperature();
    if (isnan(rtcTempVal)) {
        doc["rtcTemp"] = nullptr;
    } else {
        doc["rtcTemp"] = rtcTempVal;
    }
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleReset() {
    server.send(200, "application/json", "{\"success\":true,\"message\":\"Performing live service verification...\"}");
    healer.performTargetedRecovery();
}

void handleFactoryReset() {
    server.send(200, "application/json",
        "{\"success\":true,\"message\":\"Factory reset complete. Device will restart.\"}");
    server.client().flush();
    delay(500);
    preferences.begin(NVS_NAMESPACE, false);
    preferences.clear();
    preferences.end();
    const char* files[] = {"/relays.bin", "/conditions.bin", "/dur.bin", "/adj.bin", "/chg.bin", "/pwm.bin", "/disp.bin", "/btn.bin", "/btn2.bin", "/graphs.json"};
    histWipe();
    for (const char* f : files) if (LittleFS.exists(f)) LittleFS.remove(f);
    esp_wifi_restore();   // erases the WiFi data stored by the ESP32 itself

    // no relay activated, language English
    memset(&extConfig, 0, sizeof(ExtConfig));
    extConfig.magic          = EXT_CFG_MAGIC;
    extConfig.ap_channel     = 6;
    extConfig.ntp_sync_hours = 1;
    extConfig.sta_enabled    = 1;
    relayHiddenMask = 0xFFFF;
    currentLang = LANG_EN;
    saveExtConfig();

    // only the BME280 sensors visible and shown on the display
    for (int i = 0; i < MAX_SENSORS; i++) {
        initSensorDefaults(i);
        bool bme = (i >= SENSOR_BASE_BME280_T && i <= SENSOR_BASE_BME280_P);
        sensors[i].hidden = !bme;
        if (i < (int)sizeof(dispSel)) dispSel[i] = bme;
    }
    saveSensorConfigs();
    fs::File out = LittleFS.open("/disp.bin", "w");
    if (out) { out.write(dispSel, sizeof(dispSel)); out.close(); }
    delay(100);
    ESP.restart();
}

// =============================================================================
//  GPIO MANAGEMENT HANDLERS
// =============================================================================
void handleHideGPIO() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<128> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("index") || !doc["index"].is<uint8_t>() ||
        !doc.containsKey("hidden") || !doc["hidden"].is<bool>()) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing index or hidden\"}");
        return;
    }
    uint8_t index = doc["index"];
    bool hidden = doc["hidden"];
    if (index >= gpioConfig.count) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid index\"}");
        return;
    }
    setRelayHidden(index, hidden);
    server.send(200, "application/json",
        "{\"success\":true,\"hidden\":" + String(hidden ? "true" : "false") + "}");
}

void handleGetGPIOConfig() {
    DynamicJsonDocument doc(4096);
    doc["count"] = gpioConfig.count;
    doc["maxRelays"] = MAX_RELAYS;
    JsonArray pins = doc.createNestedArray("pins");
    JsonArray activeLow = doc.createNestedArray("activeLow");
    JsonArray names = doc.createNestedArray("names");
    JsonArray hiddenArr = doc.createNestedArray("hidden");
    for (int i = 0; i < gpioConfig.count; i++) {
        pins.add(gpioConfig.pins[i]);
        activeLow.add(gpioConfig.activeLow[i]);
        names.add(relayConfigs[i].name);
        hiddenArr.add(isRelayHidden(i));
    }
    
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleToggleActiveLow() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<128> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("index") || !doc["index"].is<uint8_t>()) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing or invalid index field\"}");
        return;
    }
    uint8_t index = doc["index"];
    if (index >= gpioConfig.count) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid index\"}");
        return;
    }
    if (extConfig.global_active_mode != 0) {
        server.send(400, "application/json",
            "{\"success\":false,\"error\":\"Per-relay active level is overridden by global mode\"}");
        return;
    }
    bool logicalState = lastRelayOutputs[index];
    gpioConfig.activeLow[index] = !gpioConfig.activeLow[index];
    saveGPIOConfig();
    //pinMode(gpioConfig.pins[index], OUTPUT);
    setRelayOutput(index, logicalState);
    lastRelayOutputs[index] = logicalState;
    server.send(200, "application/json",
        "{\"success\":true,\"activeLow\":" + String(gpioConfig.activeLow[index] ? "true" : "false") + "}");
}

// =============================================================================
//  GLOBAL ACTIVE MODE HANDLER
// =============================================================================
void handleGlobalActiveMode() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<64> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("mode") || !doc["mode"].is<uint8_t>()) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing or invalid mode field\"}");
        return;
    }
    uint8_t mode = doc["mode"];
    if (mode > 2) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid mode (0-2)\"}");
        return;
    }
    extConfig.global_active_mode = mode;
    saveExtConfig();
    for (int i = 0; i < gpioConfig.count; i++) {
        bool currentState = lastRelayOutputs[i];
        setRelayOutput(i, currentState);
    }
    server.send(200, "application/json",
        "{\"success\":true,\"mode\":" + String(mode) + "}");
}

// =============================================================================
//  SENSOR API HANDLERS
// =============================================================================
void handleGetSensors() {
    DynamicJsonDocument doc(24576);
    JsonArray arr = doc.to<JsonArray>();
    uint16_t raw = mcp3ReadAll();
    for (int i = 0; i < MAX_SENSORS; i++) {
        JsonObject s = arr.createNestedObject();
        s["id"] = i;
        s["name"] = String(sensors[i].name);
        s["hidden"] = sensors[i].hidden;
        s["type"] = sensors[i].type;
        String typeStr = "Unknown";
        String pinLabel = "?";
        String valueStr = "-";
        if (sensors[i].type == SENSOR_TYPE_MCP3) {
            typeStr = "MCP3";
            pinLabel = (sensors[i].pin < 8 ? String("A") : String("B")) + String(sensors[i].pin & 7);
            if (mcp3Present) {
                bool high = (raw >> sensors[i].pin) & 1;
                valueStr = high ? "HIGH" : "LOW";
            } else {
                valueStr = "N/A";
            }
        } else if (sensors[i].type == SENSOR_TYPE_BME280_T) {
            typeStr = "BME280"; pinLabel = "T";
        } else if (sensors[i].type == SENSOR_TYPE_BME280_H) {
            typeStr = "BME280"; pinLabel = "H";
        } else if (sensors[i].type == SENSOR_TYPE_BME280_P) {
            typeStr = "BME280"; pinLabel = "P";
        } else if (sensors[i].type == SENSOR_TYPE_BME2_T) {
            typeStr = "BME280"; pinLabel = "T2";
        } else if (sensors[i].type == SENSOR_TYPE_BME2_H) {
            typeStr = "BME280"; pinLabel = "H2";
        } else if (sensors[i].type == SENSOR_TYPE_AM_T) {
            typeStr = "AM2320"; pinLabel = "T";
        } else if (sensors[i].type == SENSOR_TYPE_AM_H) {
            typeStr = "AM2320"; pinLabel = "H";
        } else if (sensors[i].type == SENSOR_TYPE_BH1750) {
            typeStr = "BH1750"; pinLabel = "lux";
        } else if (sensors[i].type == SENSOR_TYPE_ADS1115) {
            typeStr = "ADS1115";
            int dev = sensors[i].pin / 4;
            int ch  = sensors[i].pin % 4;
            pinLabel = String("D") + (dev + 1) + " CH" + ch;
        } else if (sensors[i].type == SENSOR_TYPE_MAX31865) {
            typeStr = "MAX31865"; pinLabel = "PT100";
        } else if (sensors[i].type == SENSOR_TYPE_MCP3008) {
            typeStr = "MCP3008";
            pinLabel = String("CH") + sensors[i].pin;
        }
        s["typeStr"] = typeStr;
        s["pinLabel"] = pinLabel;
        s["value"] = valueStr;

        s["rawLow"]     = sensors[i].rawLow;
        s["rawHigh"]    = sensors[i].rawHigh;
        s["scaledLow"]  = sensors[i].scaledLow;
        s["scaledHigh"] = sensors[i].scaledHigh;
        s["unit"]       = String(sensors[i].unit);

        if (sensors[i].type == SENSOR_TYPE_MCP3 && mcp3Present) {
            float rawVal = ((raw >> sensors[i].pin) & 1) ? 1.0f : 0.0f;
            float scaledVal = applySensorCalibration(i, rawVal);
            s["rawValue"]    = rawVal;
            s["scaledValue"] = scaledVal;
            char buf[24];
            if (sensors[i].unit[0] != '\0') {
                snprintf(buf, sizeof(buf), "%.2f %s", scaledVal, sensors[i].unit);
            } else {
                snprintf(buf, sizeof(buf), "%.2f", scaledVal);
            }
            s["valueDisplay"] = buf;
        } else {
            float sv = getSensorValue(i);
            if (isnan(sv)) {
                s["rawValue"]    = nullptr;
                s["scaledValue"] = nullptr;
                s["valueDisplay"] = "N/A";
            } else {
                float scaledVal = applySensorCalibration(i, sv);
                s["rawValue"]    = sv;
                s["scaledValue"] = scaledVal;
                char buf[24];
                if (sensors[i].unit[0] != '\0') {
                    snprintf(buf, sizeof(buf), "%.2f %s", scaledVal, sensors[i].unit);
                } else {
                    snprintf(buf, sizeof(buf), "%.2f", scaledVal);
                }
                s["valueDisplay"] = buf;
            }
        }
    }
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleSensorHide() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<128> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("index") || !doc["index"].is<uint8_t>() ||
        !doc.containsKey("hidden") || !doc["hidden"].is<bool>()) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing index or hidden\"}");
        return;
    }
    uint8_t index = doc["index"];
    bool hidden = doc["hidden"];
    if (index >= MAX_SENSORS) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid index\"}");
        return;
    }
    sensors[index].hidden = hidden;
    saveSensorConfigs();
    server.send(200, "application/json",
        "{\"success\":true,\"hidden\":" + String(hidden ? "true" : "false") + "}");
}

void handleSensorName() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<128> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("index") || !doc["index"].is<uint8_t>()) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing index\"}");
        return;
    }
    uint8_t index = doc["index"];
    const char* name = doc["name"];
    if (index >= MAX_SENSORS || !name) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid data\"}");
        return;
    }
    size_t nlen = strlen(name);
    if (nlen == 0) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Name cannot be empty\"}");
        return;
    }
    if (nlen > 15) nlen = 15;
    memcpy(sensors[index].name, name, nlen);
    sensors[index].name[nlen] = '\0';
    saveSensorConfigs();
    server.send(200, "application/json", "{\"success\":true}");
}

void handleSensorCalibrate() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<256> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("index") || !doc["index"].is<int>()) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing index\"}");
        return;
    }
    int index = doc["index"];
    if (index < 0 || index >= MAX_SENSORS) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid index\"}");
        return;
    }
    SensorConfig& s = sensors[index];
    if (doc.containsKey("rawLow"))     s.rawLow     = doc["rawLow"].as<float>();
    if (doc.containsKey("rawHigh"))    s.rawHigh    = doc["rawHigh"].as<float>();
    if (doc.containsKey("scaledLow"))  s.scaledLow  = doc["scaledLow"].as<float>();
    if (doc.containsKey("scaledHigh")) s.scaledHigh = doc["scaledHigh"].as<float>();
    if (doc.containsKey("unit")) {
        const char* u = doc["unit"];
        if (u) {
            size_t len = strlen(u);
            if (len > 7) len = 7;
            memcpy(s.unit, u, len);
            s.unit[len] = '\0';
        }
    }
    if (fabsf(s.rawHigh - s.rawLow) < 1e-6f) {
        s.rawHigh = s.rawLow + 1.0f;
    }
    saveSensorConfigs();
    server.send(200, "application/json", "{\"success\":true}");
}

// =============================================================================
//  BUTTON NAMES API
// =============================================================================

void handleGetButtons() {
    DynamicJsonDocument doc(3072);
    JsonArray arr = doc.to<JsonArray>();
    for (int i = 0; i < 16; i++) {
        JsonObject b = arr.createNestedObject();
        b["id"] = i;
        b["name"] = String(buttonNameStore.names[i]);
        b["pin"] = (i < 8) ? (String("A") + String(i)) : (String("B") + String(i - 8));
        b["hidden"] = isBtnHidden(i);
    }
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleButtonName() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    StaticJsonDocument<128> doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    if (!doc.containsKey("index") || !doc["index"].is<uint8_t>()) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing index\"}");
        return;
    }
    uint8_t index = doc["index"];
    const char* name = doc["name"];
    if (index >= 16 || !name) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid data\"}");
        return;
    }
    size_t nlen = strlen(name);
    if (nlen == 0) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Name cannot be empty\"}");
        return;
    }
    if (nlen > 15) nlen = 15;
    memcpy(buttonNameStore.names[index], name, nlen);
    buttonNameStore.names[index][nlen] = '\0';
    saveButtonNames();
    server.send(200, "application/json", "{\"success\":true}");
}

// =============================================================================
//  CONDITION API HANDLERS
// =============================================================================
void handleGetConditions() {
    if (!server.hasArg("relay")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Missing relay\"}");
        return;
    }
    int relay = server.arg("relay").toInt();
    if (relay < 0 || relay >= MAX_RELAYS) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid relay\"}");
        return;
    }
    DynamicJsonDocument doc(16384);
    JsonArray slots = doc.createNestedArray("slots");
    for (int s = 0; s < 8; s++) {
        JsonObject slotObj = slots.createNestedObject();
        slotObj["slot"] = s;
        JsonArray lines = slotObj.createNestedArray("lines");
        ConditionSet& cs = relayConditions[relay].slots[s];
        uint8_t cnt = cs.count;
        if (cnt > COND_LINES_MAX) cnt = COND_LINES_MAX;
        for (int l = 0; l < cnt; l++) {
            ConditionLine& ln = cs.lines[l];
            JsonObject lineObj = lines.createNestedObject();
            lineObj["enabled"] = ln.enabled != 0;
            lineObj["leftSource"] = ln.leftSource;
            lineObj["op"] = ln.op;
            lineObj["rightSource"] = ln.rightSource;
            lineObj["rightVal1"] = ln.rightVal1;
            lineObj["rightVal2"] = ln.rightVal2;
        }
    }
    String resp;
    serializeJson(doc, resp);
    server.send(200, "application/json", resp);
}

void handleSaveConditions() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"No data\"}");
        return;
    }
    DynamicJsonDocument doc(8192);
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Bad JSON\"}");
        return;
    }
    int relay = doc["relay"] | -1;
    int slot  = doc["slot"]  | -1;
    bool applyAll = doc["applyToAll"] | false;
    if (relay < 0 || relay >= MAX_RELAYS || slot < 0 || slot >= 8) {
        server.send(400, "application/json", "{\"success\":false,\"error\":\"Invalid relay or slot\"}");
        return;
    }
    JsonArray linesArr = doc["lines"].as<JsonArray>();
    ConditionSet newSet;
    newSet.count = 0;
    newSet.magic = COND_MAGIC_V2;
    for (int l = 0; l < COND_LINES_MAX; l++) {
        newSet.lines[l].enabled = 0;
        newSet.lines[l].leftSource = 0;
        newSet.lines[l].op = 0;
        newSet.lines[l].rightSource = 0;
        newSet.lines[l].rightVal1 = 0.0f;
        newSet.lines[l].rightVal2 = 0.0f;
    }
    int l = 0;
    for (JsonObject lo : linesArr) {
        if (l >= COND_LINES_MAX) break;
        ConditionLine& c = newSet.lines[l];
        c.enabled = (lo["enabled"] | false) ? 1 : 0;
        c.leftSource = lo["leftSource"] | 0;
        c.op = lo["op"] | 0;
        c.rightSource = lo["rightSource"] | 0;
        c.rightVal1 = lo["rightVal1"] | 0.0f;
        c.rightVal2 = lo["rightVal2"] | 0.0f;
        l++;
    }
    newSet.count = l;
    if (applyAll) {
        for (int s = 0; s < 8; s++) relayConditions[relay].slots[s] = newSet;
    } else {
        relayConditions[relay].slots[slot] = newSet;
    }
    saveConditions();
    server.send(200, "application/json",
        "{\"success\":true,\"applied\":" + String(applyAll ? 8 : 1) + "}");
}
