/* =========================================================
   ADMIN PANEL INTERFACE CONSOLE (admin_menu.ino)
========================================================= */

/**
 * Renders the Username capture configuration frame
 * 
 * @param name The currently saved user text segment under assembly
 * @param activeChar The scrolling alphanumeric target character
 */
void drawAddUserName(String name, char activeChar) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    
    // Title Banner Header
    display.setCursor(0, 0);
    display.println(F("ADMIN: ADD USER"));
    display.drawLine(0, 10, 128, 10, WHITE);
    
    // Interactive Content Row
    display.setCursor(0, 20);
    display.println(F("ENTER NEW NAME:"));
    
    // Rolling String Segment Panel
    display.setCursor(0, 35);
    display.setTextSize(2);
    display.print(name);
    display.print(F("[")); 
    display.print(activeChar); 
    display.print(F("]"));
    
    // Control Instruction Guide Footer
    display.setTextSize(1);
    display.setCursor(0, 55);
    display.println(F("ENT:Add  ESC:Confirm"));
    
    display.display();
}

/**
 * Renders the 4-digit User PIN creation screen
 * 
 * @param pass The currently registered password character array
 * @param digit The numerical option active on the screen dial interface
 */
void drawAddUserPass(String pass, int digit) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    
    // Title Banner Header
    display.setCursor(0, 0);
    display.println(F("ADMIN: SET PIN"));
    display.drawLine(0, 10, 128, 10, WHITE);
    
    // Dynamic Subtitle Context Row
    display.setCursor(0, 20);
    display.print(F("USER: ")); 
    display.println(newUserName);
    
    // Masked Slot Allocation Row Loop (* * - -)
    display.setCursor(20, 35);
    display.setTextSize(2);
    for(int i = 0; i < 4; i++) {
        if(i < (int)pass.length()) {
            display.print(F("* "));
        } else {
            display.print(F("- "));
        }
    }
    
    // Rolling Character Selection Indicator Row
    display.setTextSize(1);
    display.setCursor(45, 55);
    display.print(F("[ ")); 
    display.print(digit); 
    display.print(F(" ]"));
    
    display.display();
}
