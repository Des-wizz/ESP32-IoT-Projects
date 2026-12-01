/* =========================================================
   MENU SYSTEM & STATE DISPLAY ROUTER (menu_system.ino)
========================================================= */

// Global tracking variable to hold the targeted post-message destination state
SystemState postMessageTargetState = ST_MAIN_MENU;

/**
 * Shifts the UI into a timed message layout state and records the post-message recovery path
 * 
 * @param msg The string payload block to paint on the display layout
 * @param nextState The destination enum state to jump to after the tracking timer elapses
 */
void drawMessageTimed(String msg, SystemState nextState) {
    drawMessage(msg);      
    messageStartTime = millis();
    messageActive = true;
    postMessageTargetState = nextState; // Lock down our exact recovery track destination
    currentState = ST_LOCKED_MSG; 
}

/**
 * Overloaded visual placeholder function to maintain clean structural compatibility with older files
 * 
 * @param msg The string payload block to paint on the display layout
 */
void drawMessageTimed(String msg) {
    drawMessageTimed(msg, ST_MAIN_MENU);
}

/**
 * Non-blocking timer monitor that automatically reverts the screen state when a message duration expires
 */
void checkMessageTimer() {
    if (messageActive && (millis() - messageStartTime >= messageDuration)) {
        messageActive = false;
        currentState = postMessageTargetState; // Cleanly revert to the pre-programmed target state
    }
}

/**
 * State Router Matrix: Routes global state enums to their respective visual drawing modules
 */
void updateSystem() {
    switch (currentState) {
        case ST_ADMIN_SETUP_WELCOME:  drawAdminSetupWelcome(); break;
        case ST_ADMIN_SETUP_PASS:     drawAdminCreatePass(inputPassword, currentDigit); break;
        case ST_ADMIN_SETUP_NAME:     drawAdminEnterName(adminName, charset[charIndex]); break;
        case ST_ADMIN_SETUP_PHONE:    drawAdminEnterPhone(adminPhone, charset[charIndex]); break;

        case ST_MAIN_MENU:            drawMainMenu(menuIndex); break;
        case ST_SELECT_USER:          drawUserSelect(menuIndex); break;
        case ST_SELECT_UNLOCK_METHOD: drawUnlockMethodScreen(unlockMethodIndex); break;
        case ST_PASSWORD_ENTRY:       updatePasswordVisual(inputPassword, currentDigit); break;
        case ST_OTP_CONFIRM:          drawOTPConfirm(); break;
        
        case ST_ADMIN_MENU:           drawAdminMenu(menuIndex); break;
        case ST_ADD_USER_NAME:        drawAddUserName(newUserName, charset[charIndex]); break;
        case ST_ADD_USER_PASS:        drawAddUserPass(newUserPass, currentDigit); break;
        case ST_DELETE_USER:          drawUserSelect(menuIndex); break; 
            
        case ST_UNLOCKED:             drawMessage("ACCESS GRANTED"); break;
        case ST_LOCKED_MSG:           // Handled dynamically by the message text bounds renderer context
                                      break; 
    }
}

/**
 * Standard Operation Selection Parser: Handles actions triggered via the main public display track
 */
void handleMenuSelection() {
    if (currentState == ST_MAIN_MENU) {
        if (menuIndex == 0) { 
            currentState = ST_SELECT_USER;
            menuIndex = 0; 
        } else { 
            drawMessageTimed("DOOR LOCKED");
            logMessage("Manual Lock Triggered");
        }
    } 
    else if (currentState == ST_SELECT_USER) {
        selectedUserIndex = menuIndex;
        if (selectedUserIndex <= totalUsersCount) { // Inbound check including the hidden terminal admin index slot
            if (selectedUserIndex == totalUsersCount) {
                currentSelectedUser = "ADMIN";
            } else {
                currentSelectedUser = currentUserNames[selectedUserIndex];
            }
            unlockMethodIndex = 0; 
            currentState = ST_SELECT_UNLOCK_METHOD;
        }
    }
    else if (currentState == ST_SELECT_UNLOCK_METHOD) {
        if (unlockMethodIndex == 1) { 
            if (isNetworkReady()) {
                currentState = ST_OTP_CONFIRM; 
                logMessage("Network OK. Moving to OTP Confirm screen.");
            } else {
                drawMessageTimed("NETWORK ERROR\nNO SIGNAL"); 
                logError("GSM connection validation failure.");
            }
        } 
        else { 
            inputPassword = "";
            currentDigit = 0;
            currentState = ST_PASSWORD_ENTRY;
        }
    }
}

/**
 * Management Panel Action Selection Parser: Handles administrative configurations selected by the user
 */
void handleAdminSelection() {
    if (menuIndex == 0) { 
        logMessage("Admin: Starting Add User Flow");
        newUserName = "";      
        charIndex = 0;         
        currentState = ST_ADD_USER_NAME;
    } 
    else if (menuIndex == 1) { 
        if (totalUsersCount > 0) {
            logMessage("Admin: Starting Delete User Flow");
            menuIndex = 0;         
            currentState = ST_DELETE_USER;
        } else {
            drawMessageTimed("NO USERS\nTO DELETE");
        }
    }
    else if (menuIndex == 2) { 
        logMessage("FACTORY RESET INITIATED");
        resetSystem(); 
        drawMessage("SYSTEM WIPED\nREBOOTING...");
        delay(2000);
        ESP.restart(); // Issue clear hardware restart order to finalize flash re-initialization
    }
}
