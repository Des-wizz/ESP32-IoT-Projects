# Smart Waste Bin

## 1. Overview

ESP32 touch-free waste bin. One ultrasonic sensor sees a hand near the lid and a servo opens it for 10 seconds. A second sensor inside measures how full the bin is. When the bin is full, the lid locks shut and a buzzer alarm sounds. Status is reported on the serial monitor every second.

## 2. Objectives

- Open the lid hands-free and close it automatically.
- Measure the fill level as a percentage and a status (EMPTY / HALF FULL / ALMOST FULL / FULL).
- Lock the lid and raise an alarm when the bin is full.

## 3. System architecture

| File | Role |
|---|---|
| `Smart_waste_bin_SHELL.ino` | Pins, settings, globals, `setup()` and `loop()` |
| `ultrasonic.ino` | Distance readings, fill percentage, bin status |
| `servo.ino` | Lid open/close, auto-close timer, full-bin lock |
| `buzzer.ino` | Full-bin alarm (1 min) and access-denied alert (5 s) |
| `serial_logger.ino` | Status report, uptime, log messages |

## 4. Hardware

| Component | Model / specification | Purpose |
|---|---|---|
| Controller | ESP32 dev board | Main processor |
| Sensor | 2 × HC-SR04 ultrasonic | Hand detection and fill level |
| Output / actuator | Servo (e.g. SG90/MG995) | Lid |
| Alarm | Buzzer (active) | Alerts |
| Power supply | 5 V supply able to handle the servo | Power |

## 5. Pin configuration

| ESP32 GPIO | Connected device | Interface / notes |
|---|---|---|
| 32 | Servo signal | PWM, 50 Hz |
| 26 | Lid sensor TRIG | Output |
| 25 | Lid sensor ECHO | Input (use a divider; HC-SR04 echo is 5 V) |
| 18 | Level sensor TRIG | Output |
| 19 | Level sensor ECHO | Input (use a divider; HC-SR04 echo is 5 V) |
| 5 | Buzzer | Output |

Confirm pin suitability for the exact board before wiring.

## 6. Software

- Development environment: Arduino IDE
- Framework: Arduino core for ESP32
- Required libraries: ESP32Servo
- Firmware location: this folder (open `Smart_waste_bin_SHELL.ino`; the other files load as tabs)

## 7. How it works

1. Both sensors are read every 100 ms.
2. **Fill level:** 30 cm from the sensor counts as empty (0 %) and 10 cm as full (100 %).
   | Level | Status |
   |---|---|
   | 0–30 % | EMPTY |
   | 31–60 % | HALF FULL |
   | 61–89 % | ALMOST FULL |
   | 90–100 % | FULL |
3. **Lid:** a hand 8 cm or closer opens the lid to 90°, and it closes after 10 seconds.
4. **Full bin:** the lid closes and locks, and the buzzer beeps (500 ms on/off) for 1 minute. If someone tries to use the bin, the buzzer beeps again for 5 seconds.
5. When the bin is emptied, the lock and alarms reset.
6. A full status report prints to serial every second.

### Settings (in `Smart_waste_bin_SHELL.ino`)

| Setting | Default | Meaning |
|---|---|---|
| `EMPTY_DISTANCE` | 30.0 cm | Sensor-to-bottom distance of the empty bin |
| `FULL_DISTANCE` | 10.0 cm | Distance counted as full |
| `OPEN_DISTANCE` | 8 cm | Hand distance that opens the lid |
| `LID_OPEN_TIME` | 10 s | How long the lid stays open |
| `SERVO_OPEN_ANGLE` / `CLOSE` | 90° / 0° | Lid angles |

## 8. Setup and operation

1. Install the ESP32 board package and the ESP32Servo library.
2. Measure your bin's empty depth and set `EMPTY_DISTANCE` and `FULL_DISTANCE` to match.
3. Upload and open the serial monitor at **115200 baud**.

## 9. Testing and results

| Test | Conditions | Expected result | Actual result | Status |
|---|---|---|---|---|
| Lid open/close | Hand within 8 cm | Opens, closes after 10 s | | Not yet recorded |
| Fill level | Waste added in steps | Status changes at thresholds | | Not yet recorded |
| Full lock | Bin at 90 %+ | Lid locked, alarm 1 min, 5 s alert on approach | | Not yet recorded |

## 10. Known issues and limitations

- Level-sensor readings above `EMPTY_DISTANCE` are ignored. When the bin is emptied, the sensor may read slightly more than 30 cm, so the old value is kept and the bin can stay "FULL". Clamping the reading to `EMPTY_DISTANCE` instead of ignoring it would fix this.
- Each sensor read can wait up to 20 ms (`pulseIn` timeout), so the loop can pause for up to 40 ms.
- There is no light or display on the bin itself, so "full" is shown only by the buzzer and serial output.

## 11. Future improvements

- Average several readings to smooth the fill level.
- Send a Wi-Fi or SMS alert when the bin is full.

## 12. Revision history

| Date | Version | Changes |
|---|---|---|
| 2026-12-01 | 1.0 | Initial upload |
