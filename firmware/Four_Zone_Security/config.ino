#ifndef FOUR_ZONE_SECURITY_CONFIG
#define FOUR_ZONE_SECURITY_CONFIG

// ================================================================
// 4-ZONE ESP32 SECURITY SYSTEM
// CENTRAL CONFIGURATION
// ESP32 + 4 PIR + BUZZER + OLED + BLYNK
// ================================================================

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BlynkSimpleEsp32.h>

// ================================================================
// BLYNK CONFIGURATION
// ================================================================
//
// Replace these with your actual Blynk credentials.
//
// ================================================================

#define BLYNK_TEMPLATE_ID       "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME     "4-ZONE SECURITY SYSTEM"
#define BLYNK_AUTH_TOKEN        "YOUR_AUTH_TOKEN"

// ================================================================
// WI-FI CONFIGURATION
// ================================================================

const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ================================================================
// PIR SENSOR PINS
// ================================================================

#define PIR_ZONE1_PIN        33
#define PIR_ZONE2_PIN        32
#define PIR_ZONE3_PIN        35
#define PIR_ZONE4_PIN        34

// ================================================================
// COMMON BUZZER
// ================================================================

#define BUZZER_PIN           25

// ================================================================
// OLED I2C
// ================================================================

#define OLED_SDA_PIN         21
#define OLED_SCL_PIN         22

#define OLED_WIDTH           128
#define OLED_HEIGHT          64
#define OLED_ADDRESS         0x3C

// ================================================================
// ALARM MODE
// ================================================================
//
// Choose ONE:
//
// ALARM_CONTINUOUS
// ALARM_PULSED
// ALARM_LATCHED
//
// ================================================================

#define ALARM_CONTINUOUS

// ================================================================
// PIR CONFIGURATION
// ================================================================

#define PIR_ACTIVE_STATE     HIGH

// ================================================================
// ZONE NAMES
// ================================================================

const char* ZONE1_NAME = "FRONT";
const char* ZONE2_NAME = "BACK";
const char* ZONE3_NAME = "LEFT";
const char* ZONE4_NAME = "RIGHT";

// ================================================================
// SENSOR / DISPLAY / SERIAL TIMING
// ================================================================

#define SENSOR_INTERVAL      50
#define DISPLAY_INTERVAL     250
#define SERIAL_INTERVAL      5000

// ================================================================
// ALARM TIMING
// ================================================================

#define ALARM_PULSE_ON       250
#define ALARM_PULSE_OFF      250

// ================================================================
// BLYNK TIMING
// ================================================================

#define BLYNK_STATUS_INTERVAL       2000
#define BLYNK_RECONNECT_INTERVAL    5000

// ================================================================
// BLYNK VIRTUAL PINS
// ================================================================
//
// V0 = Zone 1
// V1 = Zone 2
// V2 = Zone 3
// V3 = Zone 4
// V4 = Overall security status
// V5 = Buzzer status
// V6 = Wi-Fi status
// V7 = Active zone count
//
// ================================================================

#define VPIN_ZONE1            V0
#define VPIN_ZONE2            V1
#define VPIN_ZONE3            V2
#define VPIN_ZONE4            V3
#define VPIN_SECURITY         V4
#define VPIN_BUZZER           V5
#define VPIN_WIFI             V6
#define VPIN_ACTIVE_ZONES     V7

// ================================================================
// BLYNK EVENT CODES
// ================================================================
//
// These MUST match the Event Codes created in Blynk Console.
//
// ================================================================

#define EVENT_ZONE1           "zone1_intrusion"
#define EVENT_ZONE2           "zone2_intrusion"
#define EVENT_ZONE3           "zone3_intrusion"
#define EVENT_ZONE4           "zone4_intrusion"
#define EVENT_MULTIPLE        "multiple_intrusion"

// ================================================================
// OLED OBJECT
// ================================================================

Adafruit_SSD1306 display(
  OLED_WIDTH,
  OLED_HEIGHT,
  &Wire,
  -1
);

// ================================================================
// SENSOR STATES
// ================================================================

bool zone1Motion = false;
bool zone2Motion = false;
bool zone3Motion = false;
bool zone4Motion = false;

bool previousZone1Motion = false;
bool previousZone2Motion = false;
bool previousZone3Motion = false;
bool previousZone4Motion = false;

bool intrusionDetected = false;

// ================================================================
// SYSTEM STATE
// ================================================================

bool systemArmed = false;
bool displayAvailable = false;

// ================================================================
// ALARM STATE
// ================================================================

bool buzzerState = false;
bool alarmLatched = false;

// ================================================================
// NETWORK STATE
// ================================================================

bool wifiConnected = false;
bool blynkConnected = false;

// ================================================================
// TIMERS
// ================================================================

unsigned long lastSensorUpdate = 0;
unsigned long lastDisplayUpdate = 0;
unsigned long lastSerialUpdate = 0;
unsigned long lastAlarmUpdate = 0;

unsigned long lastBlynkStatusUpdate = 0;
unsigned long lastBlynkReconnectAttempt = 0;

// ================================================================
// FUNCTION DECLARATIONS
// ================================================================

// ---------------- SENSORS ----------------

void initSensors();
void updateSensors();

bool anyMotionDetected();
int getActiveZoneCount();
String getTriggeredZones();

// ---------------- ALARM ----------------

void initAlarm();
void updateAlarm();
void setBuzzer(bool state);

// ---------------- DISPLAY ----------------

void initDisplay();
void updateDisplay();
void displayNormalStatus();
void displayAlarmStatus();

// ---------------- SERIAL ----------------

void initSerialMonitor();
void updateSerialMonitor();
void reportSensorStateChanges();

// ---------------- BLYNK ----------------

void initBlynk();
void updateBlynk();
void sendBlynkStatus();
void handleBlynkSecurityEvents();

#endif