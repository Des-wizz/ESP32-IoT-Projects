/* =========================================================
   GSM & OTP MANAGER (SIM800L FULLY NON-BLOCKING MILLIS INTERFACE)
========================================================= */

// Global state variables for tracking text assembly safely
bool isReceivingSmsBody = false;

/**
 * Pushes raw AT command strings into the tracking circular ring array pipeline
 */
void queueGsmCommand(String cmd) {
    int nextTail = (gsmQueueTail + 1) % 10;
    if (nextTail != gsmQueueHead) {
        gsmCommandQueue[gsmQueueTail] = cmd;
        gsmQueueTail = nextTail;
    } else {
        logError("GSM Queue full. Dropping command: " + cmd);
    }
}

/**
 * Steps through the command queues asynchronously using non-blocking millis timers
 */
void processGsmQueue() {
    if (gsmQueueHead != gsmQueueTail) {
        if (millis() - lastGsmStepTime >= gsmStepInterval) {
            if (isReceivingSmsBody) return; // Freeze pipeline execution while streaming text lines

            String targetCmd = gsmCommandQueue[gsmQueueHead];
            Serial2.print(targetCmd);
            
            gsmQueueHead = (gsmQueueHead + 1) % 10;
            lastGsmStepTime = millis();
        }
    }
}

/**
 * Initializes hardware serial pipe pins to communicate with the SIM800L board module
 */
void setupGSM() {
    Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
    Serial2.setTimeout(10); 
    
    logMessage("GSM: Initializing Non-Blocking Serial Pipes...");
    
    queueGsmCommand("AT\r\n");
    queueGsmCommand("AT+CMGF=1\r\n"); // Put the module into Text Mode config
    queueGsmCommand("AT+CNMI=2,2,0,0,0\r\n"); // Stream incoming text directly out of Serial lines
}

/**
 * Compiles and queues structural SMS dispatch arrays cleanly to your target layout numbers
 */
void sendSMS(String number, String message) {
    logMessage("GSM: Queueing text dispatch sequence to " + number);
    queueGsmCommand("AT+CMGF=1\r\n");
    queueGsmCommand("AT+CMGS=\"" + number + "\"\r\n");
    queueGsmCommand(message);
    
    String ctrlZ = "";
    ctrlZ += (char)26; // Append Ctrl+Z command line byte marker to execute SMS send
    queueGsmCommand(ctrlZ);
}

/**
 * Utilities Engine: Generates temporary token structures and texts them back to Admin lines
 */
void generateAndSendOTP() {
    int randomNum = random(1000, 9999);
    generatedOTP = String(randomNum);
    
    String msg = "Smart Lock OTP: " + generatedOTP + " for User: " + currentSelectedUser;
    sendSMS(adminPhone, msg); 
    
    otpStartTime = millis(); 
    logMessage("OTP Generated: " + generatedOTP);
}

/**
 * Polls communication strength and active network statuses using safe background cycles
 */
bool isNetworkReady() {
    if (isReceivingSmsBody) return true;

    static unsigned long lastNetworkPollTime = 0;
    const unsigned long networkPollInterval = 7000; 
    static bool dynamicRegState = true; 

    if (millis() - lastNetworkPollTime >= networkPollInterval) {
        queueGsmCommand("AT+CSQ\r\n");  // Pull Signal Strength scorecard parameters
        queueGsmCommand("AT+CREG?\r\n"); // Check Network Registration status loops
        lastNetworkPollTime = millis();
    }
    return dynamicRegState;
}

/**
 * Background loop listener runner monitoring the UART hardware buffer row entries
 */
void checkIncomingSMS() {
    processGsmQueue();

    if (Serial2.available() > 0) {
        String line = Serial2.readStringUntil('\n');
        line.trim();
        
        if (line.length() > 0) {
            parseSMS(line);
        }
    }
}

/**
 * Evaluates streaming buffer lines to process remote admin instructions
 */
