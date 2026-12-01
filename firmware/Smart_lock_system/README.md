# Smart Lock System

## 1. Overview

ESP32 door lock with a 4-button keypad and an SSD1306 OLED. Up to 10 users plus one admin unlock with a 4-digit PIN or a one-time code (OTP) sent by SMS through a SIM800L. The admin gets an SMS each time the door is opened and can manage users remotely by SMS. A wire safety loop watches for tampering: if it breaks, a second heavy deadbolt fires, a siren sounds and the keypad locks until the admin texts `RESET`.

## 2. Objectives

- PIN and SMS-OTP unlocking with a per-user account list.
- First-boot setup wizard for the admin (PIN, name, phone number).
- Remote user management and alerts over SMS.
- Tamper detection with automatic emergency lockdown.
- Settings kept in flash memory across power cuts.

## 3. System architecture

| File | Role |
|---|---|
| `Smart_lock_system.ino` | Pins, state machine, globals, `setup()` and `loop()` |
| `button_handler.ino` | Debounced keypad handling per screen, PIN/OTP checking (`handleEnter`) |
| `menu_system.ino` | Screen router, menu actions, timed messages |
| `oled_display.ino` | Main menu, user list, PIN entry with OTP countdown, admin panel screens |
| `admin_setup.ino` | First-boot setup wizard screens (steps 1–3) |
| `admin_menu.ino` | Add-user name and PIN screens |
| `relay_control.ino` | Door latch relay timing, emergency deadbolt, safety-loop tamper check |
| `gsm_manager.ino` | SIM800L command queue, SMS sending, OTP, incoming SMS commands |
| `eeprom_storage.ino` | Saving/loading admin and users with `Preferences`, factory reset |
| `buzzer_control.ino` | Tamper siren and button chirp |

## 4. Hardware

| Component | Model / specification | Purpose |
|---|---|---|
| Controller | ESP32 dev board | Main processor |
| Display | SSD1306 128×64 I2C OLED (0x3C) | User interface |
| Input | 4 push buttons (UP, DOWN, ENTER, ESC) to GND | Keypad |
| GSM | SIM800L module + SIM card | SMS alerts, OTP, remote commands |
| Output / actuator | 2 relay modules + solenoid latch + backup deadbolt | Door locking |
| Sensor | Safety-loop wire to GPIO 32 | Tamper detection |
| Alarm | Buzzer | Siren and chirps |
| Power supply | Supply rated for SIM800L peaks (~2 A) and the solenoids | Power |

## 5. Pin configuration

| ESP32 GPIO | Connected device | Interface / notes |
|---|---|---|
| 21 | OLED SDA | I2C |
| 4 | OLED SCL (defined) | See known issues |
| 13 | Button UP | Input, internal pull-up, active LOW |
| 12 | Button DOWN | Input, internal pull-up, active LOW (strapping pin) |
| 14 | Button ENTER | Input, internal pull-up, active LOW |
| 27 | Button ESC | Input, internal pull-up, active LOW |
| 2 | Main latch relay | Output, HIGH = unlock for 3 s |
| 5 | Emergency deadbolt relay | Output, HIGH = deadbolt engaged |
| 16 | SIM800L TX | UART2 RX, 9600 baud |
| 17 | SIM800L RX | UART2 TX |
| 32 | Safety loop line | Analog in; above ~1000 raw = secure |
| 25 | Buzzer | Output |

Confirm pin suitability for the exact board before wiring.

## 6. Software

- Development environment: Arduino IDE
- Framework: Arduino core for ESP32
- Required libraries: Adafruit GFX, Adafruit SSD1306 (plus bundled `Wire`, `Preferences`)
- Firmware location: this folder (open `Smart_lock_system.ino`; the other files load as tabs)

## 7. How it works

1. **First boot:** with nothing saved, a setup wizard asks for the admin PIN, name and phone number, then saves them to flash.
2. **Unlocking:** Main menu → *Unlock Door* → pick a user (or *ADMIN ACCESS*) → choose *MANUAL (PIN)* or *OTP (SMS)*.
   - **PIN:** enter 4 digits with UP/DOWN and ENTER. A correct PIN opens the latch for 3 seconds.
   - **OTP:** a 4-digit code is texted to the admin phone and is valid for 60 seconds, with a countdown bar on screen.
   - Every unlock texts the admin the user name and method.
3. **Admin panel:** the admin PIN opens a menu to *Add New User*, *Delete User* or *Factory Reset*.
4. **Tamper protection:** if the safety-loop voltage drops, the emergency deadbolt fires, the main latch closes, the siren runs, the keypad shows "LOCKED DOWN" and the admin gets an SMS. Only an SMS `RESET` from the admin clears it.

### SMS commands (accepted only from the saved admin number)

| Command | Action |
|---|---|
| `MENUE` | Opens the admin panel on the lock |
| `DELETE` | Replies with the list of registered users |
| `DELETE:Name` | Deletes that user |
| `ADD:Name:PIN` | Adds a user with a 4-digit PIN (e.g. `ADD:Wisdom:4821`) |
| `RESET` | Releases the emergency deadbolt and ends lockdown |

## 8. Setup and operation

1. Install the ESP32 board package and the Adafruit GFX and SSD1306 libraries.
2. Wire the parts as above. Put a SIM card with SMS credit into the SIM800L.
3. Upload, open the serial monitor at **115200 baud**, then complete the setup wizard on the OLED.
4. Enter the admin phone number in the same format the network shows for incoming SMS (e.g. `+234…`). If it doesn't match, SMS commands are rejected.
5. To wipe everything, use *Factory Reset* in the admin panel, or uncomment `resetSystem();` in `setup()` once.

## 9. Testing and results

| Test | Conditions | Expected result | Actual result | Status |
|---|---|---|---|---|
| PIN unlock | Correct user PIN | Latch opens 3 s, admin SMS | | Not yet recorded |
| OTP unlock | Network available | Code by SMS, unlocks within 60 s | | Not yet recorded |
| SMS user add/delete | From admin phone | User list updated, reply SMS | | Not yet recorded |
| Tamper lockdown | Break safety loop | Deadbolt, siren, alert SMS; `RESET` clears | | Not yet recorded |

## 10. Known issues and limitations

- `OLED_SCL` is set to GPIO 4, but `Wire.begin(OLED_SDA, OLED_SCL)` is never called, so the display uses the default pins (SDA 21, SCL 22). Either wire SCL to 22 or add `Wire.begin(OLED_SDA, OLED_SCL);` at the start of `setupDisplay()`.
- `isNetworkReady()` always returns `true` because the `+CREG` reply is never read, so "NETWORK ERROR" never appears.
- GPIO 12 is a boot strapping pin. Holding DOWN while powering on can stop some ESP32 modules from booting.
- The `🚨` character in the breach SMS will likely show as garbage, because SIM800L text mode doesn't support emoji.
- Factory reset runs straight away, with no confirmation step.

## 11. Future improvements

- Read `+CREG`/`+CSQ` replies so the network check is real.
- Lock the keypad for a while after several wrong PINs.
- Add a confirmation step before factory reset.

## 12. Revision history

| Date | Version | Changes |
|---|---|---|
| 2026-12-01 | 1.0 | Initial upload |
