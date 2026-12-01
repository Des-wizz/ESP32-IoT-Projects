/* =========================================================
   ACTUATOR & INTEGRITY SCANNERS (relay_control.ino)
========================================================= */

/**
 * Initializes physical pin layout structures for primary and auxiliary outputs
 */
void setupRelay() {
    // Primary day-to-day latch solenoid driver
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);
    
    // Auxiliary heavy-duty reinforcement deadbolt backup lock
    pinMode(EMERGENCY_RELAY_PIN, OUTPUT);
    digitalWrite(EMERGENCY_RELAY_PIN, LOW); // Retracted by default at system boot
    
    // Safety loop monitoring line input config (Redirected to Analog Pin 32)
    pinMode(LOCK_FEEDBACK_PIN, INPUT_PULLDOWN); 
}

/**
 * Actuates the main solenoid latch relay cleanly for your standard 3-second cycle
 */
void unlockDoor() {
    logMessage("RELAY: HIGH (Commanded Unlock)");
    digitalWrite(RELAY_PIN, HIGH);
    relayStartTime = millis();
    relayActive = true;
    doorStatus = "OPEN";

    // Mark transition phase to give mechanical parts settling space
    isLockInTransition = true;
    lockTransitionStartTime = millis();
}

/**
 * Monitors the non-blocking background runtime ticker to close the main latch relay
 */
void checkRelayTimer() {
    if (relayActive && (millis() - relayStartTime >= relayDuration)) {
        logMessage("RELAY: LOW (Commanded Lock)");
        digitalWrite(RELAY_PIN, LOW);
        relayActive = false;
        doorStatus = "LOCKED";

        // Mark mechanical reset transition window
        isLockInTransition = true;
        lockTransitionStartTime = millis();
    }
}

/**
 * ASYNCHRONOUS SECURITY INTEGRITY SCANNER (ANALOG DUAL-RELAY WITH SYSTEM LOCKDOWN)
 * Continually samples your constant-HIGH loop line on GPIO 32. If the voltage drops
 * below the 1.0V threshold, it deploys a secondary heavy deadbolt on GPIO 5 instantly.
 */
void verifyLockIntegrity() {
    // 1. Read safety loop wire potential via the ADC1 processing core
    int analogReading = analogRead(LOCK_FEEDBACK_PIN);
    
    // Calibrate raw reading window: if greater than 1.0V (~1000 raw counts), it's SECURE
    int currentRawReading = (analogReading > 1000) ? HIGH : LOW;

    // 2. Process software debounce stabilization parameters
    if (currentRawReading != lastSettledFeedbackState) {
        if (lastFeedbackStableTime == 0) {
            lastFeedbackStableTime = millis();
        }
        
        if (millis() - lastFeedbackStableTime >= safetyLoopDebounceDelay) {
            lastSettledFeedbackState = currentRawReading;
            lastFeedbackStableTime = 0; 
        } else {
            return; // Ignore raw floating noise rows outside Delay windows
        }
    } else {
        lastFeedbackStableTime = 0; 
    }

    // 3. EVALUATION REACTION CRITERIA: Process confirmed settled states
    if (lastSettledFeedbackState == LOW) {
        if (currentSecurityStatus == SECURE) {
            currentSecurityStatus = BREACH;
            logError("CRITICAL HARDWARE TAMPER: Safety line dropped! Launching emergency backup deadbolt.");
            
            // EMERGENCY REINFORCEMENT HARDWARE TRIP LINE
            isEmergencyLocked = true;
            digitalWrite(EMERGENCY_RELAY_PIN, HIGH); // Shoot the secondary physical lock home!
            
            // Kill primary latch driver state channels concurrently for maximum defense integration
            digitalWrite(RELAY_PIN, LOW);
            relayActive = false;
            doorStatus = "LOCKED";
        }

        // 4. DISPATCH LOCKDOWN COMMUNICATIONS BLOCK (Single Instance Guard Latch)
        if (!alarmSmsSent) {
            alarmSmsSent = true;
            
            String alertPayload = "🚨 CRITICAL BREACH: REINFORCEMENT LOCK DETECTED!\n";
            alertPayload += "System Node: Smart Lock 01\n";
            alertPayload += "Safety Loop Line: BROKEN (" + String(analogReading) + ")\n\n";
            alertPayload += "NOTICE: Auxiliary heavy deadbolt pin (GPIO 5) has fired. Main console is frozen.\n\n";
            alertPayload += "To retract the emergency deadbolt and clear lockdown, reply typing exactly: RESET";
            
            sendSMS(adminPhone, alertPayload);
        }
    } 
    
    // 5. RESTORATION ENGINE: Reset rules can ONLY clear if isEmergencyLocked is overriden by SMS RESET
    else {
        if (currentSecurityStatus == BREACH && !isEmergencyLocked) {
            currentSecurityStatus = SECURE;
            alarmSmsSent = false; 
            logMessage("SECURITY RESTORED: Constant-HIGH safety loop wire reconnected cleanly.");
        }
    }
}
