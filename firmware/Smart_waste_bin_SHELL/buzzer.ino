#include <Arduino.h>


//=================================================
// INITIALIZE BUZZER
//=================================================

void initializeBuzzer()
{

  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

}



//=================================================
// TURN BUZZER ON
//=================================================

void buzzerOn()
{

  digitalWrite(BUZZER_PIN, HIGH);

  buzzerState = true;

}



//=================================================
// TURN BUZZER OFF
//=================================================

void buzzerOff()
{

  digitalWrite(BUZZER_PIN, LOW);

  buzzerState = false;

}



//=================================================
// START FULL BIN ALARM
//=================================================

void startFullBinAlarm()
{

  if (!fullAlarmPlayed)
  {

    fullAlarmPlayed = true;

    fullAlarmTimer = millis();

    buzzerTimer = millis();

    buzzerOn();


    updateLog(
              "WARNING",
              "BIN IS FULL."
              );

  }

}



//=================================================
// STOP FULL BIN ALARM
//=================================================

void stopFullBinAlarm()
{

  buzzerOff();

  fullAlarmTimer = 0;

}



//=================================================
// START USER ALERT
//=================================================

void startUserAlert()
{

  if (!userAlertActive)
  {

    userAlertActive = true;

    userAlertTimer = millis();

    buzzerTimer = millis();

    buzzerOn();

  }

}



//=================================================
// STOP USER ALERT
//=================================================

void stopUserAlert()
{

  userAlertActive = false;

  userAlertTimer = 0;

  buzzerOff();

}



//=================================================
// CHECK BUZZER STATUS
//=================================================

void checkBuzzer()
{


  //------------------------------------------------
  // BIN HAS BEEN EMPTIED
  //------------------------------------------------

  if (binStatus != "FULL")
  {

    stopUserAlert();

    fullAlarmTimer = 0;

  }



  //------------------------------------------------
  // START THE 1 MINUTE ALARM
  //------------------------------------------------

  if ((binStatus == "FULL")
      &&
      (!fullAlarmPlayed))
  {

    startFullBinAlarm();

  }



  //------------------------------------------------
  // TOGGLE THE BUZZER EVERY 500ms
  //------------------------------------------------

  if ((fullAlarmPlayed || userAlertActive)
      &&
      ((millis() - buzzerTimer)
       >= BUZZER_INTERVAL))
  {

    buzzerTimer = millis();


    if (buzzerState)
    {

      buzzerOff();

    }
    else
    {

      buzzerOn();

    }

  }



  //------------------------------------------------
  // STOP THE FULL BIN ALARM
  //------------------------------------------------

  if (fullAlarmPlayed)
  {

    if ((millis() - fullAlarmTimer)
        >= FULL_ALARM_TIME)
    {

      buzzerOff();

      fullAlarmTimer = 0;

    }

  }



  //------------------------------------------------
  // STOP THE USER ALERT
  //------------------------------------------------

  if (userAlertActive)
  {

    if ((millis() - userAlertTimer)
        >= USER_ALERT_TIME)
    {

      stopUserAlert();

    }

  }



  //------------------------------------------------
  // BOTH ALARMS ARE INACTIVE
  //------------------------------------------------

  if ((!userAlertActive)
      &&
      (fullAlarmTimer == 0))
  {

    buzzerOff();

  }


}