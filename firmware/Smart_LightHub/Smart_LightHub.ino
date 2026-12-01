#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

//=========================================================
// PROJECT CONFIGURATION DEFINITIONS
//=========================================================
#define PROJECT_NAME        "Smart LightHub"
#define PROJECT_VERSION     "Version 1.0"
#define DASHBOARD_SUBTITLE  "BLE & Wi-Fi Smart Lighting Control"
#define BLUETOOTH_NAME      "LightHub-BLE"
#define WIFI_SSID           "LightHub-AP"
#define WIFI_PASSWORD       "12345678"
#define HOST_NAME           "LightHub"

#define LED1_PIN            16
#define LED2_PIN            17
#define LED3_PIN            18
#define LED4_PIN            19

#define SERIAL_INTERVAL     1000

// BLE UUIDs (Standard Service & Characteristic)
#define SERVICE_UUID        "4faac861-6bba-11ee-b962-0242ac120002"
#define CHARACTERISTIC_UUID "4faacb2c-6bba-11ee-b962-0242ac120002"

//=========================================================
// GLOBAL OBJECTS & VARIABLES DEFINITIONS
//=========================================================
WebServer server(80);
BLECharacteristic *pCharacteristic;

bool led1State = false;
bool led2State = false;
bool led3State = false;
bool led4State = false;

bool bluetoothConnected = false;
bool wifiStarted = false;

String lastCommand = "None";

//=========================================================
// FORWARD DECLARATIONS
//=========================================================
void initSerialLogger();
void logMessage(String type, String message);
void logSystemStatus();
void initLighting();
void lightOn(uint8_t led);
void lightOff(uint8_t led);
void allLightsOn();
void allLightsOff();
void initBluetooth();
void handleBluetooth();
void processCommand(String command);
void initWiFi();
void initWebServer();
void handleClient();
String generateDashboard();

//=========================================================
// SETUP
//=========================================================
void setup()
{
    initSerialLogger();
    logMessage("SYSTEM", "Booting Smart LightHub...");
    initLighting();
    initBluetooth();
    initWiFi();
    initWebServer();

    logMessage("SYSTEM", "Smart LightHub Ready");
    logMessage("SYSTEM", "Connect BLE Bluetooth: " BLUETOOTH_NAME);
    logMessage("SYSTEM", "Open Browser: http://192.168.4.1");
}

//=========================================================
// MAIN LOOP
//=========================================================
void loop()
{
    handleBluetooth();
    handleClient();

    static unsigned long previousStatusMillis = 0;
    if (millis() - previousStatusMillis >= SERIAL_INTERVAL)
    {
        previousStatusMillis = millis();
        logSystemStatus();
    }
}
