# Water Monitoring System (Auto Refill)

## 1. Overview

ESP32 water tank monitor and pump controller. An ultrasonic sensor measures the tank level, and the pump refills the tank automatically from 20 % up to full. An FC-28 sensor on the water source prevents dry running. The level shows on an OLED and in the **Blynk IoT** app. A 4-button menu and Blynk both allow manual control.

## 2. Objectives

- Measure tank level accurately (median-filtered ultrasonic reading).
- Refill automatically: start at 20 % or below, stop at 99–100 %.
- Never run the pump when the source has no water.
- Local OLED/button control plus remote Blynk control.
- Sound low-level and full-level alarms.

## 3. System architecture

Single-file sketch, `ultrasonic_watercode_accuracy.ino`:

| Section | Role |
|---|---|
| `readUltrasonic()` / `getFilteredDistance()` | 15-sample median distance with sensor offset |
| `processLevel()` | Converts distance to %, smooths it, holds the level steady while the pump runs |
| `readFC28()` / `checkWaterAvailability()` | Source-water (dry-run) check |
| `updatePumpLogic()` | Auto refill cycle and relay output |
| `handleInput()` / `refreshDisplay()` | Buttons and OLED main/menu screens |
| `updateAlarmAdvanced()` | Low and full alarms |
| `BLYNK_WRITE(V2/V3/V4)` / `sendDataToBlynk()` | Blynk control and status |

## 4. Hardware

| Component | Model / specification | Purpose |
|---|---|---|
| Controller | ESP32 dev board | Main processor, Wi-Fi |
| Sensor | HC-SR04 / JSN-SR04T ultrasonic | Tank level |
| Sensor | FC-28 probe (analog) | Source water present |
| Output / actuator | Relay module + pump | Refilling |
| Display | SSD1306 128×64 I2C OLED (0x3C) | Local status |
| Input | 4 push buttons to GND | Menu |
| Alarm | Buzzer | Alerts |

## 5. Pin configuration

| ESP32 GPIO | Connected device | Interface / notes |
|---|---|---|
| 23 | Ultrasonic TRIG | Output |
| 34 | Ultrasonic ECHO | Input-only pin (use a divider for 5 V echo) |
| 39 | FC-28 AO | Analog input |
| 27 | Pump relay | Output, HIGH = pump on |
| 5 | Buzzer | Output |
| 33 | Button UP | Internal pull-up, active LOW |
| 32 | Button DOWN | Internal pull-up, active LOW |
| 14 | Button ENTER | Internal pull-up, active LOW |
| 12 | Button ESC | Internal pull-up, active LOW (strapping pin) |
| 21 / 22 | OLED SDA / SCL | I2C (default pins) |

Confirm pin suitability for the exact board before wiring.

## 6. Software

- Development environment: Arduino IDE
- Framework: Arduino core for ESP32
- Required libraries: Blynk, Adafruit GFX, Adafruit SSD1306
- Firmware location: this folder

## 7. How it works

1. Each loop takes 15 distance readings, keeps the middle one, subtracts `SENSOR_OFFSET` (8 cm) and limits it to the tank depth `TANK_BOTTOM_CM` (16 cm).
2. The distance becomes a level in %, smoothed so it changes gradually. While the pump runs, the level is not allowed to drop, which stops ripples from reading as falling water. At 99 % or above it shows 100 %.
3. The FC-28 reading is averaged. 1200 or more means the source has water.
4. **Auto mode:** the pump turns on at 20 % or below, stays on while filling, and turns off at 99 %. It always turns off if the source is dry.
5. **Manual mode:** the pump is switched from the menu or Blynk, but only when source water is present.
6. **Alarms:** a slow beep below 10 % and a fast beep at 100 %. In auto mode they stop after 1 minute. Both can be muted.

### Buttons

- **Main screen:** ENTER opens the menu.
- **Menu:** UP/DOWN to choose *Pump*, *Mode* or *Mute*, ENTER to toggle, ESC to go back.

### Blynk virtual pins

| Pin | Direction | Data |
|---|---|---|
| V0 | Device → app | Level (%) |
| V1 | Device → app | Distance (cm) |
| V2 | Both | Pump on/off (manual mode only) |
| V3 | Both | Mode: 1 = auto, 0 = manual |
| V4 | Both | Mute |

## 8. Setup and operation

1. Install the ESP32 board package and the Blynk, Adafruit GFX and Adafruit SSD1306 libraries.
2. In the sketch, fill in `BLYNK_AUTH_TOKEN`, `ssid` and `pass`. Check that `BLYNK_TEMPLATE_ID` matches your Blynk template.
3. Calibrate:
   - `SENSOR_OFFSET`: distance from the sensor to the full-water line.
   - `TANK_BOTTOM_CM`: water depth from the full line to the bottom.
   - `FC28_WATER_THRESHOLD`: check the serial FC28 value in wet and dry conditions.
4. Upload and open the serial monitor at **115200 baud**.

Do not commit your real Wi-Fi password or Blynk token.

## 9. Testing and results

| Test | Conditions | Expected result | Actual result | Status |
|---|---|---|---|---|
| Auto refill | Level drops to 20 % | Pump on until 99–100 % | | Not yet recorded |
| Dry-run protection | Source probe dry | Pump stays off | | Not yet recorded |
| Blynk control | App connected | Level shown, manual pump works | | Not yet recorded |

## 10. Known issues and limitations

- **Blynk never connects:** `loop()` calls `Blynk.run()` only when `Blynk.connected()` is already true, but `Blynk.run()` is what makes the connection in the first place. Calling `Blynk.run()` on every loop (or whenever Wi-Fi is connected) fixes this.
- Each loop spends over 300 ms reading sensors (15 × 20 ms plus the FC-28 reads), so button presses can feel slow or get missed.
- GPIO 12 is a boot strapping pin. Holding ESC while powering on can stop some ESP32 modules from booting.

## 11. Future improvements

- Read the sensors on a timer so the buttons and Blynk stay responsive.
- Save the mode and mute settings to flash.

## 12. Revision history

| Date | Version | Changes |
|---|---|---|
| 2026-12-01 | 1.0 | Initial upload |
