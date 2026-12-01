/* =========================================================
   BUTTON HANDLER (INTEGRATED WITH DEBOUNCE LOGIC)
========================================================= */

// Debounce Tracking Layout Variables
unsigned long lastButtonTime = 0;
const int debounceInterval = 250; 

/**
 * Utility Function: Applies a stable time window delta check to discard mechanical click bouncing
 */
bool canPress() {
    if (millis() - lastButtonTime >= debounceInterval) {
        lastButtonTime = millis();
        return true;
    }
    return false;
}

/**
 * Configures the digital console pins as pull-up inputs to handle active-low button clicks
 */
void setupButtons() {
    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);
    pinMode(BTN_ENTER, INPUT_PULLUP);
    pinMode(BTN_ESC, INPUT_PULLUP);
}

/**
 * Core Keypad Evaluation Scanner Engine: Routed by active system states
 */
void checkButtons() {
    // =========================================================
    // 🛡️ SECURITY FIREWALL OVERRIDE: EMERGENCY LOCKDOWN ACTIVE
    // =========================================================
    if (isEmergencyLocked) {
        if ((digitalRead(BTN_UP) == LOW || digitalRead(BTN_DOWN) == LOW || 
             digitalRead(BTN_ENTER) == LOW || digitalRead(BTN_ESC) == LOW) && canPress()) {
             drawMessageTimed("LOCKED DOWN\nAUX ACTIVE");
             playChirpConfirmation();
        }
        return; // Terminate execution block completely; skips all standard keypad option routing
    }

    // 1. WELCOME SCREEN
    if (currentState == ST_ADMIN_SETUP_WELCOME) {
        if (digitalRead(BTN_ENTER) == LOW && canPress()) {
            currentState = ST_ADMIN_SETUP_PASS; // Shift directly to Step 1/3 (PIN Entry)
            logMessage("Wizard initialized. Shifting to step 1/3 (PIN Entry).");
        }
    }

    // 2. WIZARD STEP 1/3: PIN DEFINITION
    else if (currentState == ST_ADMIN_SETUP_PASS) {
        if (digitalRead(BTN_UP) == LOW && canPress()) { currentDigit = (currentDigit + 1 > 9) ? 0 : currentDigit + 1; }
        if (digitalRead(BTN_DOWN) == LOW && canPress()) { currentDigit = (currentDigit - 1 < 0) ? 9 : currentDigit - 1; }
        if (digitalRead(BTN_ENTER) == LOW && canPress()) {
            inputPassword += String(currentDigit); currentDigit = 0;
            if (inputPassword.length() >= 4) {
                adminPassword = inputPassword; inputPassword = ""; charIndex = 0;
                currentState = ST_ADMIN_SETUP_NAME; // Move forward to Name Entry
                logMessage("PIN verified. Progressing to Name creation.");
            }
        }
    }

    // 3. WIZARD STEP 2/3: ALPHANUMERIC NAME SCROLL
    else if (currentState == ST_ADMIN_SETUP_NAME) {
        if (digitalRead(BTN_UP) == LOW && canPress()) { charIndex++; if (charIndex >= charset.length()) charIndex = 0; }
        if (digitalRead(BTN_DOWN) == LOW && canPress()) { charIndex--; if (charIndex < 0) charIndex = charset.length() - 1; }
        if (digitalRead(BTN_ENTER) == LOW && canPress()) { adminName += charset[charIndex]; }
        if (digitalRead(BTN_ESC) == LOW && canPress()) {
            if (adminName.length() > 0) { 
                currentState = ST_ADMIN_SETUP_PHONE; 
                adminPhone = ""; 
                charIndex = 0; 
                logMessage("Name set. Shifting to final step 3/3.");
            }
        }
    }

    // 4. WIZARD STEP 3/3: PHONE SUBMISSION (Final Finish Line)
    else if (currentState == ST_ADMIN_SETUP_PHONE) {
        if (digitalRead(BTN_UP) == LOW && canPress()) { charIndex++; if (charIndex >= charset.length()) charIndex = 0; }
        if (digitalRead(BTN_DOWN) == LOW && canPress()) { charIndex--; if (charIndex < 0) charIndex = charset.length() - 1; }
        if (digitalRead(BTN_ENTER) == LOW && canPress()) { adminPhone += charset[charIndex]; }
        if (digitalRead(BTN_ESC) == LOW && canPress()) {
            if (adminPhone.length() >= 7) {
                logMessage("Phone setup complete. Writing settings to non-volatile flash memory...");
                isAdminRegistered = true; 
                saveAdminToStorage(); 
                drawMessage("SETUP COMPLETE");
                delay(2000); 
                currentState = ST_MAIN_MENU;
                menuIndex = 0;
            }
        }
    }

    // 5. INTERNAL MANAGEMENT INTERFACE PANEL
    else if (currentState == ST_ADMIN_MENU) {
        if (digitalRead(BTN_UP) == LOW && canPress()) { menuIndex = (menuIndex <= 0) ? 2 : menuIndex - 1; }
        if (digitalRead(BTN_DOWN) == LOW && canPress()) { menuIndex = (menuIndex >= 2) ? 0 : menuIndex + 1; }
        if (digitalRead(BTN_ENTER) == LOW && canPress()) { handleAdminSelection(); }
        if (digitalRead(BTN_ESC) == LOW && canPress()) { currentState = ST_MAIN_MENU; menuIndex = 0; }
    }

    // 6. PUBLIC PASSWORD/OTP CONSOLE ACCESS
    else if (currentState == ST_PASSWORD_ENTRY) {
        if (digitalRead(BTN_UP) == LOW && canPress()) { currentDigit = (currentDigit + 1 > 9) ? 0 : currentDigit + 1; }
        if (digitalRead(BTN_DOWN) == LOW && canPress()) { currentDigit = (currentDigit - 1 < 0) ? 9 : currentDigit - 1; }
        if (digitalRead(BTN_ENTER) == LOW && canPress()) {
            inputPassword += String(currentDigit); currentDigit = 0;
            if (inputPassword.length() >= 4) handleEnter();
        }
        if (digitalRead(BTN_ESC) == LOW && canPress()) {
            if (inputPassword.length() > 0) inputPassword.remove(inputPassword.length() - 1);
            else { currentState = ST_MAIN_MENU; generatedOTP = ""; }
        }
    }

    // 7. GSM OTP TRANSMISSION SYSTEM PROMPT
    else if (currentState == ST_OTP_CONFIRM) {
        if (digitalRead(BTN_ENTER) == LOW && canPress()) {
            drawMessage("SENDING...");
            generateAndSendOTP();
            inputPassword = ""; currentDigit = 0;
            currentState = ST_PASSWORD_ENTRY; 
        }
        if (digitalRead(BTN_ESC) == LOW && canPress()) { currentState = ST_MAIN_MENU; }
    }

    // 8. PUBLIC PANEL NAVIGATION TRACKER (Fixed Freeze Loop)
    else if (currentState == ST_MAIN_MENU || currentState == ST_SELECT_USER || currentState == ST_SELECT_UNLOCK_METHOD) {
        int maxItems = (currentState == ST_MAIN_MENU) ? 2 : (currentState == ST_SELECT_USER) ? (totalUsersCount + 1) : 2;

        if (digitalRead(BTN_UP) == LOW && canPress()) {
            if (currentState == ST_SELECT_UNLOCK_METHOD) unlockMethodIndex = !unlockMethodIndex;
            else menuIndex = (menuIndex <= 0) ? maxItems - 1 : menuIndex - 1;
        }
        if (digitalRead(BTN_DOWN) == LOW && canPress()) {
            if (currentState == ST_SELECT_UNLOCK_METHOD) unlockMethodIndex = !unlockMethodIndex;
            else menuIndex = (menuIndex >= maxItems - 1) ? 0 : menuIndex + 1;
        }
        if (digitalRead(BTN_ENTER) == LOW && canPress()) {
            handleMenuSelection(); 
        }
    }

    // 9. NEW USER NAME CAPTURE
    else if (currentState == ST_ADD_USER_NAME) {
        if (digitalRead(BTN_UP) == LOW && canPress()) { charIndex++; if (charIndex >= charset.length()) charIndex = 0; }
        if (digitalRead(BTN_DOWN) == LOW && canPress()) { charIndex--; if (charIndex < 0) charIndex = charset.length() - 1; }
        if (digitalRead(BTN_ENTER) == LOW && canPress()) { newUserName += charset[charIndex]; }
        if (digitalRead(BTN_ESC) == LOW && canPress()) {
            if (newUserName.length() > 0) { currentState = ST_ADD_USER_PASS; newUserPass = ""; currentDigit = 0; }
            else { currentState = ST_ADMIN_MENU; }
        }
    }

    // 10. NEW USER PIN CAPTURE
    else if (currentState == ST_ADD_USER_PASS) {
        if (digitalRead(BTN_UP) == LOW && canPress()) { currentDigit = (currentDigit + 1 > 9) ? 0 : currentDigit + 1; }
        if (digitalRead(BTN_DOWN) == LOW && canPress()) { currentDigit = (currentDigit - 1 < 0) ? 9 : currentDigit - 1; }
        if (digitalRead(BTN_ENTER) == LOW && canPress()) {
            newUserPass += String(currentDigit); currentDigit = 0;
            if (newUserPass.length() >= 4) {
                if (totalUsersCount < 10) {
                    currentUserNames[totalUsersCount] = newUserName;
                    currentUserPasswords[totalUsersCount] = newUserPass;
                    totalUsersCount++;
                    saveUserDatabase(); 
                    drawMessage("USER SAVED!");
                    delay(1500);
                    currentState = ST_ADMIN_MENU;
                } else {
                    drawMessage("LIST FULL!");
                    delay(1500);
                    currentState = ST_ADMIN_MENU;
                }
            }
        }
    }

    // 11. RECOVERY/DELETE MODULE LOGIC (COMPLETED BLOCK WITH BRACES)
    else if (currentState == ST_DELETE_USER) {
        if (digitalRead(BTN_UP) == LOW && canPress()) { menuIndex = (menuIndex <= 0) ? totalUsersCount - 1 : menuIndex - 1; }
        if (digitalRead(BTN_DOWN) == LOW && canPress()) { menuIndex = (menuIndex >= totalUsersCount - 1) ? 0 : menuIndex + 1; }
        if (digitalRead(BTN_ENTER) == LOW && canPress()) {
            if (totalUsersCount > 0) {
                logMessage("Deleting user index targets: " + currentUserNames[menuIndex]);
                // Shift database items down to fill the vacancy cleanly
                for (int i = menuIndex; i < totalUsersCount - 1; i++) {
                    currentUserNames[i] = currentUserNames[i + 1];
                    currentUserPasswords[i] = currentUserPasswords[i + 1];
                }
                totalUsersCount--;
                saveUserDatabase();
                drawMessage("USER DELETED");
                delay(1500);
            }
            currentState = ST_ADMIN_MENU;
            menuIndex = 0;
        }
        if (digitalRead(BTN_ESC) == LOW && canPress()) {
            currentState = ST_ADMIN_MENU;
            menuIndex = 0;
        }
    }
}

