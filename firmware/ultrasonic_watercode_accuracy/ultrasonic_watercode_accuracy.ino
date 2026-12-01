
// =====================================================
// WATER MONITORING SYSTEM
// AUTO REFILL CYCLE VERSION
//
// AUTO OPERATION:
//   <= 20%  -> PUMP ON
//   20-99%  -> PUMP REMAINS ON
//   100%    -> PUMP OFF
//
// AFTER REACHING 100%:
//   Tank falls to <= 20% -> PUMP ON AGAIN
//
// FC-28 DRY-RUN PROTECTION:
//   NO SOURCE WATER -> PUMP OFF
//
// IMPORTANT:
//   ENTER on MAIN screen ONLY opens MENU.
//   AUTO/MANUAL can only be changed inside MENU.
// =====================================================


#define BLYNK_TEMPLATE_ID   "TMPL2MVtEH01r"
#define BLYNK_TEMPLATE_NAME "water monitoring"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"


#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>


// =====================================================
// WIFI & BLYNK
// =====================================================

char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

BlynkTimer bTimer;


// =====================================================
// PINS
// =====================================================

#define TRIG_PIN       23
#define ECHO_PIN       34
#define FC28_PIN       39

#define RELAY_PIN      27
#define BUZZER_PIN      5

#define BTN_UP         33
#define BTN_DOWN       32
#define BTN_ENTER      14
#define BTN_ESC        13   // Moved from GPIO 12 (boot strapping pin)


// =====================================================
// OLED
// =====================================================

#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT   64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);


// =====================================================
// SETTINGS & CALIBRATION
// =====================================================

const unsigned long ALARM_TIMEOUT = 60000UL;

const float SENSOR_OFFSET  = 8.0;

const float TANK_BOTTOM_CM = 16.00;


// =====================================================
// AUTOMATIC PUMP LEVELS
// =====================================================

const float PUMP_START_LEVEL = 20.0;

const float PUMP_STOP_LEVEL  = 99.0;


// =====================================================
// ALARM
// =====================================================

unsigned long alarmStartTime = 0;

bool alarmActive = false;


// =====================================================
// DEVICE STATE
// =====================================================

struct DeviceState {

  float percentage = 0;

  float distance = 0;

  int fc28Value = 0;

  bool waterAvailable = false;

  bool autoMode = true;

  bool pumpActive = false;

  bool muted = false;

};

DeviceState state;


// =====================================================
// LEVEL FILTER
// =====================================================

float lastStablePerc = 0.0;


// =====================================================
// UI
// =====================================================

enum UI_Screen {

  MAIN,

  MENU

};

UI_Screen currentScreen = MAIN;

int menuSelection = 0;

unsigned long lastDebounce = 0;


// =====================================================
// FC-28 WATER THRESHOLD
// =====================================================

const int FC28_WATER_THRESHOLD = 1200;


// =====================================================
// ULTRASONIC READING
// =====================================================

float readUltrasonic() {

  digitalWrite(
    TRIG_PIN,
    LOW
  );

  delayMicroseconds(2);


  digitalWrite(
    TRIG_PIN,
    HIGH
  );

  delayMicroseconds(10);


  digitalWrite(
    TRIG_PIN,
    LOW
  );


  unsigned long dur =
    pulseIn(
      ECHO_PIN,
      HIGH,
      30000UL
    );


  return (
    dur == 0
  )
    ? -1.0
    : (
        (dur / 1e6f) *
        (343.0f / 2.0f) *
        100.0f
      );

}


// =====================================================
// FILTERED DISTANCE (NON-BLOCKING)
// =====================================================
//
// Takes ONE ultrasonic sample every 20 ms instead of
// 15 samples in a row with delay(). The loop keeps
// running between samples, so buttons and Blynk stay
// responsive.
//
// Returns true when all 15 samples are collected and
// a new median distance has been written to result.
// =====================================================

const int DIST_SAMPLES = 15;

const unsigned long DIST_SAMPLE_INTERVAL = 20;

float distSamples[DIST_SAMPLES];

int distSampleCount = 0;

unsigned long lastDistSampleTime = 0;


