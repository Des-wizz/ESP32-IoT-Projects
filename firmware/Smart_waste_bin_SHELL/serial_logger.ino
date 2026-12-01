#include <Arduino.h>


//=================================================
// UPDATE THE LOG MESSAGE
//=================================================

void updateLog(String level,
               String message)
{

  logLevel = level;
  logMessage = message;

}



//=================================================
// RETURN THE SERVO STATUS
//=================================================

String getServoStatus()
{

  if(lidOpened)
  {
    return "OPEN";
  }

  return "CLOSED";

}



//=================================================
// RETURN THE BUZZER STATUS
//=================================================

String getBuzzerStatus()
{

  if(buzzerState)
  {
    return "ON";
  }

  return "OFF";

}



//=================================================
// DISPLAY THE SYSTEM UPTIME
//=================================================

void displaySystemUptime()
{

  unsigned long totalSeconds =
  millis() / 1000;


  unsigned long hours =
  totalSeconds / 3600;


  unsigned long minutes =
  (totalSeconds % 3600) / 60;


  unsigned long seconds =
  totalSeconds % 60;


  Serial.print("SYSTEM UPTIME      : ");


  if(hours < 10)
  {
    Serial.print("0");
  }

  Serial.print(hours);
  Serial.print(":");


  if(minutes < 10)
  {
    Serial.print("0");
  }

  Serial.print(minutes);
  Serial.print(":");


  if(seconds < 10)
  {
    Serial.print("0");
  }

  Serial.println(seconds);

}



//=================================================
// SERIAL LOGGER
//=================================================

void serialLogger()
{

  Serial.println();

  Serial.println("==================================================");
  Serial.println("               SMART WASTE BIN");
  Serial.println("==================================================");


  //------------------------------------------------
  // SYSTEM UPTIME
  //------------------------------------------------

  displaySystemUptime();


  //------------------------------------------------
  // LOG LEVEL
  //------------------------------------------------

  Serial.println();

  Serial.print("LOG LEVEL          : ");
  Serial.println(logLevel);



  //------------------------------------------------
  // LOG MESSAGE
  //------------------------------------------------

  Serial.println();

  Serial.print("LOG MESSAGE        : ");
  Serial.println(logMessage);



  //------------------------------------------------
  // SENSOR INFORMATION
  //------------------------------------------------

  Serial.println();
  Serial.println("--------------------------------------------------");


  Serial.print("LID DISTANCE       : ");
  Serial.print(lidDistance, 2);
  Serial.println(" cm");


  Serial.print("WASTE DISTANCE     : ");
  Serial.print(wasteLevelDistance, 2);
  Serial.println(" cm");


  Serial.print("WASTE LEVEL        : ");
  Serial.print(wastePercentage, 2);
  Serial.println(" %");


  Serial.print("BIN STATUS         : ");
  Serial.println(binStatus);



  //------------------------------------------------
  // SYSTEM STATES
  //------------------------------------------------

  Serial.println();
  Serial.println("--------------------------------------------------");


  Serial.print("SERVO STATUS       : ");
  Serial.println(getServoStatus());


  Serial.print("BUZZER STATUS      : ");
  Serial.println(getBuzzerStatus());



  //------------------------------------------------
  // FULL BIN WARNING
  //------------------------------------------------

  if(binStatus == "FULL")
  {

    Serial.println();
    Serial.println("WARNING            : PLEASE EMPTY THE BIN.");

  }



  //------------------------------------------------
  // END OF REPORT
  //------------------------------------------------

  Serial.println("==================================================");
  Serial.println();

}