/* =========================================================
   OLED DISPLAY CONTROL (SSD1306 128x64) (oled_display.ino)
========================================================= */

/**
 * Initializes the hardware wire interfaces and launches the SSD1306 allocation layout
 */
void setupDisplay() {
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
        Serial.println(F("SSD1306 allocation failed"));
        for(;;); // Freeze system initialization if display communication is lost
    }
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.display();
}

/**
 * Renders the primary terminal entry blank slots (* * - -) and active dial digit markers
 * 
 * @param password The currently entered text string pattern from keypad input registers
 * @param activeDigit The current numerical choice active on the input dial row
 */
void updatePasswordVisual(String password, int activeDigit) {
    display.clearDisplay();
    
    // Header Row Layout
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print(F("User: ")); 
    display.println(currentSelectedUser);
    display.drawLine(0, 10, 128, 10, WHITE);

    // Draw Password Entry Blank Slots
    display.setCursor(0, 24);
    display.setTextSize(2);
    for(int i = 0; i < 4; i++) {
        if(i < (int)password.length()) {
            display.print(F("* ")); 
        } else {
            display.print(F("- ")); 
        }
    }

    // Footer Row: Character Dial Selection Display
    display.setTextSize(1);
    display.setCursor(0, 44);
    display.print(F("char: [ "));
    display.print(activeDigit);
    display.print(F(" ]"));
  
    // =========================================================
    // ⏱️ DYNAMIC VISUAL COUNTDOWN PROGRESS BAR GENERATOR
    // =========================================================
    if (generatedOTP.length() == 4) {
        unsigned long timeElapsed = millis() - otpStartTime;
        
        if (timeElapsed < otpTimeout) {
            unsigned long timeRemaining = otpTimeout - timeElapsed;
            int secondsLeft = timeRemaining / 1000;
            
            // Map remaining time linearly to pixels across the 128-pixel wide screen interface
            int barWidth = map(timeRemaining, 0, otpTimeout, 0, 128);
            
            // Render the text timer numeric clock
            display.setCursor(84, 44);
            display.print(secondsLeft); 
            display.print(F("s"));
            
            // Draw the physical progress bar outlines and filling indicators
            display.drawRect(0, 56, 128, 6, WHITE);
            display.fillRect(2, 58, barWidth - 4, 2, WHITE);
        }
    }
    
    display.display();
}

/**
 * Static Utility Frame: Renders the Access Authorized configuration panel
 */
void showAccessGranted() {
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(15, 25);
    display.println(F("UNLOCKED"));
    display.display();
}

/**
 * Static Utility Frame: Renders the Access Rejected configuration panel
 */
void showAccessDenied() {
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(15, 25);
    display.println(F("DENIED!"));
    display.display();
}

/**
 * Public Front Panel Root Options Main Menu Menu Painter
 * 
 * @param index The active index cursor target selection tracking row item values
 */
void drawMainMenu(int index) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    
    // Fixed Layout Banner Title Header Rows
    display.setCursor(35, 0);
    display.println(F("MAIN MENU"));
    display.drawLine(0, 10, 128, 10, WHITE);

    // Menu Interactive Choice Lists
    display.setCursor(10, 18);
    display.print(index == 0 ? F("> ") : F("  "));
    display.println(F("Unlock Door"));
    
    display.setCursor(10, 30);
    display.print(index == 1 ? F("> ") : F("  "));
    display.println(F("Lock Door"));

    // Footer Status Panel Box Border Containers
    display.drawLine(0, 44, 128, 44, WHITE);
    
    // Status Data Content Outputs
    display.setCursor(4, 47);
    display.print(F("User: ")); 
    if (selectedUser == "None" || selectedUser == "") {
        display.println(F("Select Below"));
    } else {
        display.println(selectedUser);
    }
    
    display.setCursor(4, 56);
    display.print(F("State: ")); 
    display.println(doorStatus); 
    
    display.display();
}

/**
 * 🔍 DYNAMIC VERTICAL VIEWPORT SCROLL ENGINE LIST PAINTER
 * Renders precisely up to 4 scrolling entries on a 128x64 display grid canvas safely
 * 
 * @param index The active target selection row index tracked from menu configurations
 */
