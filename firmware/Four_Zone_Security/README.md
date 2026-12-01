# 4-Zone Security System

## 1. Overview

ESP32 motion-security system that watches four zones with PIR sensors. It sounds a local buzzer, shows each zone's state on an SSD1306 OLED, and sends status and intrusion alerts to the **Blynk IoT** app. Local alarm and display keep working if Wi-Fi or Blynk is offline.

## 2. Objectives

- Detect motion independently in four zones (Front, Back, Left, Right).
- Sound a local alarm in continuous, pulsed or latched mode.
- Show live zone status and alerts on an OLED.
- Push zone states and intrusion notifications to Blynk.

## 3. System architecture

| File | Role |
|---|---|
| `Four_Zone_Security.ino` | Main program: `setup()` and `loop()` |
| `config.ino` | Libraries, credentials, pins, timing, Blynk pins/events, globals, declarations |
| `sensors.ino` | PIR reading, active-zone count and list |
| `alarm.ino` | Buzzer control for the selected alarm mode |
| `display.ino` | OLED normal and alert screens |
| `Blynks_connection.ino` | Wi-Fi + Blynk connect/reconnect, dashboard updates, event notifications |
| `serial_monitor.ino` | Boot banner, state-change messages, periodic status line |

## 4. Hardware

| Component | Model / specification | Purpose |
|---|---|---|
| Controller | ESP32 dev board | Processing, Wi-Fi |
| Sensor | 4 × PIR motion sensor (e.g. HC-SR501) | Zone motion detection |
| Output / actuator | Buzzer (active) | Local alarm |
| Display | SSD1306 128×64 I2C OLED (0x3C) | Local status |
| Power supply | USB 5 V | Board and sensor power |

## 5. Pin configuration

| ESP32 GPIO | Connected device | Interface / notes |
|---|---|---|
| 33 | PIR Zone 1 (Front) | Digital input, active HIGH |
| 32 | PIR Zone 2 (Back) | Digital input, active HIGH |
| 35 | PIR Zone 3 (Left) | Input-only pin, no internal pull-up |
| 34 | PIR Zone 4 (Right) | Input-only pin, no internal pull-up |
| 25 | Buzzer | Digital output |
| 21 | OLED SDA | I2C |
| 22 | OLED SCL | I2C |

Confirm pin suitability for the exact board before wiring.

## 6. Software

- Development environment: Arduino IDE
- Framework: Arduino core for ESP32
- Required libraries: Blynk, Adafruit GFX, Adafruit SSD1306 (plus bundled `WiFi`, `Wire`)
- Firmware location: this folder (open `Four_Zone_Security.ino`; the other files load as tabs)

## 7. How it works

1. On boot: serial starts, buzzer is forced off, PIR inputs are read (so no false alert at startup), OLED shows a splash screen.
2. Wi-Fi connects for up to 10 s, then Blynk for up to 3 s. If either fails, local security stays active.
3. The system arms and the loop runs without blocking delays:
   - PIRs are read every 50 ms.
   - The buzzer follows the selected alarm mode.
   - The OLED refreshes every 250 ms (normal screen, or alert screen naming the zone / "MULTIPLE ALERT").
   - Blynk runs, reconnects every 5 s if dropped, and sends status every 2 s.
   - A status line prints to serial every 5 s; zone changes print immediately.

### Alarm modes (set one in `config.ino`)

| Define | Behaviour |
|---|---|
| `ALARM_CONTINUOUS` | Buzzer on while any motion is present (default) |
| `ALARM_PULSED` | Buzzer beeps 250 ms on / 250 ms off during motion |
| `ALARM_LATCHED` | Buzzer stays on after first motion until reset |

### Blynk virtual pins

| Pin | Data |
|---|---|
| V0–V3 | Zone 1–4 motion (0/1) |
| V4 | Overall intrusion (0/1) |
| V5 | Buzzer state (0/1) |
| V6 | Wi-Fi state (0/1) |
| V7 | Active zone count |

### Blynk events (create these codes in Blynk Console)

`zone1_intrusion`, `zone2_intrusion`, `zone3_intrusion`, `zone4_intrusion`, `multiple_intrusion`

## 8. Setup and operation

1. Install the ESP32 board package and the Blynk, Adafruit GFX and Adafruit SSD1306 libraries.
2. In Blynk Console, create a template with the virtual pins and event codes above.
3. In `config.ino`, fill in `BLYNK_TEMPLATE_ID`, `BLYNK_AUTH_TOKEN`, `WIFI_SSID` and `WIFI_PASSWORD`.
4. Choose the alarm mode, then upload and open the serial monitor at **115200 baud**.

Do not commit your real Wi-Fi password or Blynk token.

## 9. Testing and results

| Test | Conditions | Expected result | Actual result | Status |
|---|---|---|---|---|
| Single-zone motion | Trigger one PIR | Buzzer, OLED names zone, Blynk event | | Not yet recorded |
| Multi-zone motion | Trigger two PIRs | "MULTIPLE ALERT", multiple event | | Not yet recorded |
| Offline operation | Wi-Fi off | Local alarm and OLED still work | | Not yet recorded |

## 10. Known issues and limitations

- `ALARM_LATCHED` has no reset input yet; the alarm stays on until reboot.
- Blynk templates normally expect `BLYNK_TEMPLATE_ID` defined before `BlynkSimpleEsp32.h` is included; check this if the device doesn't appear in Blynk.
- The serial "MULTIPLE INTRUSION" line repeats every loop while two or more zones are active.

## 11. Future improvements

- Arm/disarm and alarm reset from Blynk.
- Move credentials to a git-ignored `secrets.h`.

## 12. Revision history

| Date | Version | Changes |
|---|---|---|
| 2026-12-01 | 1.0 | Initial upload |
