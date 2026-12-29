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
#include <Adafruit_BME280.h>
#include <Adafruit_ADS1X15.h>
#include <BH1750.h>
#include <Adafruit_MAX31865.h>
#include <Adafruit_MCP3008.h>
#include "web_pages.h"
#include "board_images.h"
#include "duration.h"

// =============================================================================
//  Preferences (NVS)
// =============================================================================
Preferences preferences;
#define NVS_NAMESPACE "relay16"
#define EEPROM_MAGIC   0x1234
#define EEPROM_VERSION 14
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
//  Boot Button Factory Reset
// =============================================================================
#define BOOT_BUTTON_PIN      0
#define FACTORY_RESET_HOLD   5000
static unsigned long bootButtonPressStart = 0;
static bool bootButtonPressed = false;
static bool factoryResetTriggered = false;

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
//  MCP23017 Button Expander (direct Wire, no library)
// =============================================================================
#define MCP_I2C_ADDR   0x20
#define MCP_REG_IODIRA 0x00
#define MCP_REG_IODIRB 0x01
#define MCP_REG_GPPUA  0x0C
#define MCP_REG_GPPUB  0x0D
#define MCP_REG_GPIOA  0x12
#define MCP_REG_GPIOB  0x13
#define NUM_BUTTONS    16
bool mcpPresent = false;
#define MCP2_I2C_ADDR 0x21
#define MCP2_PIN_BASE 100
bool mcp2Present = false;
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

