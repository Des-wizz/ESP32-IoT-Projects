#include <Arduino.h>


//=================================================
// INITIALIZE BOTH ULTRASONIC SENSORS
//=================================================

void initializeUltrasonic()
{

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);

  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

}



//=================================================
// READ DISTANCE
//=================================================

float readDistance(uint8_t trigPin,
                   uint8_t echoPin)
{

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);


  long duration = pulseIn(echoPin,
                          HIGH,
                          20000);


  //------------------------------------------------
  // INVALID READING
  //------------------------------------------------

  if(duration == 0)
  {
    return -1.0;
  }


  //------------------------------------------------
  // CALCULATE DISTANCE
  //------------------------------------------------

  float distance = (duration * 0.0343) / 2.0;


  return distance;

}



//=================================================
// READ BOTH ULTRASONIC SENSORS
//=================================================

void readUltrasonicSensors()
{

  float lidReading =
  readDistance(TRIG1,
               ECHO1);


  float wasteReading =
  readDistance(TRIG2,
               ECHO2);



  //------------------------------------------------
  // VALIDATE THE LID SENSOR
  //------------------------------------------------

  if(lidReading > 0.0)
{

    lidDistance = lidReading;

}
else
{

    //No object detected
    lidDistance = 400.0;

}



  //------------------------------------------------
  // VALIDATE THE BIN SENSOR
  //------------------------------------------------

  if((wasteReading > 0.0)
      &&
     (wasteReading <= EMPTY_DISTANCE))
  {

    wasteLevelDistance =
    wasteReading;

  }


}



//=================================================
// CALCULATE WASTE PERCENTAGE
//=================================================

void calculatePercentage()
{


  wastePercentage =

  ((EMPTY_DISTANCE -
   wasteLevelDistance)

   *100.0)

   /

   (EMPTY_DISTANCE -
    FULL_DISTANCE);



  //------------------------------------------------
  // LIMIT VALUES
  //------------------------------------------------

  if(wastePercentage < 0)
  {

    wastePercentage = 0;

  }



  if(wastePercentage > 100)
  {

    wastePercentage = 100;

  }


}



//=================================================
// UPDATE BIN STATUS
//=================================================

void updateBinStatus()
{


  //------------------------------------------------
  // EMPTY
  //------------------------------------------------

  if(wastePercentage <=30)
  {

    binStatus = "EMPTY";

  }



  //------------------------------------------------
  // HALF FULL
  //------------------------------------------------

  else if(wastePercentage <=60)
  {

    binStatus = "HALF FULL";

  }



  //------------------------------------------------
  // ALMOST FULL
  //------------------------------------------------

  else if(wastePercentage <=89)
  {

    binStatus = "ALMOST FULL";

  }



  //------------------------------------------------
  // FULL
  //------------------------------------------------

  else
  {

    binStatus = "FULL";

  }



  //------------------------------------------------
  // ONLY REPORT STATE CHANGES
  //------------------------------------------------

  if(binStatus != previousBinStatus)
  {


    //----------------------------------------------
    // EMPTY
    //----------------------------------------------

    if(binStatus == "EMPTY")
    {

      updateLog(
                "INFO",
                "THE BIN IS EMPTY."
                );

    }



    //----------------------------------------------
    // HALF FULL
    //----------------------------------------------

    else if(binStatus == "HALF FULL")
    {

      updateLog(
                "INFO",
                "THE BIN IS HALF FULL."
                );

    }



    //----------------------------------------------
    // ALMOST FULL
    //----------------------------------------------

    else if(binStatus == "ALMOST FULL")
    {

      updateLog(
                "WARNING",
                "THE BIN IS ALMOST FULL."
                );

    }



    //----------------------------------------------
    // FULL
    //----------------------------------------------

    else if(binStatus == "FULL")
    {

      updateLog(
                "ERROR",
                "THE BIN IS FULL."
                );

    }



    //----------------------------------------------
    // SAVE CURRENT STATE
    //----------------------------------------------

    previousBinStatus =
    binStatus;


  }


}