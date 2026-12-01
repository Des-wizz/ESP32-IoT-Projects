// ================================================================
// 4-ZONE SECURITY SYSTEM
// BLYNK IoT
// ================================================================

// ================================================================
// INITIALIZE BLYNK
// ================================================================

void initBlynk()
{
  Serial.println();
  Serial.println("[BLYNK] INITIALIZING...");

  // --------------------------------------------------------------
  // Start Wi-Fi manually
  // --------------------------------------------------------------

  WiFi.mode(WIFI_STA);

  WiFi.begin(
    WIFI_SSID,
    WIFI_PASSWORD
  );

  Serial.print("[WIFI] Connecting");

  unsigned long startTime = millis();

  while (
    WiFi.status() != WL_CONNECTED &&
    millis() - startTime < 10000
  )
  {
    delay(100);

    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED)
  {
    wifiConnected = true;

    Serial.println("[WIFI] CONNECTED");
    Serial.print("[WIFI] IP: ");
    Serial.println(WiFi.localIP());

    // ------------------------------------------------------------
    // Configure Blynk without blocking indefinitely
    // ------------------------------------------------------------

    Blynk.config(BLYNK_AUTH_TOKEN);

    if (Blynk.connect(3000))
    {
      blynkConnected = true;

      Serial.println("[BLYNK] CONNECTED");
    }
    else
    {
      blynkConnected = false;

      Serial.println(
        "[BLYNK] CONNECTION FAILED"
      );
    }
  }
  else
  {
    wifiConnected = false;
    blynkConnected = false;

    Serial.println(
      "[WIFI] CONNECTION FAILED"
    );

    Serial.println(
      "[SYSTEM] LOCAL SECURITY REMAINS ACTIVE"
    );
  }

  lastBlynkReconnectAttempt = millis();
}

// ================================================================
// UPDATE BLYNK
// ================================================================

void updateBlynk()
{
  unsigned long now = millis();

  // --------------------------------------------------------------
  // Check Wi-Fi
  // --------------------------------------------------------------

  if (WiFi.status() == WL_CONNECTED)
  {
    wifiConnected = true;
  }
  else
  {
    wifiConnected = false;
    blynkConnected = false;
  }

  // --------------------------------------------------------------
  // Run Blynk
  // --------------------------------------------------------------

  if (wifiConnected)
  {
    Blynk.run();

    blynkConnected = Blynk.connected();
  }

  // --------------------------------------------------------------
  // Reconnect if required
  // --------------------------------------------------------------

  if (
    wifiConnected &&
    !blynkConnected &&
    now - lastBlynkReconnectAttempt >=
      BLYNK_RECONNECT_INTERVAL
  )
  {
    lastBlynkReconnectAttempt = now;

    Serial.println(
      "[BLYNK] Attempting reconnection..."
    );

    if (Blynk.connect(1000))
    {
      blynkConnected = true;

      Serial.println(
        "[BLYNK] RECONNECTED"
      );
    }
  }

  // --------------------------------------------------------------
  // Send dashboard status
  // --------------------------------------------------------------

  if (
    blynkConnected &&
    now - lastBlynkStatusUpdate >=
      BLYNK_STATUS_INTERVAL
  )
  {
    lastBlynkStatusUpdate = now;

    sendBlynkStatus();
  }

  // --------------------------------------------------------------
  // Detect new security events
  // --------------------------------------------------------------

  handleBlynkSecurityEvents();
}

// ================================================================
// SEND SENSOR STATUS TO BLYNK
// ================================================================

void sendBlynkStatus()
{
  if (!blynkConnected)
  {
    return;
  }

  // Zone states
  Blynk.virtualWrite(
    VPIN_ZONE1,
    zone1Motion ? 1 : 0
  );

  Blynk.virtualWrite(
    VPIN_ZONE2,
    zone2Motion ? 1 : 0
  );

  Blynk.virtualWrite(
    VPIN_ZONE3,
    zone3Motion ? 1 : 0
  );

  Blynk.virtualWrite(
    VPIN_ZONE4,
    zone4Motion ? 1 : 0
  );

  // Overall security
  Blynk.virtualWrite(
    VPIN_SECURITY,
    intrusionDetected ? 1 : 0
  );

  // Buzzer
  Blynk.virtualWrite(
    VPIN_BUZZER,
    buzzerState ? 1 : 0
  );

  // Wi-Fi
  Blynk.virtualWrite(
    VPIN_WIFI,
    wifiConnected ? 1 : 0
  );

  // Active zone count
  Blynk.virtualWrite(
    VPIN_ACTIVE_ZONES,
    getActiveZoneCount()
  );
}

// ================================================================
// HANDLE NEW INTRUSION EVENTS
// ================================================================

void handleBlynkSecurityEvents()
{
  if (!blynkConnected)
  {
    return;
  }

  // --------------------------------------------------------------
  // Zone 1
  // --------------------------------------------------------------

  if (
    zone1Motion &&
    !previousZone1Motion
  )
  {
    Blynk.logEvent(
      EVENT_ZONE1,
      String("Motion detected at ") +
      ZONE1_NAME
    );
  }

  // --------------------------------------------------------------
  // Zone 2
  // --------------------------------------------------------------

  if (
    zone2Motion &&
    !previousZone2Motion
  )
  {
    Blynk.logEvent(
      EVENT_ZONE2,
      String("Motion detected at ") +
      ZONE2_NAME
    );
  }

  // --------------------------------------------------------------
  // Zone 3
  // --------------------------------------------------------------

  if (
    zone3Motion &&
    !previousZone3Motion
  )
  {
    Blynk.logEvent(
      EVENT_ZONE3,
      String("Motion detected at ") +
      ZONE3_NAME
    );
  }

  // --------------------------------------------------------------
  // Zone 4
  // --------------------------------------------------------------

  if (
    zone4Motion &&
    !previousZone4Motion
  )
  {
    Blynk.logEvent(
      EVENT_ZONE4,
      String("Motion detected at ") +
      ZONE4_NAME
    );
  }

  // --------------------------------------------------------------
  // Multiple zone detection
  // --------------------------------------------------------------

  int activeZones = getActiveZoneCount();

  int previousActiveZones =
    (previousZone1Motion ? 1 : 0) +
    (previousZone2Motion ? 1 : 0) +
    (previousZone3Motion ? 1 : 0) +
    (previousZone4Motion ? 1 : 0);

  if (
    activeZones > 1 &&
    previousActiveZones <= 1
  )
  {
    String message =
      "Multiple intrusion detected. Zones: ";

    message += getTriggeredZones();

    Blynk.logEvent(
      EVENT_MULTIPLE,
      message
    );
  }
}