#include <Arduino.h>
#include <ESP32Servo.h>


//=================================================
// INITIALIZE SERVO
//=================================================

void initializeServo()
{

  smartBin.setPeriodHertz(50);

  smartBin.attach(
                  SERVO_PIN,
                  500,
                  2400
                  );

  smartBin.write(SERVO_CLOSE_ANGLE);

}



//=================================================
// OPEN THE LID
//=================================================

void openLid()
{

  smartBin.write(SERVO_OPEN_ANGLE);

}



//=================================================
// CLOSE THE LID
//=================================================

void closeLid()
{

  smartBin.write(SERVO_CLOSE_ANGLE);

}



//=================================================
// SERVO CONTROLLER
//=================================================

void controlServo()
{


  //------------------------------------------------
  // BIN HAS BEEN EMPTIED
  //------------------------------------------------

  if (binStatus != "FULL")
  {

    lidLocked = false;

    fullAlarmPlayed = false;

  }



  //------------------------------------------------
  // BIN IS FULL
  //------------------------------------------------

  if (binStatus == "FULL")
  {

    lidLocked = true;


    //----------------------------------------------
    // CLOSE THE LID IF IT IS OPEN
    //----------------------------------------------

    if (lidOpened)
    {

      closeLid();

      lidOpened = false;

      lidTimer = 0;


      updateLog(
                "WARNING",
                "BIN FULL. LID CLOSED."
                );

    }


    //----------------------------------------------
    // USER ATTEMPTS TO USE THE BIN
    //----------------------------------------------

    if ((lidDistance <= OPEN_DISTANCE)
        &&
        (!userAlertActive))
    {

      startUserAlert();


      updateLog(
                "WARNING",
                "BIN IS FULL. ACCESS DENIED."
                );

    }


    return;

  }



  //------------------------------------------------
  // OPEN THE LID
  //------------------------------------------------

  if ((lidDistance <= OPEN_DISTANCE)
      &&
      (!lidOpened)
      &&
      (!lidLocked))
  {

    openLid();

    lidOpened = true;

    lidTimer = millis();


    updateLog(
              "INFO",
              "LID OPENED SUCCESSFULLY."
              );

    return;

  }



  //------------------------------------------------
  // WAIT FOR 10 SECONDS
  //------------------------------------------------

  if (lidOpened)
  {

    if ((millis() - lidTimer)
        >= LID_OPEN_TIME)
    {

      closeLid();

      lidOpened = false;

      lidTimer = 0;


      updateLog(
                "INFO",
                "LID CLOSED SUCCESSFULLY."
                );

    }

  }


}