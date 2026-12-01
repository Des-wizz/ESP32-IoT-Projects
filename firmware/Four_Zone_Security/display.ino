// ================================================================
// 4-ZONE SECURITY SYSTEM
// OLED DISPLAY
// ================================================================

// ================================================================
// INITIALIZE OLED
// ================================================================

void initDisplay()
{
  Wire.begin(
    OLED_SDA_PIN,
    OLED_SCL_PIN
  );

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS))
  {
    displayAvailable = false;

    Serial.println(
      "[OLED] INITIALIZATION FAILED"
    );

    return;
  }

  displayAvailable = true;

  display.clearDisplay();

  display.setTextColor(
    SSD1306_WHITE
  );

  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("SECURITY SYSTEM");

  display.setCursor(0, 16);
  display.println("OLED INITIALIZED");

  display.setCursor(0, 32);
  display.println("SYSTEM STARTING");

  display.display();

  delay(500);
}

// ================================================================
// UPDATE DISPLAY
// ================================================================

void updateDisplay()
{
  unsigned long now = millis();

  if (now - lastDisplayUpdate < DISPLAY_INTERVAL)
  {
    return;
  }

  lastDisplayUpdate = now;

  if (!displayAvailable)
  {
    return;
  }

  if (intrusionDetected)
  {
    displayAlarmStatus();
  }
  else
  {
    displayNormalStatus();
  }
}

// ================================================================
// NORMAL STATUS
// ================================================================

void displayNormalStatus()
{
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("SECURITY SYSTEM");

  display.setCursor(0, 10);
  display.println("----------------");

  display.setCursor(0, 20);

  display.print("Z1:");
  display.print(zone1Motion ? "MOTION" : "CLEAR");

  display.print(" Z2:");
  display.println(zone2Motion ? "MOTION" : "CLEAR");

  display.setCursor(0, 30);

  display.print("Z3:");
  display.print(zone3Motion ? "MOTION" : "CLEAR");

  display.print(" Z4:");
  display.println(zone4Motion ? "MOTION" : "CLEAR");

  display.setCursor(0, 42);
  display.println("----------------");

  display.setCursor(0, 54);

  display.print("SYSTEM: ");

  display.print(
    systemArmed ? "ARMED" : "OFF"
  );

  display.display();
}

// ================================================================
// ALARM STATUS
// ================================================================

void displayAlarmStatus()
{
  int activeZones = getActiveZoneCount();

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("!! SECURITY ALERT !!");

  display.setCursor(0, 13);

  display.print("Z1:");
  display.print(zone1Motion ? "MOTION" : "CLEAR");

  display.setCursor(64, 13);

  display.print("Z2:");
  display.print(zone2Motion ? "MOTION" : "CLEAR");

  display.setCursor(0, 25);

  display.print("Z3:");
  display.print(zone3Motion ? "MOTION" : "CLEAR");

  display.setCursor(64, 25);

  display.print("Z4:");
  display.print(zone4Motion ? "MOTION" : "CLEAR");

  display.setCursor(0, 38);
  display.println("----------------");

  display.setCursor(0, 48);

  if (activeZones == 1)
  {
    display.print("INTRUDER Z");

    if (zone1Motion)
      display.print("1");

    else if (zone2Motion)
      display.print("2");

    else if (zone3Motion)
      display.print("3");

    else if (zone4Motion)
      display.print("4");
  }
  else
  {
    display.print("MULTIPLE ALERT");
  }

  display.setCursor(0, 58);

  display.print("BUZZER: ");

  display.print(
    buzzerState ? "ON" : "OFF"
  );

  display.display();
}