bool sampleFilteredDistance(
  float &result
) {

  if (
    millis() -
    lastDistSampleTime <
    DIST_SAMPLE_INTERVAL
  ) {

    return false;

  }


  lastDistSampleTime =
    millis();


  float val =
    readUltrasonic();


  distSamples[distSampleCount] =
    (
      val <= 0
    )
      ? TANK_BOTTOM_CM + SENSOR_OFFSET
      : val;


  distSampleCount++;


  if (
    distSampleCount <
    DIST_SAMPLES
  ) {

    return false;

  }


  distSampleCount = 0;


  const int SAMPLES = DIST_SAMPLES;

  float *samples = distSamples;


  // ---------------------------------------------------
  // SORT
  // ---------------------------------------------------

  for (
    int i = 0;
    i < SAMPLES - 1;
    i++
  ) {

    for (
      int j = i + 1;
      j < SAMPLES;
      j++
    ) {

      if (
        samples[j] < samples[i]
      ) {

        float t =
          samples[i];

        samples[i] =
          samples[j];

        samples[j] =
          t;

      }

    }

  }


  // ---------------------------------------------------
  // MEDIAN
  // ---------------------------------------------------

  float dist =
    samples[SAMPLES / 2];


  dist -= SENSOR_OFFSET;


  if (
    dist < 0
  ) {

    dist = 0;

  }


  if (
    dist > TANK_BOTTOM_CM
  ) {

    dist =
      TANK_BOTTOM_CM;

  }


  result = dist;

  return true;

}


// =====================================================
// PROCESS LEVEL
// =====================================================

float processLevel(
  float currentDist
) {

  float raw =
    (
      (TANK_BOTTOM_CM - currentDist)
      /
      TANK_BOTTOM_CM
    )
    *
    100.0;


  // ---------------------------------------------------
  // EMPTY
  // ---------------------------------------------------

  if (
    currentDist >=
    (TANK_BOTTOM_CM - 0.7)
  ) {

    raw = 0;

    lastStablePerc = 0;

    return 0;

  }


  raw =
    constrain(
      raw,
      0,
      100
    );


  // ---------------------------------------------------
  // ORIGINAL PUMP FILTER BEHAVIOR
  // ---------------------------------------------------

  if (
    state.pumpActive &&
    raw < lastStablePerc
  ) {

    raw =
      lastStablePerc;

  }


  float filterFactor =
    0.05;


  float filtered =
    (
      raw *
      filterFactor
    )
    +
    (
      lastStablePerc *
      (1.0 - filterFactor)
    );


  lastStablePerc =
    filtered;


  // ---------------------------------------------------
  // FULL TANK ENDPOINT
  // ---------------------------------------------------

  if (
    filtered >= 99.0
  ) {

    lastStablePerc =
      100.0;

    return 100.0;

  }


  return filtered;

}


// =====================================================
// FC-28
// =====================================================

int readFC28() {

  long total = 0;

  const int SAMPLES = 10;


  for (
    int i = 0;
    i < SAMPLES;
    i++
  ) {

    total +=
      analogRead(
        FC28_PIN
      );

    delay(2);

  }


  return (
    total /
    SAMPLES
  );

}


// =====================================================
// WATER AVAILABLE
// =====================================================

bool checkWaterAvailability(
  int value
) {

  return (
    value >=
    FC28_WATER_THRESHOLD
  );

}


// =====================================================
// BLYNK MODE
// =====================================================

BLYNK_WRITE(V3) {

  state.autoMode =
    param.asInt();


  if (
    state.autoMode
  ) {

    // Let automatic control immediately
    // take ownership of the pump.

    updatePumpLogic();

  }

}


// =====================================================
// BLYNK PUMP
// =====================================================

BLYNK_WRITE(V2) {

  if (
    !state.autoMode
  ) {

    // Manual mode only.

    if (
      state.waterAvailable
    ) {

      state.pumpActive =
        param.asInt();

    }

    else {

      state.pumpActive =
        false;

      Blynk.virtualWrite(
        V2,
        0
      );

    }

  }

  else {

    // AUTO mode owns the pump.

    Blynk.virtualWrite(
      V2,
      state.pumpActive
    );

  }

}


// =====================================================
// BLYNK MUTE
// =====================================================

BLYNK_WRITE(V4) {

  state.muted =
    param.asInt();

}


// =====================================================
// SEND DATA TO BLYNK
// =====================================================

void sendDataToBlynk() {

  if (
    !Blynk.connected()
  ) {

    return;

  }


  Blynk.virtualWrite(
    V0,
    state.percentage
  );


  Blynk.virtualWrite(
    V1,
    state.distance
  );


  Blynk.virtualWrite(
    V2,
    state.pumpActive
  );


  Blynk.virtualWrite(
    V3,
    state.autoMode
  );


  Blynk.virtualWrite(
    V4,
    state.muted
  );

}


