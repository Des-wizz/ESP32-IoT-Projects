#include <Arduino.h>
#include <ESP32Servo.h>


//=================================================
// PIN DEFINITIONS
//=================================================

#define SERVO_PIN                 32

#define TRIG1                     26
#define ECHO1                     25

#define TRIG2                     18
#define ECHO2                     19

#define BUZZER_PIN                5



//=================================================
// TIMING DEFINITIONS (milliseconds)
//=================================================

#define SENSOR_INTERVAL           100
#define SERIAL_INTERVAL           1000
#define BUZZER_INTERVAL           500

//10 Seconds
#define LID_OPEN_TIME             10000

//1 Minute Full Bin Alarm
#define FULL_ALARM_TIME           60000

//5 Seconds User Alert Alarm
#define USER_ALERT_TIME           5000



//=================================================
// SERVO DEFINITIONS
//=================================================

#define SERVO_OPEN_ANGLE          90
#define SERVO_CLOSE_ANGLE         0

//Open when object is 8cm or less
#define OPEN_DISTANCE             8



//=================================================
// BIN CALIBRATION VALUES
//=================================================

#define EMPTY_DISTANCE            30.0
#define FULL_DISTANCE             10.0

#define FULL_BIN_PERCENTAGE       90



//=================================================
// DISTANCE VARIABLES
//=================================================

float lidDistance = 0.0;

float wasteLevelDistance = EMPTY_DISTANCE;

float wastePercentage = 0.0;



//=================================================
// SYSTEM STATUS VARIABLES
//=================================================

String binStatus = "EMPTY";

String previousBinStatus = "EMPTY";


String logLevel = "INFO";

String logMessage =
"SYSTEM INITIALIZED SUCCESSFULLY.";



//=================================================
// SERVO STATES
//=================================================

bool lidOpened = false;



//=================================================
// BUZZER STATES
//=================================================

bool buzzerState = false;

bool alarmActivated = false;



//=================================================
// FULL BIN STATES
//=================================================

bool lidLocked = false;

bool fullAlarmPlayed = false;

bool userAlertActive = false;



//=================================================
// TIMER VARIABLES
//=================================================

unsigned long currentTime = 0;

unsigned long sensorTimer = 0;

unsigned long serialTimer = 0;

unsigned long buzzerTimer = 0;

unsigned long lidTimer = 0;



//=================================================
// FULL BIN TIMERS
//=================================================

unsigned long fullAlarmTimer = 0;

unsigned long userAlertTimer = 0;



//=================================================
// SERVO OBJECT
//=================================================

Servo smartBin;



//=================================================
// FUNCTION PROTOTYPES
//=================================================


//-----------------------------
// SERVO FUNCTIONS
//-----------------------------

void initializeServo();

void openLid();

void closeLid();

void controlServo();



//-----------------------------
// ULTRASONIC FUNCTIONS
//-----------------------------

void initializeUltrasonic();

void readUltrasonicSensors();

float readDistance(uint8_t trigPin,
                   uint8_t echoPin);

void calculatePercentage();

void updateBinStatus();




//-----------------------------
// BUZZER FUNCTIONS
//-----------------------------

void initializeBuzzer();

void buzzerOn();

void buzzerOff();

void checkBuzzer();

void startFullBinAlarm();

void stopFullBinAlarm();

void startUserAlert();

void stopUserAlert();




//-----------------------------
// LOGGER FUNCTIONS
//-----------------------------

void updateLog(String level,
               String message);

void serialLogger();

String getServoStatus();

String getBuzzerStatus();




//=================================================
// SETUP
//=================================================

void setup()
{

  Serial.begin(115200);

  delay(1000);


  initializeServo();

  initializeUltrasonic();

  initializeBuzzer();


  updateLog(
            "INFO",
            "SMART WASTE BIN STARTED SUCCESSFULLY."
            );


  Serial.println();
  Serial.println("SYSTEM READY.");
  Serial.println();

}



//=================================================
// LOOP
//=================================================

void loop()
{

  currentTime = millis();


  //------------------------------------------------
  // SENSOR TASK
  //------------------------------------------------

  if ((currentTime - sensorTimer)
      >= SENSOR_INTERVAL)
  {

    sensorTimer = currentTime;


    readUltrasonicSensors();

    calculatePercentage();

    updateBinStatus();

  }



  //------------------------------------------------
  // SERVO TASK
  //------------------------------------------------

  controlServo();




  //------------------------------------------------
  // BUZZER TASK
  //------------------------------------------------

  checkBuzzer();




  //------------------------------------------------
  // SERIAL LOGGER TASK
  //------------------------------------------------

  if ((currentTime - serialTimer)
      >= SERIAL_INTERVAL)
  {

    serialTimer = currentTime;

    serialLogger();

  }

}