// ================================================================
// 4-ZONE SECURITY SYSTEM
// SENSOR MANAGEMENT
// ================================================================

// ================================================================
// INITIALIZE SENSORS
// ================================================================

void initSensors()
{
  pinMode(PIR_ZONE1_PIN, INPUT);
  pinMode(PIR_ZONE2_PIN, INPUT);
  pinMode(PIR_ZONE3_PIN, INPUT);
  pinMode(PIR_ZONE4_PIN, INPUT);

  zone1Motion =
    digitalRead(PIR_ZONE1_PIN) == PIR_ACTIVE_STATE;

  zone2Motion =
    digitalRead(PIR_ZONE2_PIN) == PIR_ACTIVE_STATE;

  zone3Motion =
    digitalRead(PIR_ZONE3_PIN) == PIR_ACTIVE_STATE;

  zone4Motion =
    digitalRead(PIR_ZONE4_PIN) == PIR_ACTIVE_STATE;

  // Prevent false startup notifications
  previousZone1Motion = zone1Motion;
  previousZone2Motion = zone2Motion;
  previousZone3Motion = zone3Motion;
  previousZone4Motion = zone4Motion;

  intrusionDetected = anyMotionDetected();
}

// ================================================================
// UPDATE SENSORS
// ================================================================

void updateSensors()
{
  unsigned long now = millis();

  if (now - lastSensorUpdate < SENSOR_INTERVAL)
  {
    return;
  }

  lastSensorUpdate = now;

  // Save previous states
  previousZone1Motion = zone1Motion;
  previousZone2Motion = zone2Motion;
  previousZone3Motion = zone3Motion;
  previousZone4Motion = zone4Motion;

  // Read sensors
  zone1Motion =
    digitalRead(PIR_ZONE1_PIN) == PIR_ACTIVE_STATE;

  zone2Motion =
    digitalRead(PIR_ZONE2_PIN) == PIR_ACTIVE_STATE;

  zone3Motion =
    digitalRead(PIR_ZONE3_PIN) == PIR_ACTIVE_STATE;

  zone4Motion =
    digitalRead(PIR_ZONE4_PIN) == PIR_ACTIVE_STATE;

  // Overall security state
  intrusionDetected = anyMotionDetected();
}

// ================================================================
// ANY MOTION?
// ================================================================

bool anyMotionDetected()
{
  return (
    zone1Motion ||
    zone2Motion ||
    zone3Motion ||
    zone4Motion
  );
}

// ================================================================
// ACTIVE ZONE COUNT
// ================================================================

int getActiveZoneCount()
{
  int count = 0;

  if (zone1Motion) count++;
  if (zone2Motion) count++;
  if (zone3Motion) count++;
  if (zone4Motion) count++;

  return count;
}

// ================================================================
// GET ACTIVE ZONE LIST
// ================================================================

String getTriggeredZones()
{
  String zones = "";

  if (zone1Motion)
  {
    zones += "1";
  }

  if (zone2Motion)
  {
    if (zones.length() > 0)
      zones += ", ";

    zones += "2";
  }

  if (zone3Motion)
  {
    if (zones.length() > 0)
      zones += ", ";

    zones += "3";
  }

  if (zone4Motion)
  {
    if (zones.length() > 0)
      zones += ", ";

    zones += "4";
  }

  return zones;
}