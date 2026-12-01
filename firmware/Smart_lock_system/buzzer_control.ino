/* =========================================================
   BUZZER AUDIO CONTROL ENGINE (NON-BLOCKING MODULATED ALARM)
========================================================= */

// Tracking parameters for high-intensity alarm modulation
unsigned long lastBuzzerToggleTime = 0;
const int buzzerSirenInterval = 150; // Speed of the siren oscillation (in milliseconds)
bool buzzerToneState = false;

/**
 * Initializes the buzzer pin parameters
 */
void setupBuzzer() {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
}

/**
 * Activates a loud local audio alert or oscillates a security siren 
 * cleanly using background millis timers without locking up the loop.
 */
void checkAlarmAudio() {
    // If the lock integrity scanner catches a state breach or active emergency lockdown
    if (currentSecurityStatus == BREACH) {
        if (millis() - lastBuzzerToggleTime >= buzzerSirenInterval) {
            buzzerToneState = !buzzerToneState; // Invert output state
            
            if (buzzerToneState) {
                // If using an active buzzer, this drives it HIGH. If passive, it outputs a tone frequency.
                digitalWrite(BUZZER_PIN, HIGH); 
            } else {
                digitalWrite(BUZZER_PIN, LOW);
            }
            lastBuzzerToggleTime = millis();
        }
    } 
    // Force complete silence if the system status returns to SECURE
    else {
        digitalWrite(BUZZER_PIN, LOW);
        buzzerToneState = false;
    }
}

/**
 * Utility Function: Fires a short, distinct "Beep" audio tone confirmation 
 * when a button is physically pressed or an action completes.
 */
void playChirpConfirmation() {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(40); // Short, acceptable safety delay used only during rare button-click events
    digitalWrite(BUZZER_PIN, LOW);
}
