

//=========================================================
// SERIAL LOGGER INITIALIZATION
//=========================================================
void initSerialLogger()
{
    Serial.begin(115200);
    while (!Serial) { ; }

    Serial.println();
    Serial.println("==========================================================");
    Serial.println("                 SMART LIGHTHUB");
    Serial.println("      Bluetooth & Wi-Fi Smart Lighting Control");
    Serial.println("==========================================================");
    Serial.print("Firmware Version : ");
    Serial.println(PROJECT_VERSION);
    Serial.println("System Boot Successful");
    Serial.println("==========================================================");
    Serial.println();
}

//=========================================================
// GENERAL LOG MESSAGE
//=========================================================
void logMessage(String type, String message)
{
    Serial.print("[");
    Serial.print(millis());
    Serial.print(" ms] ");
    Serial.print("[");
    Serial.print(type);
    Serial.print("] ");
    Serial.println(message);
}

//=========================================================
// LOG CURRENT SYSTEM STATUS
//=========================================================
void logSystemStatus()
{
    Serial.println();
    Serial.println("================ SYSTEM STATUS ================");
    Serial.print("Light 1 : "); Serial.println(led1State ? "ON" : "OFF");
    Serial.print("Light 2 : "); Serial.println(led2State ? "ON" : "OFF");
    Serial.print("Light 3 : "); Serial.println(led3State ? "ON" : "OFF");
    Serial.print("Light 4 : "); Serial.println(led4State ? "ON" : "OFF");
    Serial.print("Bluetooth : "); Serial.println(bluetoothConnected ? "Connected" : "Waiting");
    Serial.print("Wi-Fi AP : "); Serial.println(wifiStarted ? "Running" : "Stopped");
    Serial.print("Last Command : "); Serial.println(lastCommand);
    Serial.print("Uptime : "); Serial.print(millis() / 1000); Serial.println(" Seconds");
    Serial.println("===============================================");
    Serial.println();
}