// SPI pins for MAX31865 + MCP3008
#define SPI_SCK_PIN   12
#define SPI_MOSI_PIN  11
#define SPI_MISO_PIN  13
#define MAX31865_CS   10
#define MCP3008_CS    21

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
bool displayReady = false;
static uint8_t rotationStep = 0;
static unsigned long rotationStepStart = 0;
static unsigned long manualEventTime = 0;
static uint8_t manualEventChannel = 255;
static bool manualEventState = false;
static uint8_t drawnScreen = 255;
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
#define WEB_AUTH_USER "admin"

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
void handleSaveWebPassword();
void mcp2WriteReg(uint8_t reg, uint8_t val);
uint8_t mcp2ReadReg(uint8_t reg);
void mcp2SetRelay(uint8_t idx, bool level);
bool mcp2GetRelay(uint8_t idx);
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
    if (pin >= MCP2_PIN_BASE) {
        mcp2SetRelay((uint8_t)(pin - MCP2_PIN_BASE), logic);
    } else {
        digitalWrite(pin, logic);
    }
    if (!wasOn && state && relayCounters.magic == RELAY_COUNTER_MAGIC) {
        relayCounters.cycles[index]++;
        relayCounters.lastOnEpoch[index] = getCurrentEpoch();
        static unsigned long lastCounterSave = 0;
        if (timeHasElapsed(millis(), lastCounterSave, 5000)) {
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
        if (pin >= MCP2_PIN_BASE) {
            actualState = mcp2GetRelay((uint8_t)(pin - MCP2_PIN_BASE));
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
//  BOOT BUTTON FACTORY RESET
// =============================================================================
void checkBootButton() {
    static bool lastStableState = false;
    static unsigned long lastDebounceTime = 0;
    bool rawState = !digitalRead(BOOT_BUTTON_PIN);
    unsigned long now = millis();
    if (rawState != lastStableState && timeHasElapsed(now, lastDebounceTime, 50)) {
        lastDebounceTime = now;
        lastStableState = rawState;
        if (rawState && !bootButtonPressed) {
            bootButtonPressed = true;
            bootButtonPressStart = now;
        } else if (!rawState && bootButtonPressed) {
            bootButtonPressed = false;
        }
    }
    if (bootButtonPressed && !factoryResetTriggered &&
        timeHasElapsed(now, bootButtonPressStart, FACTORY_RESET_HOLD)) {
        factoryResetTriggered = true;
        preferences.begin(NVS_NAMESPACE, false);
        preferences.clear();
        preferences.end();
        LittleFS.begin(true);
        if (LittleFS.exists("/conditions.bin")) {
            LittleFS.remove("/conditions.bin");
        }
        LittleFS.end();
        delay(100);
        ESP.restart();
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
    char dateStr[12];
    char weekdayStr[10] = "";
    static const char* WD[] = {"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"};
    static const char* MON[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
    if (ti) {
        snprintf(timeStr, sizeof(timeStr), "%02d:%02d:%02d",
                 ti->tm_hour, ti->tm_min, ti->tm_sec);
        snprintf(dateStr, sizeof(dateStr), "%d %s %04d",
                 ti->tm_mday, MON[ti->tm_mon], ti->tm_year + 1900);
        if (ti->tm_wday >= 0 && ti->tm_wday <= 6) {
            strncpy(weekdayStr, WD[ti->tm_wday], 9);
            weekdayStr[9] = '\0';
        }
    } else {
        strcpy(timeStr, "--:--:--");
        strcpy(dateStr, "--/--/----");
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

        // A timer started or stopped: end Button ON/OFF mode of an Auto relay
        if (slotMask != activeSlotMask[i]) {
            activeSlotMask[i] = slotMask;
            buttonOverrideOn[i] = false;
            buttonForceOff[i]   = false;
        }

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
        if (pin >= MCP2_PIN_BASE) {
            int idx = pin - MCP2_PIN_BASE;
            state = mcp2GetRelay((uint8_t)idx) ? 1 : 0;
            snprintf(pinStr, sizeof(pinStr), "MCP2 %c%d", (idx < 8) ? 'A' : 'B', idx & 7);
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
//  MCP23017 BUTTONS (direct Wire)
// =============================================================================
void mcpWriteReg(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(MCP_I2C_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

uint8_t mcpReadReg(uint8_t reg) {
    Wire.beginTransmission(MCP_I2C_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission() != 0) return 0xFF;
    if (Wire.requestFrom((uint8_t)MCP_I2C_ADDR, (uint8_t)1) != 1) return 0xFF;
    return Wire.read();
}

// =============================================================================
//  MCP2 RELAY EXPANDER (0x21)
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

void mcp2SetRelay(uint8_t idx, bool level) {
    if (!mcp2Present || idx >= 16) return;
    uint8_t reg = (idx < 8) ? MCP_REG_GPIOA : MCP_REG_GPIOB;
    uint8_t bit = idx & 7;
    uint8_t cur = mcp2ReadReg(reg);
    if (level) cur |= (1 << bit); else cur &= ~(1 << bit);
    mcp2WriteReg(reg, cur);
}

bool mcp2GetRelay(uint8_t idx) {
    if (!mcp2Present || idx >= 16) return false;
    uint8_t reg = (idx < 8) ? MCP_REG_GPIOA : MCP_REG_GPIOB;
    uint8_t bit = idx & 7;
    uint8_t val = mcp2ReadReg(reg);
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
    Wire.beginTransmission(MCP2_I2C_ADDR);
    if (Wire.endTransmission() != 0) {
        mcp2Present = false;
        Serial.println("MCP2 (relays) not found on I2C at 0x21");
        return;
    }
    mcp2Present = true;

    // Compute the FINAL desired state per relay from loaded config:
    //   - manualOverride=true  → manualState (saved from before reboot)
    //   - manualOverride=false → false (auto relays start OFF until schedule runs)
    // Then translate to the correct physical level via isActiveLow().
    uint8_t portA = 0, portB = 0;
    for (int i = 0; i < gpioConfig.count; i++) {
        int pin = getRelayPin(i);
        if (pin < MCP2_PIN_BASE) continue;   // real GPIO handled by relay init loop
        uint8_t idx = pin - MCP2_PIN_BASE;
        bool state = relayConfigs[i].manualOverride ? relayConfigs[i].manualState : false;
        bool logic = isActiveLow(i) ? !state : state;   // HIGH for active-low OFF, LOW for active-high OFF
        if (idx < 8) { if (logic) portA |= (1 << idx); }
        else         { if (logic) portB |= (1 << (idx - 8)); }
    }

    // Write target state BEFORE enabling outputs (pins are still inputs during this write)
    mcp2WriteReg(MCP_REG_GPIOA, portA);
    mcp2WriteReg(MCP_REG_GPIOB, portB);
    // Now make pins outputs — they drive directly to the correct state, no flicker
    mcp2WriteReg(MCP_REG_IODIRA, 0x00);
    mcp2WriteReg(MCP_REG_IODIRB, 0x00);

    Serial.println("MCP2 OK - 16 relay outputs (initial state from config)");
}

void initButtons() {
    Wire.beginTransmission(MCP_I2C_ADDR);
    if (Wire.endTransmission() != 0) {
        mcpPresent = false;
        Serial.println("MCP23017 not found on I2C");
        return;
    }
    mcpPresent = true;
    mcpWriteReg(MCP_REG_IODIRA, 0xFF);   // port A all inputs (buttons 9-16)
    mcpWriteReg(MCP_REG_GPPUA,  0xFF);
    mcpWriteReg(MCP_REG_IODIRB, 0xFF);   // port B all inputs (buttons 1-8)
    mcpWriteReg(MCP_REG_GPPUB,  0xFF);
    Serial.println("MCP23017 OK - 16 buttons (PA0-7 = Btns 1-8, PB0-7 = Btns 9-16)");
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

void processButtons() {
    if (!mcpPresent) return;
    uint8_t rawB = mcpReadReg(MCP_REG_GPIOA);
    uint8_t rawA = mcpReadReg(MCP_REG_GPIOB);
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
            if (!state) toggleRelayByButton(i);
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

    spr.setTextSize(1);
    spr.setTextDatum(MR_DATUM);
    spr.setTextColor(COL_GREY, COL_BLACK);
    spr.drawString("Wifi", dotX - 8, row1, 1);
    spr.drawString("Time", dotX - 8, row2, 1);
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
        spr.setTextDatum(MC_DATUM);
        spr.setTextColor(COL_GREY, COL_BLACK);
        spr.drawString("No time source", 160, 85, 4);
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

    static const char* WD[] = {"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"};
    if (t->tm_wday >= 0 && t->tm_wday <= 6) {
        spr.setTextColor(COL_WHITE, COL_BLACK);
        spr.drawString(WD[t->tm_wday], 160, 156, 4);
    }
}

void drawChannelSetting(uint8_t ch) {
    spr.fillSprite(COL_BLACK);
    uint16_t chCol = channelColor(ch);
    drawStatusDots();
    spr.fillRect(0, 0, 6, 170, chCol);

    spr.setTextDatum(TL_DATUM);
    spr.setTextColor(COL_WHITE, COL_BLACK);
    spr.drawString(relayConfigs[ch].name, 16, 8, 4);

    const char* badgePrefix;
    const char* badgeSuffix;
    uint16_t prefixCol;
    uint16_t suffixCol;
    if (buttonOverrideOn[ch]) {
        badgePrefix = "BUTTON";
        badgeSuffix = "ON";
        prefixCol = COL_AMBER;
        suffixCol = COL_GREEN;
    } else if (buttonForceOff[ch]) {
        badgePrefix = "BUTTON";
        badgeSuffix = "OFF";
        prefixCol = COL_AMBER;
        suffixCol = COL_RED;
    } else if (relayConfigs[ch].manualOverride) {
        badgePrefix = "MANUAL";
        badgeSuffix = relayConfigs[ch].manualState ? "ON" : "OFF";
        prefixCol = relayConfigs[ch].manualState ? COL_AMBER : COL_ORANGE;
        suffixCol = relayConfigs[ch].manualState ? COL_GREEN : COL_RED;
    } else if (scheduleActiveCache[ch] && !scheduleConditionMet[ch]) {
        badgePrefix = "BLOCKED";
        badgeSuffix = "";
        prefixCol = COL_RED;
        suffixCol = COL_RED;
    } else if (lastRelayOutputs[ch]) {
        badgePrefix = "AUTO";
        badgeSuffix = "ON";
        prefixCol = COL_GREEN;
        suffixCol = COL_GREEN;
    } else {
        badgePrefix = "AUTO";
        badgeSuffix = "OFF";
        prefixCol = COL_GREY;
        suffixCol = COL_RED;
    }
    spr.setTextDatum(MR_DATUM);
    if (strlen(badgeSuffix) > 0) {
        uint16_t suffixW = spr.textWidth(badgeSuffix, 4);
        uint16_t spaceW  = spr.textWidth(" ", 4);
        spr.setTextColor(suffixCol, COL_BLACK);
        spr.drawString(badgeSuffix, 308, 52, 4);
        spr.setTextColor(prefixCol, COL_BLACK);
        spr.drawString(badgePrefix, 308 - suffixW - spaceW, 52, 4);
    } else {
        spr.setTextColor(prefixCol, COL_BLACK);
        spr.drawString(badgePrefix, 308, 52, 4);
    }

    int s = -1;
    for (int i = 0; i < 8; i++) {
        if (relayConfigs[ch].schedule.enabled[i]) { s = i; break; }
    }

    spr.setTextDatum(TL_DATUM);
    if (s < 0) {
        spr.setTextColor(COL_DGREY, COL_BLACK);
        spr.drawString("No schedule", 16, 78, 4);
    } else {
        char buf[24];
        snprintf(buf, sizeof(buf), "%02d:%02d - %02d:%02d",
                 relayConfigs[ch].schedule.startHour[s],
                 relayConfigs[ch].schedule.startMinute[s],
                 relayConfigs[ch].schedule.stopHour[s],
                 relayConfigs[ch].schedule.stopMinute[s]);
        spr.setTextColor(COL_WHITE, COL_BLACK);
        spr.drawString((relayConfigs[ch].schedule.monthMask[s] & 0x8000) ? "All day" : buf, 16, 78, 4);

        static const char* WD3[] = {"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
        spr.setTextDatum(TC_DATUM);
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
            spr.setTextColor(dayCol, COL_BLACK);
            spr.drawString(WD3[d], 20 + d * 42, 118, 2);
        }
    }

    spr.setTextDatum(TL_DATUM);
    spr.setTextColor(COL_GREY, COL_BLACK);
    char foot[32];
    int pin = getRelayPin(ch);
    if (pin >= MCP2_PIN_BASE) {
        int idx = pin - MCP2_PIN_BASE;
        snprintf(foot, sizeof(foot), "MCP2 %c%d", (idx < 8) ? 'A' : 'B', idx & 7);
    } else {
        snprintf(foot, sizeof(foot), "GPIO %d", pin);
    }
    spr.drawString(foot, 16, 148, 2);
}

void drawTimerCountdown(uint8_t ch) {
    spr.fillSprite(COL_BLACK);
    drawStatusDots();
    uint16_t chCol = channelColor(ch);
    spr.fillRect(0, 0, 6, 170, chCol);

    spr.setTextDatum(TL_DATUM);
    spr.setTextColor(COL_WHITE, COL_BLACK);
    spr.drawString(relayConfigs[ch].name, 16, 8, 4);

    int remaining = activeScheduleRemaining(ch);
    if (remaining < 0) {
        bool justEnded = (displayEventScreen == SCREEN_COUNTDOWN && displayEventChannel == ch);
        if (justEnded) {
            spr.setTextDatum(MC_DATUM);
            spr.setTextColor(COL_AMBER, COL_BLACK);
            spr.drawString("00:00:00", 160, 70, 7);
            int barX = 20, barY = 115, barW = 280, barH = 12;
            spr.fillRect(barX, barY, barW, barH, chCol);
            spr.setTextDatum(MC_DATUM);
            spr.setTextColor(COL_GREY, COL_BLACK);
            spr.drawString("FINISHED", 160, 150, 2);
            return;
        }
        spr.setTextDatum(MC_DATUM);
        spr.setTextColor(COL_AMBER, COL_BLACK);
        spr.drawString("TIMER ACTIVE", 160, 85, 4);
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

    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(COL_GREY, COL_BLACK);
    spr.drawString("ACTIVE - counting down", 160, 150, 2);
}

void drawBigManual(uint8_t ch, bool on) {
    spr.fillSprite(COL_BLACK);
    drawStatusDots();
    uint16_t chCol = channelColor(ch);
    spr.fillRect(0, 0, 6, 170, chCol);

    spr.setTextDatum(TC_DATUM);
    spr.setTextColor(COL_WHITE, COL_BLACK);
    spr.drawString(relayConfigs[ch].name, 160, 20, 4);

    spr.setTextFont(1);
    spr.setTextSize(7);
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(on ? COL_GREEN : COL_RED, COL_BLACK);
    spr.drawString(on ? "ON" : "OFF", 160, 88);
    spr.setTextSize(1);

    spr.setTextDatum(BC_DATUM);
    spr.setTextColor(COL_GREY, COL_BLACK);
    const char* modeText = "auto mode";
    if (buttonOverrideOn[ch])                 modeText = "BUTTON ON";
    else if (buttonForceOff[ch])              modeText = "BUTTON OFF";
    else if (relayConfigs[ch].manualOverride) modeText = "manual mode";
    spr.drawString(modeText, 160, 160, 2);
}

void drawConditionNotMet(uint8_t ch) {
    spr.fillSprite(COL_BLACK);
    drawStatusDots();
    uint16_t chCol = channelColor(ch);
    spr.fillRect(0, 0, 6, 170, chCol);

    spr.setTextDatum(TC_DATUM);
    spr.setTextColor(COL_WHITE, COL_BLACK);
    spr.drawString(relayConfigs[ch].name, 160, 20, 4);

    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(COL_RED, COL_BLACK);
    spr.drawString("CONDITION", 160, 75, 4);
    spr.drawString("NOT MET", 160, 105, 4);

    spr.setTextDatum(BC_DATUM);
    spr.setTextColor(COL_GREY, COL_BLACK);
    spr.drawString("Cannot switch on", 160, 155, 2);
}

void drawMultiManualList() {
    spr.fillSprite(COL_BLACK);
    drawStatusDots();

    spr.setTextDatum(TL_DATUM);
    spr.setTextColor(COL_WHITE, COL_BLACK);
    spr.drawString("Channels ON", 16, 8, 4);

    int y = 45;
    for (int i = 0; i < gpioConfig.count && y <= 150; i++) {
        if ((relayConfigs[i].manualOverride && relayConfigs[i].manualState) || buttonOverrideOn[i]) {
            spr.fillRect(0, y - 2, 6, 22, channelColor(i));
            spr.setTextDatum(TL_DATUM);
            spr.setTextColor(COL_WHITE, COL_BLACK);
            spr.drawString(relayConfigs[i].name, 16, y, 2);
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
        if (i < 16) snprintf(txt, sizeof(txt), "%s", v > 0.5f ? "HIGH" : "LOW");
        else snprintf(txt, sizeof(txt), fabs(v) >= 100 ? "%.0f %s" : "%.1f %s", v, sensors[i].unit);
        spr.setTextDatum(TL_DATUM);
        spr.setTextColor(TFT_WHITE, TFT_BLACK);
        spr.drawString(sensors[i].name, 6, y, 4);
        spr.setTextDatum(TR_DATUM);
        spr.setTextColor(TFT_GREEN, TFT_BLACK);
        spr.drawString(txt, 314, y, 4);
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
void displayTick() {
    if (!displayReady) return;
    unsigned long now = millis();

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
            spr.pushSprite(0, 0);
        }
        rotationStep = 0;
        rotationStepStart = now;
        return;
    }

    // 2. Rotation
    static uint8_t sensorPage = 0;   // 0 = none, 1..3
    if (sensorPage) {
        int pages = sensorPageCount();
        if (sensorPage <= pages && !timeHasElapsed(now, rotationStepStart, 4000)) {
            if (drawnScreen != 200 || drawnArg != sensorPage || timeHasElapsed(now, lastRedrawAt, 1000)) {
                drawnScreen = 200;
                drawnArg = sensorPage;
                lastRedrawAt = now;
                drawSensorPage(sensorPage - 1);
                spr.pushSprite(0, 0);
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
        spr.pushSprite(0, 0);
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
    } else {
        // spare 41-47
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
        if (valid) return;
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

    // BME280 on I2C (0x76 default, 0x77 alt)
    if (bme280.begin(0x76)) {
        bme280Present = true;
        Serial.println("BME280 OK at 0x76");
    } else if (bme280.begin(0x77)) {
        bme280Present = true;
        Serial.println("BME280 OK at 0x77");
    } else {
        bme280Present = false;
        Serial.println("BME280 not found");
    }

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

    memset(sensorCacheTime, 0, sizeof(sensorCacheTime));
}

float readSensorRaw(int idx) {
    if (idx < 0 || idx >= MAX_SENSORS) return NAN;
    const SensorConfig& s = sensors[idx];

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
    loadRelayCounters();
    displayInit();
    for (int i = 0; i < MAX_RELAYS; i++) {
        initScheduleDefaults(i);
    }
    loadConfiguration();
    loadExtConfig();
    loadHiddenMask();
    initRelayExpander();   // ← moved: now gpioConfig.activeLow, global_active_mode, and relayConfigs.manualOverride are all loaded
    pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);
    for (int i = 0; i < gpioConfig.count; i++) {
        int pin = getRelayPin(i);
        if (pin < 0) continue;
        bool initial = relayConfigs[i].manualOverride ? relayConfigs[i].manualState : false;
        if (pin < MCP2_PIN_BASE) {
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
void loop() {
    checkBootButton();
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
    sysConfig.gmt_offset      = 28800;
    sysConfig.daylight_offset = 0;
    sysConfig.last_rtc_epoch  = 0;
    strcpy(sysConfig.tz_name, "Asia/Manila");
    sysConfig.tz_rule_id      = findTzByName("Asia/Manila");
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
}

void saveExtConfig() {
    // Always keep hidden mask in sync with reserved bytes
    extConfig.reserved[0] = relayHiddenMask & 0xFF;
    extConfig.reserved[1] = (relayHiddenMask >> 8) & 0xFF;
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
    if (server.authenticate(WEB_AUTH_USER, webPass)) return true;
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
    saveWebPassword(pw);
    server.send(200, "application/json", "{\"success\":true,\"enabled\":true}");
}

#include "board_images.h"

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
    server.on("/help", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", help_html);
    });
    server.on("/help", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", help_html);
    });
    server.on("/help", HTTP_GET, []() {
        if (!ensureAuth()) return;
        server.send_P(200, "text/html", help_html);
    });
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

    #define AUTH_WRAP(fn) [](){ if (!ensureAuth()) return; fn(); }
    server.on("/api/sensors", HTTP_GET, AUTH_WRAP(handleGetSensors));
    server.on("/api/sensor/hide", HTTP_POST, AUTH_WRAP(handleSensorHide));
    server.on("/api/sensor/name", HTTP_POST, AUTH_WRAP(handleSensorName));
    server.on("/api/sensor/calibrate", HTTP_POST, AUTH_WRAP(handleSensorCalibrate));
    server.on("/api/buttons", HTTP_GET, AUTH_WRAP(handleGetButtons));
    server.on("/api/button/name", HTTP_POST, AUTH_WRAP(handleButtonName));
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
    String ts = "--:--:--";
    String ds = "--/--/----";
    String ws = "";
    uint64_t utcEp = getCurrentEpoch();
    if (utcEp >= MIN_UNIX_TIME_64) {
        uint64_t localEp = getLocalEpoch(utcEp);
        struct tm* t = gmtime64(&localEp);
        if (t) {
            char buf[12];
            sprintf(buf, "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
            ts = buf;
            static const char* MON[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
            char dbuf[16];
            snprintf(dbuf, sizeof(dbuf), "%d %s %04d", t->tm_mday, MON[t->tm_mon],
                     t->tm_year + 1900);
            ds = dbuf;
            static const char* WD[] = {"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"};
            if (t->tm_wday >= 0 && t->tm_wday <= 6) ws = WD[t->tm_wday];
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
    DynamicJsonDocument doc(3072);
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
    doc["staEnabled"] = extConfig.sta_enabled ? true : false;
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
        "{\"success\":true,\"message\":\"Factory reset complete. Device will restart with default settings.\"}");
    server.client().flush();
    delay(500);
    preferences.begin(NVS_NAMESPACE, false);
    preferences.clear();
    preferences.end();
    LittleFS.begin(true);
    if (LittleFS.exists("/conditions.bin")) {
        LittleFS.remove("/conditions.bin");
    }
    LittleFS.end();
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
    DynamicJsonDocument doc(2048);
    JsonArray arr = doc.to<JsonArray>();
    for (int i = 0; i < 16; i++) {
        JsonObject b = arr.createNestedObject();
        b["id"] = i;
        b["name"] = String(buttonNameStore.names[i]);
        b["pin"] = (i < 8) ? (String("A") + String(i)) : (String("B") + String(i - 8));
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