// =====================================================
// AUTOMATIC PUMP LOGIC
// =====================================================
//
// THIS IS THE IMPORTANT PART.
//
// AUTO REFILL CYCLE:
//
//  <=20%  -> START PUMP
//  >20%   -> KEEP PUMP RUNNING
//  >=99%  -> STOP PUMP
//
// Once the pump has started, it remains ON while
// the tank is filling. It does NOT switch OFF when
// the level rises above 20%.
//
// After reaching 99%, it stops.
//
// When the tank later falls back to 20%, it starts
// another filling cycle.
//
// FC-28 always has priority.
// =====================================================

void updatePumpLogic() {

  // ===================================================
  // NO SOURCE WATER
  // ===================================================

  if (
    !state.waterAvailable
  ) {

    state.pumpActive =
      false;

  }


  // ===================================================
  // AUTO MODE
  // ===================================================

  else if (
    state.autoMode
  ) {

    // -------------------------------------------------
    // START A NEW FILLING CYCLE
    // -------------------------------------------------

    if (
      state.percentage <=
      PUMP_START_LEVEL
    ) {

      state.pumpActive =
        true;

    }


    // -------------------------------------------------
    // STOP AT FULL
    // -------------------------------------------------

    else if (
      state.percentage >=
      PUMP_STOP_LEVEL
    ) {

      state.pumpActive =
        false;

    }


    // -------------------------------------------------
    // BETWEEN 20% AND 99%
    //
    // IMPORTANT:
    // DO NOTHING HERE.
    //
    // This allows the pump to remain ON while filling.
    // -------------------------------------------------

  }


  // ===================================================
  // WRITE RELAY
  // ===================================================

  digitalWrite(
    RELAY_PIN,
    state.pumpActive
      ? HIGH
      : LOW
  );

}


// =====================================================
// BUTTON INPUT
// =====================================================

void handleInput() {

  if (
    millis() -
    lastDebounce <
    200
  ) {

    return;

  }


  // ===================================================
  // UP
  // ===================================================

  if (
    digitalRead(
      BTN_UP
    ) == LOW
  ) {

    if (
      currentScreen ==
      MENU
    ) {

      menuSelection =
        (
          menuSelection +
          2
        ) % 3;

    }


    lastDebounce =
      millis();

    return;

  }


  // ===================================================
  // DOWN
  // ===================================================

  if (
    digitalRead(
      BTN_DOWN
    ) == LOW
  ) {

    if (
      currentScreen ==
      MENU
    ) {

      menuSelection =
        (
          menuSelection +
          1
        ) % 3;

    }


    lastDebounce =
      millis();

    return;

  }


  // ===================================================
  // ENTER
  // ===================================================

  if (
    digitalRead(
      BTN_ENTER
    ) == LOW
  ) {

    // -------------------------------------------------
    // MAIN SCREEN
    //
    // ENTER ONLY OPENS MENU.
    // -------------------------------------------------

    if (
      currentScreen ==
      MAIN
    ) {

      currentScreen =
        MENU;

    }


    // -------------------------------------------------
    // MENU
    // -------------------------------------------------

    else {

      // -----------------------------------------------
      // PUMP
      // -----------------------------------------------

      if (
        menuSelection == 0
      ) {

        if (
          !state.autoMode &&
          state.waterAvailable
        ) {

          state.pumpActive =
            !state.pumpActive;

        }

      }


      // -----------------------------------------------
      // MODE
      // -----------------------------------------------

      else if (
        menuSelection == 1
      ) {

        state.autoMode =
          !state.autoMode;


        if (
          state.autoMode
        ) {

          updatePumpLogic();

        }

      }


      // -----------------------------------------------
      // MUTE
      // -----------------------------------------------

      else if (
        menuSelection == 2
      ) {

        state.muted =
          !state.muted;

      }

    }


    lastDebounce =
      millis();

    return;

  }


  // ===================================================
  // ESC
  // ===================================================

  if (
    digitalRead(
      BTN_ESC
    ) == LOW
  ) {

    currentScreen =
      MAIN;


    lastDebounce =
      millis();

    return;

  }

}


// =====================================================
// OLED
// =====================================================