/* =========================================================
   SMARTER ACCESS VERIFICATION ENGINE 
   (WITH AUTOMATED SMS LOGGING NOTIFICATIONS)
   Runs authentication evaluations for submitted passwords 
   and temporary OTP payloads
   ========================================================= */

void handleEnter() {
    bool accessGranted = false;
    String logText = "";

    // Check session context parameters
    String selectedUserName = "";
    if (selectedUserIndex == totalUsersCount) {
        selectedUserName = "ADMIN";
    } else if (selectedUserIndex < totalUsersCount) {
        selectedUserName = currentUserNames[selectedUserIndex];
    }

    bool otpIsActiveForThisUser = (generatedOTP.length() == 4 && 
                                 (millis() - otpStartTime <= otpTimeout) && 
                                 currentSelectedUser.equalsIgnoreCase(selectedUserName));

    // 1. TWO-FACTOR OTP MODE EVALUATION
    if (otpIsActiveForThisUser) {
        if (inputPassword == generatedOTP) {
            accessGranted = true;
            selectedUser = currentSelectedUser;
            logText = "OTP Passcode successfully validated via keypad console!";
        } else {
            logError("OTP MODE LOCKED: Access attempt rejected. System is strictly awaiting your OTP token verification.");
        }
    } 
    // 2. STANDARD PERMANENT REGISTERED PIN PROFILES EVALUATION
    else {
        if (selectedUserIndex == totalUsersCount) {
            if (inputPassword == adminPassword) {
                logMessage("Admin account validated successfully via keypad PIN entry.");
                inputPassword = "";
                currentDigit = 0;
                selectedUser = adminName;
                
                // Dispatch text confirmation that the Admin physically triggered access
                sendSMS(adminPhone, "ALERT: Admin account '" + adminName + "' has physically unlocked the door via PIN code entry.");
                
                currentState = ST_ADMIN_MENU;
                menuIndex = 0;
                return;
            }
        }
        
        if (selectedUserIndex < totalUsersCount) {
            if (inputPassword == currentUserPasswords[selectedUserIndex]) {
                accessGranted = true;
                selectedUser = currentUserNames[selectedUserIndex];
                logText = "User permanent PIN verified via database matching profiles.";
            }
        }
    }

    // 3. HARDWARE CONTROL DISPATCH ENGINE
    if (accessGranted) {
        logMessage(logText + " Granting access for user session: " + selectedUser);

        // Dispatch access tracking text to administrator node
        String notificationText = "ALERT: Smart lock opened!\n";
        notificationText += "User Name: " + selectedUser + "\n";
        if (otpIsActiveForThisUser) {
            notificationText += "Method: Two-Factor (OTP Code)";
        } else {
            notificationText += "Method: Local Keypad (PIN)";
        }
        sendSMS(adminPhone, notificationText);

        // Wipe sensitive credentials from active runtime memory
        inputPassword = "";
        currentDigit = 0;
        generatedOTP = "";

        // Actuate the physical primary lock relay driving GPIO 2
        unlockDoor();
        currentState = ST_UNLOCKED;
        messageStartTime = millis();
        messageActive = true;
    } else {
        logError("ACCESS DENIED: Credential token mismatch submitted on terminal panel.");
        inputPassword = "";
        currentDigit = 0;
        drawMessageTimed("WRONG PIN");
    }
}
