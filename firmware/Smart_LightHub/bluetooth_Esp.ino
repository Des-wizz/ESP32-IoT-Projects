// BLE Server Callback Class to monitor connections
class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
        bluetoothConnected = true;
        logMessage("BLE", "Client Connected");
    }
    void onDisconnect(BLEServer* pServer) {
        bluetoothConnected = false;
        logMessage("BLE", "Client Disconnected");
        BLEDevice::startAdvertising(); // Restart advertising so you can reconnect
    }
};

// BLE Characteristic Callback Class to capture received commands
class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
        // Read the incoming message directly as an Arduino String
        String command = pCharacteristic->getValue();
        
        command.trim();
        command.toUpperCase();
        
        if (command.length() > 0) {
            lastCommand = command;
            logMessage("COMMAND", command);
            processCommand(command);
        }
    }
};

//=========================================================
// INITIALIZE BLE BLUETOOTH
//=========================================================
void initBluetooth()
{
    BLEDevice::init(BLUETOOTH_NAME);
    BLEServer *pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(SERVICE_UUID);

    pCharacteristic = pService->createCharacteristic(
                        CHARACTERISTIC_UUID,
                        BLECharacteristic::PROPERTY_READ |
                        BLECharacteristic::PROPERTY_WRITE
                      );

    pCharacteristic->setCallbacks(new MyCallbacks());
    pCharacteristic->setValue("Smart LightHub Ready");
    pService->start();

    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);  
    pAdvertising->setMinPreferred(0x12);
    BLEDevice::startAdvertising();
    
    logMessage("BLUETOOTH", "BLE Started");
}

//=========================================================
// HANDLE BLUETOOTH COMMUNICATION
//=========================================================
void handleBluetooth()
{
    // BLE runs on automated background interrupts, no heavy loop code needed!
}

//=========================================================
// PROCESS BLUETOOTH COMMANDS
//=========================================================
void processCommand(String command)
{
    if (command == "LED1 ON")       { lightOn(1); }
    else if (command == "LED1 OFF") { lightOff(1); }
    else if (command == "LED2 ON")  { lightOn(2); }
    else if (command == "LED2 OFF") { lightOff(2); }
    else if (command == "LED3 ON")  { lightOn(3); }
    else if (command == "LED3 OFF") { lightOff(3); }
    else if (command == "LED4 ON")  { lightOn(4); }
    else if (command == "LED4 OFF") { lightOff(4); }
    else if (command == "ALL ON")   { allLightsOn(); }
    else if (command == "ALL OFF")  { allLightsOff(); }
    else if (command != "STATUS") {
        logMessage("ERROR", "Invalid BLE Command");
    }
}
