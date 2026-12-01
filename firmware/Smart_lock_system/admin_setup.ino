/* =========================================================
   ADMIN SETUP WIZARD INTERFACE (admin_setup.ino)
========================================================= */

/**
 * Renders the introductory onboarding splash screen
 * Displays welcoming metadata and waits for an explicit ENTER command
 */
void drawAdminSetupWelcome() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    
    // Header Panel
    display.setCursor(15, 5);
    display.println(F("SMART LOCK SYSTEM"));
    display.drawLine(0, 15, 128, 15, WHITE);
    
    // Interactive Prompt Guidance
    display.setCursor(18, 30);
    display.println(F("FIRST TIME SETUP"));
    display.setCursor(30, 50);
    display.println(F("PRESS ENTER"));
    
    display.display();
}

/**
 * Wizard Step 1/3: Renders the Admin PIN creation matrix
 * Includes hidden masking slots (* * - -) and active dial digit markers
 * 
 * @param pass The currently assembled password string segment
 * @param digit The current numerical option active on the screen dial row
 */
void drawAdminCreatePass(String pass, int digit) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    
    // Onboarding Breadcrumb Tracker
    display.setCursor(0, 0);
    display.println(F("STEP 1/3")); 
    display.drawLine(0, 10, 128, 10, WHITE);
    
    // Input Instruction Prompt
    display.setCursor(0, 20);
    display.println(F("CREATE ADMIN PIN:"));
    
    // Draw Keypad Numeric Slots Loop
    display.setCursor(20, 35);
    display.setTextSize(2);
    for(int i = 0; i < 4; i++) {
        if(i < (int)pass.length()) {
            display.print(F("* "));
        } else {
            display.print(F("- "));
        }
    }
    
    // Footer Dial Character Tracker Display Row
    display.setTextSize(1);
    display.setCursor(40, 55);
    display.print(F("[ ")); 
    display.print(digit); 
    display.print(F(" ]"));
    
    display.display();
}

/**
 * Wizard Step 2/3: Renders the alphanumeric master name scroll screen
 * Allows step-by-step alphanumeric string assembly using UP/DOWN button steps
 * 
 * @param name The currently registered master name payload string
 * @param activeChar The live rolling letter choice under evaluation
 */
void drawAdminEnterName(String name, char activeChar) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    
    // Onboarding Breadcrumb Tracker
    display.setCursor(0, 0);
    display.print(F("STEP 2/3")); 
    display.drawLine(0, 10, 128, 10, WHITE);
    
    // Input Instruction Prompt
    display.setCursor(0, 20);
    display.println(F("ENTER ADMIN NAME:"));
    
    // Text String Assembly Visualization Panel
    display.setCursor(0, 35);
    display.setTextSize(2);
    display.print(name);
    display.print(F("[")); 
    display.print(activeChar); 
    display.print(F("]"));
    
    // Operational Instruction Guidelines
    display.setTextSize(1);
    display.setCursor(0, 55);
    display.println(F("ENT:Add  ESC:Confirm"));
    
    display.display();
}

/**
 * Wizard Step 3/3: Renders the Admin telephone number collection frame
 * Essential parameter to establish accurate sender parsing loops for GSM commands
 * 
 * @param phone The currently saved digits of the emergency communication text target
 * @param activeChar The live rolling numeric option active under selection indexes
 */
void drawAdminEnterPhone(String phone, char activeChar) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    
    // Onboarding Breadcrumb Tracker
    display.setCursor(0, 0);
    display.println(F("STEP 3/3")); 
    display.drawLine(0, 10, 128, 10, WHITE);
    
    // Input Instruction Prompt
    display.setCursor(0, 20);
    display.println(F("ENTER PHONE NUMBER:"));
    
    // Target Telephone Digit Line Visualization Panel
    display.setCursor(0, 35);
    display.setTextSize(1); 
    display.print(phone);
    display.print(F("[")); 
    display.print(activeChar); 
    display.print(F("]"));
    
    // Operational Instruction Guidelines
    display.setTextSize(1);
    display.setCursor(0, 55);
    display.println(F("ENT:Add  ESC:Done"));
    
    display.display();
}
