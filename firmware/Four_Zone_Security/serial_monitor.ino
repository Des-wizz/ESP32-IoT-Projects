// ================================================================
// 4-ZONE SECURITY SYSTEM
// SERIAL MONITOR
// ================================================================

// ================================================================
// INITIALIZE SERIAL
// ================================================================

void initSerialMonitor()
{
  Serial.begin(115200);

  delay(100);

  Serial.println();
  Serial.println("================================");
  Serial.println("   ESP32 SECURITY SYSTEM");
  Serial.println("================================");
  Serial.println("4-ZONE MOTION SECURITY SYSTEM");
}

// ================================================================
// SENSOR STATE CHANGES
// ================================================================

void reportSensorStateChanges()
{
  // ==============================================================
  // ZONE 1
  // ==============================================================

  if (zone1Motion != previousZone1Motion)
  {
    if (zone1Motion)
    {
      Serial.println(
        "[SECURITY] Zone 1 MOTION DETECTED"
      );
    }
    else
    {
      Serial.println(
        "[SECURITY] Zone 1 MOTION CLEARED"
      );
    }
  }

  // ==============================================================
  // ZONE 2
  // ==============================================================

  if (zone2Motion != previousZone2Motion)
  {
    if (zone2Motion)
    {
      Serial.println(
        "[SECURITY] Zone 2 MOTION DETECTED"
      );
    }
    else
    {
      Serial.println(
        "[SECURITY] Zone 2 MOTION CLEARED"
      );
    }
  }

  // ==============================================================
  // ZONE 3
  // ==============================================================

  if (zone3Motion != previousZone3Motion)
  {
    if (zone3Motion)
    {
      Serial.println(
        "[SECURITY] Zone 3 MOTION DETECTED"
      );
    }
    else
    {
      Serial.println(
        "[SECURITY] Zone 3 MOTION CLEARED"
      );
    }
  }

  // ==============================================================
  // ZONE 4
  // ==============================================================

  if (zone4Motion != previousZone4Motion)
  {
    if (zone4Motion)
    {
      Serial.println(
        "[SECURITY] Zone 4 MOTION DETECTED"
      );
    }
    else
    {
      Serial.println(
        "[SECURITY] Zone 4 MOTION CLEARED"
      );
    }
  }

  // ==============================================================
  // MULTIPLE ZONE EVENT
  // ==============================================================

  int activeZones = getActiveZoneCount();

  if (activeZones > 1)
  {
    Serial.print(
      "[SECURITY] MULTIPLE INTRUSION DETECTED"
    );

    Serial.print(" | Zones: ");

    Serial.println(
      getTriggeredZones()
    );
  }
}

// ================================================================
// UPDATE SERIAL
// ================================================================

void updateSerialMonitor()
{
  unsigned long now = millis();

  reportSensorStateChanges();

  if (now - lastSerialUpdate < SERIAL_INTERVAL)
  {
    return;
  }

  lastSerialUpdate = now;

  Serial.print("[STATUS] ");

  Serial.print("Z1=");
  Serial.print(zone1Motion ? "MOTION" : "CLEAR");

  Serial.print(" | Z2=");
  Serial.print(zone2Motion ? "MOTION" : "CLEAR");

  Serial.print(" | Z3=");
  Serial.print(zone3Motion ? "MOTION" : "CLEAR");

  Serial.print(" | Z4=");
  Serial.print(zone4Motion ? "MOTION" : "CLEAR");

  Serial.print(" | ACTIVE=");
  Serial.print(getActiveZoneCount());

  Serial.print(" | BUZZER=");
  Serial.print(buzzerState ? "ON" : "OFF");

  Serial.print(" | WIFI=");
  Serial.print(wifiConnected ? "CONNECTED" : "OFFLINE");

  Serial.print(" | BLYNK=");
  Serial.println(
    blynkConnected ? "CONNECTED" : "OFFLINE"
  );
}