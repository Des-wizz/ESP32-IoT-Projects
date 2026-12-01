/* =========================================================
   MASTER CORE SYSTEM NODE (smart_lock.ino)
========================================================= */
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>

// ================= OLED GRAPHIC HARDWARE LAYOUT =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
#define WHITE SSD1306_WHITE

// ================= PHYSICAL ESP32 GPIO PIN DEFINITIONS =================
#define OLED_SDA            21
#define OLED_SCL            4   

#define BTN_UP              13
#define BTN_DOWN            12
#define BTN_ENTER           14
#define BTN_ESC             27

#define RELAY_PIN           2   // GPIO 2: Primary day-to-day user latch solenoid driver
#define EMERGENCY_RELAY_PIN 5   // GPIO 5: Heavy-duty emergency backup reinforcement deadbolt

#define RXD2                16  // UART2 Rx to SIM800L Tx pipe
#define TXD2                17  // UART2 Tx to SIM800L Rx pipe

#define LOCK_FEEDBACK_PIN   32  // GPIO 32: Analog wire-integrity safety loop line monitor
#define BUZZER_PIN          25  // GPIO 25: Physical local audio alarm buzzer

// ================= GLOBAL STATE MACHINE ROUTER =================
enum SystemState {
    ST_ADMIN_SETUP_WELCOME,
    ST_ADMIN_SETUP_PASS,     // Position 1/3 Onboarding
    ST_ADMIN_SETUP_NAME,     // Position 2/3 Onboarding
    ST_ADMIN_SETUP_PHONE,    // Position 3/3 Onboarding
    ST_MAIN_MENU,
    ST_SELECT_USER,
    ST_SELECT_UNLOCK_METHOD,
    ST_PASSWORD_ENTRY,
    ST_ADMIN_MENU,
    ST_ADD_USER_NAME,
    ST_ADD_USER_PASS,
    ST_DELETE_USER,
    ST_UNLOCKED,
    ST_OTP_CONFIRM, 
    ST_LOCKED_MSG
};

// ================= CORE GLOBAL WORKSPACE VARIABLES =================
SystemState currentState = ST_ADMIN_SETUP_WELCOME;
Preferences prefs;

// Master Administrative Credentials Records
bool isAdminRegistered = false;
String adminName = "";
String adminPassword = "";
String adminPhone = "";

// Dynamic User Database Space Limits (Max 10 user rows)
String currentUserNames[10];     
String currentUserPasswords[10];  
int totalUsersCount = 0;

// Internal Session Input Indicators
int menuIndex = 0;
int unlockMethodIndex = 0;
int selectedUserIndex = 0;
String currentSelectedUser = "";
String inputPassword = "";
int currentDigit = 0;
String doorStatus = "LOCKED";
String selectedUser = "None";

// Keypad Scrollable Alphanumeric Matrix Framework
const String charset = "+ ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"; 
int charIndex = 0;

// Asynchronous Non-blocking Millis Tracking Timers
unsigned long lastRefreshTime = 0;
const int refreshInterval = 200; // Refresh display frames every 200ms

unsigned long relayStartTime = 0;
bool relayActive = false;
const long relayDuration = 3000; // Keep daily latch open for 3 seconds

unsigned long messageStartTime = 0;
bool messageActive = false;
const long messageDuration = 2000; // Show dialogue prompts for 2 seconds

// Asynchronous GSM Circular Ring Queue Variables
String gsmCommandQueue[10];
int gsmQueueHead = 0;
int gsmQueueTail = 0;
unsigned long lastGsmStepTime = 0;
unsigned long gsmStepInterval = 200; // Step through queued commands at 200ms deltas

// Security Loop Tracking Profiles
enum SecurityStatus { SECURE, BREACH };
SecurityStatus currentSecurityStatus = SECURE;

unsigned long lockTransitionStartTime = 0;
bool isLockInTransition = false;
bool alarmSmsSent = false;

// Software Debounce Tracking Parameters for Analog Safety Line
unsigned long lastFeedbackStableTime = 0;
int lastSettledFeedbackState = HIGH; 
const unsigned long safetyLoopDebounceDelay = 80; // Signal must rest stable for 80ms

// Emergency Hard Lock Latch Markers
bool isEmergencyLocked = false; // Persistent state layout overrule lock

// Two-Factor Key Authentication Tokens
String generatedOTP = "";
unsigned long otpStartTime = 0;
const long otpTimeout = 60000; // Timeout active window token lasts 60 seconds