void drawUserSelect(int index) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    
    display.setCursor(30, 0);
    display.println(F("SELECT USER"));
    display.drawLine(0, 10, 128, 10, WHITE);

    // Combined size: dynamic array list slots + 1 administrative hidden bypass row item
    int totalItems = totalUsersCount + 1; 

    // Viewport Calculation Offsets
    int maxVisibleRows = 4; 
    int startRowIndex = 0;  

    if (index >= maxVisibleRows) {
        startRowIndex = index - maxVisibleRows + 1;
    }
    if (startRowIndex > totalItems - maxVisibleRows) {
        startRowIndex = totalItems - maxVisibleRows;
    }
    if (startRowIndex < 0) {
        startRowIndex = 0; // Filter clamping guard logic against negative index rows
    }

    // Dynamic Rendering Viewport Loop
    for (int row = 0; row < maxVisibleRows; row++) {
        int targetUserIndex = startRowIndex + row;
        
        if (targetUserIndex >= totalItems) break; // Break safely if records are completely exhausted

        int yPosition = 16 + (row * 12);
        display.setCursor(4, yPosition);

        if (index == targetUserIndex) {
            display.print(F("> "));
        } else {
            display.print(F("  "));
        }

        if (targetUserIndex == totalUsersCount) {
            display.println(F("ADMIN ACCESS")); 
        } else {
            display.println(currentUserNames[targetUserIndex]); 
        }
    }

    display.display();
}

/**
 * Visual text-centering text-bounds rendering utility function
 * 
 * @param msg The raw string array content payload to project onto center screen
 */
void drawMessage(String msg) {
    display.clearDisplay();
    display.setTextSize(2); 
    display.setTextColor(WHITE);
    
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(msg, 0, 0, &x1, &y1, &w, &h);
    display.setCursor((128 - (int)w) / 2, (64 - (int)h) / 2);
    
    display.println(msg);
    display.display();
}

/**
 * Option Verification Select Layout Panel Screen Painter
 * 
 * @param index The chosen active target toggle item score variables
 */
void drawUnlockMethodScreen(int index) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(5, 0);
    display.print(F("USER: ")); 
    display.println(currentSelectedUser);
    display.drawLine(0, 10, 128, 10, WHITE);

    display.setCursor(0, 20);
    display.println(F("SELECT UNLOCK METHOD"));

    display.setCursor(15, 35);
    display.print(index == 0 ? F("> ") : F("  "));
    display.println(F("MANUAL (PIN)"));

    display.setCursor(15, 47);
    display.print(index == 1 ? F("> ") : F("  "));
    display.println(F("OTP (SMS)"));

    display.display();
}

/**
 * Master Administrative Sub-Menu Actions List Screen Painter
 * 
 * @param index The active choice configuration target row index tracker
 */
void drawAdminMenu(int index) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(30, 0);
    display.println(F("ADMIN PANEL"));
    display.drawLine(0, 10, 128, 10, WHITE);

    display.setCursor(10, 20);
    display.print(index == 0 ? F("> ") : F("  "));
    display.println(F("Add New User"));

    display.setCursor(10, 32);
    display.print(index == 1 ? F("> ") : F("  "));
    display.println(F("Delete User"));

    display.setCursor(10, 44);
    display.print(index == 2 ? F("> ") : F("  "));
    display.println(F("Factory Reset"));

    display.setCursor(0, 56);
    display.setTextSize(1);
    display.println(F("ESC to Exit"));
    display.display();
}

/**
 * OTP Request Processing Message Confirmation Prompt Layout Screen Painter
 */
void drawOTPConfirm() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("OTP REQUEST"));
    display.drawLine(0, 10, 128, 10, WHITE);
    
    display.setCursor(0, 25);
    display.println(F("Network: OK"));
    display.setCursor(0, 40);
    display.println(F("Press ENTER to"));
    display.println(F("send code to Admin."));
    
    display.setCursor(0, 60);
    display.setTextSize(1);
    display.println(F("ESC to Cancel"));
    display.display();
}
