// ================================================================
// 4-ZONE SECURITY SYSTEM
// ALARM MANAGEMENT
// ================================================================

// ================================================================
// INITIALIZE ALARM
// ================================================================

void initAlarm()
{
  pinMode(BUZZER_PIN, OUTPUT);

  // Fail-safe startup
  digitalWrite(BUZZER_PIN, LOW);

  buzzerState = false;
  alarmLatched = false;

  lastAlarmUpdate = millis();
}

// ================================================================
// SET BUZZER
// ================================================================

void setBuzzer(bool state)
{
  buzzerState = state;

  digitalWrite(
    BUZZER_PIN,
    state ? HIGH : LOW
  );
}

// ================================================================
// UPDATE ALARM
// ================================================================

void updateAlarm()
{
  unsigned long now = millis();

  // ==============================================================
  // CONTINUOUS
  // ==============================================================

#ifdef ALARM_CONTINUOUS

  if (intrusionDetected)
  {
    setBuzzer(true);
  }
  else
  {
    setBuzzer(false);
  }

  return;

#endif

  // ==============================================================
  // PULSED
  // ==============================================================

#ifdef ALARM_PULSED

  if (!intrusionDetected)
  {
    setBuzzer(false);
    return;
  }

  unsigned long interval;

  if (buzzerState)
  {
    interval = ALARM_PULSE_ON;
  }
  else
  {
    interval = ALARM_PULSE_OFF;
  }

  if (now - lastAlarmUpdate >= interval)
  {
    lastAlarmUpdate = now;

    setBuzzer(!buzzerState);
  }

  return;

#endif

  // ==============================================================
  // LATCHED
  // ==============================================================

#ifdef ALARM_LATCHED

  if (intrusionDetected)
  {
    alarmLatched = true;
  }

  if (alarmLatched)
  {
    setBuzzer(true);
  }
  else
  {
    setBuzzer(false);
  }

  return;

#endif

  // Safety fallback
  setBuzzer(false);
}