// Temporary text fields for menu profile configurations
String newUserName = "";
String newUserPass = "";

// ================= C++ FORWARD DECLARATION PROTOTYPES =================
void setupSerial();
void setupButtons();
void setupRelay();
void setupBuzzer();         
void checkAlarmAudio();     
void playChirpConfirmation(); 
void setupDisplay();
void setupGSM(); 
void updateSystem();
void checkButtons();
void drawAdminSetupWelcome();
void drawAdminCreatePass(String pass, int digit);
void drawAdminEnterName(String name, char activeChar);
void drawAdminEnterPhone(String phone, char activeChar); 
void drawAddUserName(String name, char activeChar);
void drawAddUserPass(String pass, int digit);
void drawMainMenu(int index);
void drawUserSelect(int index);
void drawUnlockMethodScreen(int index);
void updatePasswordVisual(String password, int activeDigit);
void drawMessage(String msg);
void drawMessageTimed(String msg);
void drawMessageTimed(String msg, SystemState nextState); 
void drawOTPConfirm();
void checkRelayTimer();
void checkMessageTimer();
void checkIncomingSMS();        
void parseSMS(String smsData); 
void verifyLockIntegrity();
void loadAdminFromStorage();
void saveAdminToStorage();
void loadUserDatabase();
void saveUserDatabase();
void resetSystem();
void sendSMS(String number, String message); 
void generateAndSendOTP();
bool isNetworkReady();
void handleMenuSelection();
void handleAdminSelection();
void handleEnter();
void unlockDoor();
void logMessage(String msg);
void logError(String err);

// ================= DIAGNOSTIC UTILITY LOGGERS =================
void setupSerial() {
    Serial.begin(115200);
    delay(500);
    Serial.println(F("[SYSTEM BOOT] Launching Smart Lock Framework Node..."));
}

void logMessage(String msg) {
    Serial.print(F("[LOG] "));
    Serial.println(msg);
}

void logError(String err) {
    Serial.print(F("[ ERROR] "));
    Serial.println(err);
}

// ================= FIRMWARE EXECUTION INITIALIZER =================
void setup() {
    setupSerial();
    setupDisplay();
    setupButtons();
    setupRelay();
    setupBuzzer(); 
    setupGSM();  
    
    // =========================================================
    // 🔥 EMERGENCY EEPROM FLUSH FACTORY RESET HOOK
    // =========================================================
    // To wipe internal variables, uncomment the line execution block below once:
    // resetSystem(); 
    // =========================================================

    loadAdminFromStorage();
    loadUserDatabase();

    // Hardware Monitoring Flash Status Check Diagnostic Output Panel
    Serial.println();
    Serial.println(F("=================================================="));
    Serial.println(F("[DIAGNOSTIC] READING NON-VOLATILE FLASH MEMORY:"));
    Serial.print(F(" -> Saved Admin Name:     ")); Serial.println(adminName);
    Serial.print(F(" -> Is Admin Registered:  ")); Serial.println(isAdminRegistered ? "YES" : "NO");
    Serial.print(F(" -> Stored Phone Number:  [")); Serial.print(adminPhone); Serial.println(F("]"));
    Serial.print(F(" -> Stored PIN Length:    ")); Serial.print(adminPassword.length()); Serial.println(F(" digits"));
    Serial.println(F("=================================================="));
    Serial.println();

    if (!isAdminRegistered) {
        currentState = ST_ADMIN_SETUP_WELCOME; 
        logMessage("Memory empty or uninitialized. Booting onboarding setup wizard.");
    } else {
        currentState = ST_MAIN_MENU;
        selectedUser = adminName;
    }
}

// ================= CONTINUOUS BACKGROUND EXECUTIVE RUNNER =================
void loop() {
    // 1. Process physical keypad configurations
    checkButtons();
    
    // 2. Refresh active asynchronous delay duration boundaries
    checkRelayTimer();
    checkMessageTimer();

    // 3. Scan serial interfaces for asynchronous SIM800L traffic buffers
    checkIncomingSMS();
    isNetworkReady();

    // 4. Safety Firewall Watchdogs: Continuous loop wire evaluation
    verifyLockIntegrity();
    
    // 5. Asynchronous alarm siren modulation tone generation tracking
    checkAlarmAudio();

    // 6. Refresh interface layouts at the assigned frame refresh interval
    if (millis() - lastRefreshTime >= refreshInterval) {
        updateSystem();
        lastRefreshTime = millis();
    }
}