void parseSMS(String smsData) {
    if (smsData == "AT+CSQ" || smsData == "AT+CREG?") return;

    Serial.print("[STREAM PARSER] Live Byte Row: "); Serial.println(smsData);

    if (smsData.indexOf("+CSQ:") != -1) {
        int csqIndex = smsData.indexOf("+CSQ:");
        String csqVal = smsData.substring(csqIndex + 5, smsData.indexOf(",", csqIndex));
        csqVal.trim();
        Serial.print(" -> Live Signal Quality Score: ["); Serial.print(csqVal.toInt()); Serial.println("/31]");
        return;
    }

    if (smsData.indexOf("+CREG:") != -1) {
        return;
    }

    // STEP 1: DETECT SMS HEADER HOOK
    if (smsData.indexOf("+CMT:") != -1) {
        logMessage("GSM: New SMS message header detected!");
        
        if (smsData.indexOf(adminPhone) != -1) {
            logMessage("GSM: Sender verified successfully as Admin: " + adminPhone);
            isReceivingSmsBody = true; 
        } else {
            logError("GSM: SECURITY REJECTION! Sender mismatch.");
        }
        return;
    }

    // STEP 2: PROCESS THE SMS BODY PAYLOAD
    if (isReceivingSmsBody) {
        isReceivingSmsBody = false; 
        
        String cleanMessage = smsData;
        cleanMessage.trim();
        
        String upperMessage = cleanMessage;
        upperMessage.toUpperCase();

        Serial.print("[ACKNOWLEDGE] Evaluating text payload body: [");
        Serial.print(cleanMessage);
        Serial.println("]");

        // COMMAND 1: AUTOMATIC TRANSITION TO ADMIN MENU
        if (upperMessage == "MENUE") {
            Serial.println(" -> SUCCESS: 'MENUE' MATCH FOUND!");
            logMessage("GSM: Automatic transition authorized! Shifting state to Admin Menu.");
            
            drawMessageTimed("ADMIN SMS\nACCEPTED", ST_ADMIN_MENU);
            
            currentState = ST_ADMIN_MENU;
            menuIndex = 0;          
            generatedOTP = "";      
            inputPassword = "";     
            currentDigit = 0;       
        } 
        
        // COMMAND 2: FETCH CLEAN REGISTERED USER LIST TEXT
        else if (upperMessage == "DELETE") {
            Serial.println(" -> SUCCESS: 'DELETE' DATABASE INQUIRY KEYWORD FOUND!");
            logMessage("GSM Remote: Generating user database summary text...");
            
            drawMessageTimed("SENDING\nUSER LIST");

            String databaseList = "SMART LOCK USER LIST:\n";
            databaseList += "Total Registered: " + String(totalUsersCount) + "/10\n";
            databaseList += "----------------------\n";
            
            if (totalUsersCount == 0) {
                databaseList += "(No active users found)\n";
            } else {
                for (int i = 0; i < totalUsersCount; i++) {
                    databaseList += String(i + 1) + ". " + currentUserNames[i] + "\n";
                }
            }
            databaseList += "----------------------\n";
            databaseList += "To delete a user, reply typing: DELETE:Name";

            sendSMS(adminPhone, databaseList);
            logMessage("GSM Remote: User database text sent back to Admin.");
        }

        // COMMAND 3: TARGETED USER REJECTION/DELETION PROCESSOR (Format: DELETE:Name)
        else if (upperMessage.indexOf("DELETE:") != -1) {
            Serial.println(" -> SUCCESS: 'DELETE:NAME' EXPLICIT MODIFIER DETECTED!");
            
            int colonIndex = cleanMessage.indexOf(":");
            String targetName = cleanMessage.substring(colonIndex + 1);
            targetName.trim();
            
            bool userFound = false;
            
            for (int i = 0; i < totalUsersCount; i++) {
                if (currentUserNames[i].equalsIgnoreCase(targetName)) {
                    logMessage("GSM Remote: Verified deletion match for user: " + currentUserNames[i]);
                    
                    for (int j = i; j < totalUsersCount - 1; j++) {
                        currentUserNames[j] = currentUserNames[j + 1];
                        currentUserPasswords[j] = currentUserPasswords[j + 1];
                    }
                    totalUsersCount--;
                    saveUserDatabase(); 
                    userFound = true;
                    break;
                }
            }
            
            if (userFound) {
                drawMessageTimed("USER DELETED\nVIA SMS");
                sendSMS(adminPhone, "SUCCESS: User '" + targetName + "' has been cleanly wiped from the database.");
            } else {
                logError("GSM Remote: Name lookup target rejected.");
                sendSMS(adminPhone, "ERROR: Target failure. The user name '" + targetName + "' does not exist in the database list.");
            }
        } 

        // COMMAND 4: REMOTE USER ENROLLMENT ENGINE (Format: ADD:Name:PIN)
        else if (upperMessage.indexOf("ADD") != -1) {
            int firstColon = cleanMessage.indexOf(":");
            
            if (firstColon == -1) {
                Serial.println(" -> FAILED: 'ADD' keyword found but no parameters provided.");
                drawMessageTimed("ADD ERROR\nNO INFO");
                sendSMS(adminPhone, "HELP: To add a new user remotely, reply using this exact layout format:\n\nADD:Name:PIN\n\nExample: ADD:Wisdom:4821");
                return;
            }
            
            int secondColon = cleanMessage.indexOf(":", firstColon + 1);
            
            if (secondColon == -1) {
                Serial.println(" -> FAILED: Missing secondary delimiter separation block.");
                drawMessageTimed("ADD ERROR\nNO PIN");
                sendSMS(adminPhone, "ERROR: Missing PIN value entry.\nFormat must be: ADD:Name:PIN\nExample: ADD:Wisdom:4821");
                return;
            }
            
            String targetName = cleanMessage.substring(firstColon + 1, secondColon);
            String targetPin = cleanMessage.substring(secondColon + 1);
            
            targetName.trim();
            targetPin.trim();
            
            if (targetPin.length() != 4) {
                Serial.println(" -> FAILED: Input passcode length boundary rule exception.");
                drawMessageTimed("PIN ERROR\nMUST BE 4 DIGITS");
                sendSMS(adminPhone, "ERROR: Registration rejected. The assigned PIN must be exactly 4 digits long.");
                return;
            }
            
            if (totalUsersCount < 10) {
                currentUserNames[totalUsersCount] = targetName;
                currentUserPasswords[totalUsersCount] = targetPin;
                totalUsersCount++;
                saveUserDatabase();
                logMessage("GSM Remote: Successfully enrolled user: " + targetName + " with custom PIN: " + targetPin);
                drawMessageTimed("NEW USER\nADDED VIA SMS");
                String successMsg = "SUCCESS: Custom remote registration complete.\n";
                successMsg += "User Name: " + targetName + "\n";
                successMsg += "Assigned PIN: [" + targetPin + "]\n";
                successMsg += "Account Slot: " + String(totalUsersCount) + "/10";
                sendSMS(adminPhone, successMsg);
            } else {
                logError("GSM Remote: Enrollment failed. Storage slots maxed out.");
                drawMessageTimed("STORAGE FULL\nADD FAILED");
                sendSMS(adminPhone, "ERROR: Enrollment failed. The system database memory has reached its limit (10/10 users).");
            }
        } 

               // COMMAND 5: REINFORCEMENT LOCKDOWN CLEAR OVERRIDE (Format: RESET)
        else if (upperMessage == "RESET") {
            Serial.println(" -> SUCCESS: EMERGENCY REINFORCEMENT OVERRIDE DEPLOYED!");
            if (isEmergencyLocked) {
                isEmergencyLocked = false;
                currentSecurityStatus = SECURE;
                alarmSmsSent = false;
                // Physical hardware retraction: Disengage auxiliary deadbolt pin
                digitalWrite(EMERGENCY_RELAY_PIN, LOW);
                logMessage("GSM Overrule: Auxiliary deadbolt retracted by verified Admin command.");
                drawMessageTimed("REINFORCE\nRETRACTED", ST_MAIN_MENU);
                sendSMS(adminPhone, "SUCCESS: Reinforcement deadbolt pin (GPIO 5) disengaged. System control is restored.");
            } else {
                sendSMS(adminPhone, "NOTICE: Backup deadbolt is not currently active.");
            }
        }
    }
}