# Smart LightHub

## 1. Overview

ESP32 controller for four lights, operated over **Bluetooth Low Energy (BLE)** or a **Wi-Fi access point web dashboard**. Light states and system status are logged to the serial monitor.

## 2. Objectives

- Switch four lights individually or all at once.
- Control from a phone over BLE or from any browser on the ESP32's own Wi-Fi network.
- Report system status (lights, BLE, Wi-Fi, last command, uptime) over serial.

## 3. System architecture

| File | Role |
|---|---|
| `Smart_LightHub.ino` | Configuration defines, globals, `setup()` and `loop()` |
| `lighting.ino` | GPIO setup and on/off control for each light |
| `bluetooth_Esp.ino` | BLE server, write callback and command parser |
| `webserver.ino` | Wi-Fi access point, web routes and HTML dashboard |
| `serial_logger.ino` | Boot banner, timestamped log messages, periodic status report |
| `config.ino` | Reserved (currently empty) |

## 4. Hardware

| Component | Model / specification | Purpose |
|---|---|---|
| Controller | ESP32 dev board | BLE + Wi-Fi + GPIO |
| Output / actuator | 4 × LED (with resistor) or relay/driver module | Lights |
| Power supply | USB 5 V | Board power |

## 5. Pin configuration

| ESP32 GPIO | Connected device | Interface / notes |
|---|---|---|
| 16 | Light 1 | Digital output, active HIGH |
| 17 | Light 2 | Digital output, active HIGH |
| 18 | Light 3 | Digital output, active HIGH |
| 19 | Light 4 | Digital output, active HIGH |

Confirm pin suitability for the exact board before wiring. Use a proper driver or relay module for anything beyond small LEDs.

## 6. Software

- Development environment: Arduino IDE
- Framework: Arduino core for ESP32
- Required libraries: `WiFi`, `WebServer`, `BLEDevice` / `BLEServer` / `BLEUtils` (all bundled with the ESP32 core)
- Firmware location: this folder (open `Smart_LightHub.ino`; the other `.ino` files load as tabs)

## 7. How it works

1. On boot, serial logging starts and all four outputs are set LOW.
2. A BLE server named `LightHub-BLE` starts advertising one writable characteristic.
3. The ESP32 starts a Wi-Fi access point and a web server on port 80.
4. Commands from BLE or the web dashboard switch the outputs and update the stored state.
5. Every second, a status report is printed to the serial monitor.

### BLE commands

Write text to characteristic `4faacb2c-6bba-11ee-b962-0242ac120002` (service `4faac861-6bba-11ee-b962-0242ac120002`). Commands are trimmed and case-insensitive.

| Command | Action |
|---|---|
| `LED1 ON` … `LED4 ON` | Turn one light on |
| `LED1 OFF` … `LED4 OFF` | Turn one light off |
| `ALL ON` / `ALL OFF` | Switch all lights |
| `STATUS` | Accepted (status is printed by the periodic serial report) |

### Web dashboard

| Route | Action |
|---|---|
| `/` | Dashboard with light states and buttons |
| `/toggle1` … `/toggle4` | Toggle one light |
| `/allon` / `/alloff` | Switch all lights |

## 8. Setup and operation

1. Install the ESP32 board package in Arduino IDE and select your ESP32 board.
2. Change `WIFI_PASSWORD` in `Smart_LightHub.ino` to your own (at least 8 characters) before flashing.
3. Upload, then open the serial monitor at **115200 baud**.
4. Connect a phone to Wi-Fi `LightHub-AP` and open `http://192.168.4.1`, or connect to `LightHub-BLE` with a BLE app (e.g. nRF Connect) and write commands.

## 9. Testing and results

| Test | Conditions | Expected result | Actual result | Status |
|---|---|---|---|---|
| BLE control | Phone BLE app | Lights follow commands | | Not yet recorded |
| Web control | Phone on `LightHub-AP` | Dashboard toggles lights | | Not yet recorded |

## 10. Known issues and limitations

- Default AP password in source is a placeholder; change it before deployment.
- The web dashboard does not auto-refresh, so changes made over BLE appear after reloading.
- The status report prints every second, which floods the serial monitor.

## 11. Future improvements

- Send a status reply over BLE notify for the `STATUS` command.
- Move configuration into `config.ino` / a secrets file.
- Auto-refreshing dashboard.

## 12. Revision history

| Date | Version | Changes |
|---|---|---|
| 2026-12-01 | 1.0 | Initial upload |