void refreshDisplay() {

  display.clearDisplay();

  display.setTextColor(
    WHITE
  );


  // ===================================================
  // MAIN
  // ===================================================

  if (
    currentScreen ==
    MAIN
  ) {

    display.setTextSize(1);

    display.setCursor(
      0,
      0
    );


    display.printf(
      "%s",
      state.autoMode
        ? "AUTO MODE"
        : "MANUAL MODE"
    );


    // -------------------------------------------------
    // PUMP STATUS
    // -------------------------------------------------

    if (
      state.pumpActive
    ) {

      display.fillRect(
        80,
        0,
        48,
        9,
        WHITE
      );

      display.setTextColor(
        BLACK
      );

    }


    display.setCursor(
      85,
      1
    );


    display.printf(
      "PUMP:%s",
      state.pumpActive
        ? "ON"
        : "OFF"
    );


    display.setTextColor(
      WHITE
    );


    display.drawFastHLine(
      0,
      11,
      128,
      WHITE
    );


    // -------------------------------------------------
    // LEVEL
    // -------------------------------------------------

    display.setTextSize(5);


    int xPos;


    if (
      state.percentage < 10
    ) {

      xPos = 42;

    }

    else if (
      state.percentage < 100
    ) {

      xPos = 24;

    }

    else {

      xPos = 6;

    }


    display.setCursor(
      xPos,
      18
    );


    display.printf(
      "%.0f%%",
      state.percentage
    );

  }


  // ===================================================
  // MENU
  // ===================================================

  else {

    display.setTextSize(1);

    display.setCursor(
      0,
      0
    );


    display.println(
      "----- SETTINGS -----"
    );


    display.setCursor(
      0,
      25
    );


    display.printf(
      "%s 1. PUMP: %s\n",
      (
        menuSelection == 0
          ? ">"
          : " "
      ),
      state.pumpActive
        ? "ON"
        : "OFF"
    );


    display.printf(
      "%s 2. MODE: %s",
      (
        menuSelection == 1
          ? ">"
          : " "
      ),
      state.autoMode
        ? "AUTO"
        : "MANUAL"
    );


    display.printf(
      "\n%s 3. MUTE: %s",
      (
        menuSelection == 2
          ? ">"
          : " "
      ),
      state.muted
        ? "ON"
        : "OFF"
    );


    display.setCursor(
      0,
      55
    );


    display.println(
      "[ESC] BACK"
    );

  }


  display.display();

}


// =====================================================
// ALARM
// =====================================================

void updateAlarmAdvanced() {

  bool shouldBeep = false;


  // ===================================================
  // LOW LEVEL
  // ===================================================

  if (
    state.percentage < 10.0
  ) {

    if (
      !alarmActive
    ) {

      alarmStartTime =
        millis();

      alarmActive =
        true;

    }


    if (
      !state.autoMode ||
      (
        millis() -
        alarmStartTime <
        ALARM_TIMEOUT
      )
    ) {

      if (
        (
          millis() /
          500
        ) % 2 == 0
      ) {

        shouldBeep =
          true;

      }

    }

  }


  // ===================================================
  // FULL LEVEL
  // ===================================================

  else if (
    state.percentage >= 100.0
  ) {

    if (
      !alarmActive
    ) {

      alarmStartTime =
        millis();

      alarmActive =
        true;

    }


    if (
      !state.autoMode ||
      (
        millis() -
        alarmStartTime <
        ALARM_TIMEOUT
      )
    ) {

      if (
        (
          millis() /
          100
        ) % 2 == 0
      ) {

        shouldBeep =
          true;

      }

    }

  }


  // ===================================================
  // NORMAL
  // ===================================================

  else {

    alarmActive =
      false;

    alarmStartTime =
      0;

  }


  digitalWrite(
    BUZZER_PIN,
    (
      shouldBeep &&
      !state.muted
    )
      ? HIGH
      : LOW
  );

}


// =====================================================
// SERIAL
// =====================================================

void logToSerial() {

  Serial.printf(
    "Dist: %.2fcm | "
    "Level: %.1f%% | "
    "FC28: %d | "
    "Water: %s | "
    "Pump: %s | "
    "Mode: %s | "
    "Blynk: %s\n",

    state.distance,

    state.percentage,

    state.fc28Value,

    state.waterAvailable
      ? "YES"
      : "NO",

    state.pumpActive
      ? "ON"
      : "OFF",

    state.autoMode
      ? "AUTO"
      : "MANUAL",

    Blynk.connected()
      ? "ONLINE"
      : "OFFLINE"
  );

}


// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(
    115200
  );


  // ===================================================
  // PINS
  // ===================================================

  pinMode(
    TRIG_PIN,
    OUTPUT
  );

  pinMode(
    ECHO_PIN,
    INPUT
  );

  pinMode(
    FC28_PIN,
    INPUT
  );

  pinMode(
    RELAY_PIN,
    OUTPUT
  );

  pinMode(
    BUZZER_PIN,
    OUTPUT
  );


  pinMode(
    BTN_UP,
    INPUT_PULLUP
  );

  pinMode(
    BTN_DOWN,
    INPUT_PULLUP
  );

  pinMode(
    BTN_ENTER,
    INPUT_PULLUP
  );

  pinMode(
    BTN_ESC,
    INPUT_PULLUP
  );


  // ===================================================
  // INITIAL OUTPUT
  // ===================================================

  digitalWrite(
    RELAY_PIN,
    LOW
  );

  digitalWrite(
    BUZZER_PIN,
    LOW
  );


  // ===================================================
  // ADC
  // ===================================================

  analogReadResolution(
    12
  );


  // ===================================================
  // OLED
  // ===================================================

  if (
    !display.begin(
      SSD1306_SWITCHCAPVCC,
      0x3C
    )
  ) {

    Serial.println(
      "OLED Fail"
    );

  }


  display.clearDisplay();

  display.display();


  // ===================================================
  // BLYNK
  // ===================================================

  Blynk.config(
    BLYNK_AUTH_TOKEN
  );


  // ===================================================
  // WIFI
  // ===================================================

  WiFi.mode(
    WIFI_STA
  );

  WiFi.begin(
    ssid,
    pass
  );


  // ===================================================
  // BLYNK TIMER
  // ===================================================

  bTimer.setInterval(
    2000L,
    sendDataToBlynk
  );


  // ===================================================
  // DEFAULT STATE
  // ===================================================

  state.autoMode =
    true;

  state.pumpActive =
    false;

  state.muted =
    false;


  Serial.println();

  Serial.println(
    "================================"
  );

  Serial.println(
    " WATER MONITORING SYSTEM STARTED"
  );

  Serial.println(
    " AUTO REFILL: 20% -> 100%"
  );

  Serial.println(
    " MODE: AUTO"
  );

  Serial.println(
    "================================"
  );

}


// =====================================================
// LOOP
// =====================================================

void loop() {

  // ---------------------------------------------------
  // BLYNK
  //
  // Blynk.run() must be called to keep the connection.
  // If Wi-Fi is up but Blynk is not connected, try to
  // connect (1 s max) every 10 s so the pump control
  // is never paused for long.
  // ---------------------------------------------------

  static unsigned long
    lastBlynkAttempt = 0;


  if (
    WiFi.status() == WL_CONNECTED
  ) {

    if (
      Blynk.connected()
    ) {

      Blynk.run();

    }

    else if (
      millis() -
      lastBlynkAttempt >=
      10000
      ||
      lastBlynkAttempt == 0
    ) {

      lastBlynkAttempt =
        millis();

      Blynk.connect(1000);

    }

  }


  bTimer.run();


  // ---------------------------------------------------
  // BUTTONS
  // ---------------------------------------------------

  handleInput();


  // ---------------------------------------------------
  // ULTRASONIC + LEVEL + FC-28
  //
  // Runs only when a new 15-sample median is ready
  // (about every 300 ms), same rate as before, so the
  // level filter behaves the same.
  // ---------------------------------------------------

  float newDistance;


  if (
    sampleFilteredDistance(
      newDistance
    )
  ) {

    state.distance =
      newDistance;


    state.percentage =
      processLevel(
        state.distance
      );


    state.fc28Value =
      readFC28();


    state.waterAvailable =
      checkWaterAvailability(
        state.fc28Value
      );

  }


  // ---------------------------------------------------
  // PUMP
  // ---------------------------------------------------

  updatePumpLogic();


  // ---------------------------------------------------
  // ALARM
  // ---------------------------------------------------

  updateAlarmAdvanced();


  // ---------------------------------------------------
  // OLED (every 150 ms; menu changes show immediately)
  // ---------------------------------------------------

  static unsigned long
    lastDisplay = 0;

  static unsigned long
    lastDisplayedPress = 0;


  if (
    millis() -
    lastDisplay >=
    150
    ||
    lastDebounce !=
    lastDisplayedPress
  ) {

    lastDisplay =
      millis();

    lastDisplayedPress =
      lastDebounce;

    refreshDisplay();

  }


  // ---------------------------------------------------
  // SERIAL
  // ---------------------------------------------------

  static unsigned long
    lastSerial = 0;


  if (
    millis() -
    lastSerial >=
    1000
  ) {

    lastSerial =
      millis();

    logToSerial();

  }

}

