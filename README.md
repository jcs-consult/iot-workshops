# IoT workshops – Arduino code (CBS, IoT MSc)

Code for the workshop exercises. Each sketch is in its own folder, as Arduino expects.
The QR codes on the slides open the `.ino` file directly.

**Use a sketch:** open the file → click **Copy raw file** (top right of the code) →
paste into a new sketch in the Arduino Cloud Editor or Arduino IDE 2.
Or **Code → Download ZIP** to get everything.

| Folder | Board / hardware | Slides (2027 decks) |
|---|---|---|
| `ex0/first_sketch` | any MKR board (blink + Serial Monitor) | Exercise 0 handout, section 6 |
| `ex1/carrier_temp_humidity` | MKR WiFi 1010 + MKR IoT Carrier Rev1 | Ex 1ab: 58, 59, 63, 64 (steps 1–6) |
| `ex1/env_shield` | any MKR board + MKR ENV Shield Rev2 | Ex 1ab: 60 |
| `ex1/sigfox_env_shield` | MKR FOX 1200 + MKR ENV Shield Rev2 | Ex 1ab: 71, 72 |
| `ex1/sigfox_discrete_sensors` | MKR FOX 1200 + DHT11 + BMP280 | Ex 1ab: 73 |
| `ex2/sigfox_first_configuration` | MKR FOX 1200 (read ID & PAC) | Ex 2ab: 43 |
| `ex2/sigfox_env_packed` | MKR FOX 1200 + MKR ENV Shield Rev2 | Ex 2ab: 60, 61, 62 |
| `ex3/carrier_sd_logger` | MKR WiFi 1010 + MKR IoT Carrier Rev1 + SD card | Ex 3ab: 14, 15, 16 |
| `ex3/sigfox_pir_counter` | MKR FOX 1200 + PIR sensor | Ex 3ab: 20 |

## Libraries (install via Library Manager)

- Arduino_MKRIoTCarrier (2.x – use `carrier.withCase();` when the carrier is in its enclosure)
- Arduino_MKRENV
- Arduino SigFox for MKRFox1200, Arduino Low Power
- DHT sensor library, Adafruit BMP280 Library (+ Adafruit Unified Sensor)

All sketches compile with Arduino SAMD Boards 1.8.14 (December 2026).

## Notes

- Sigfox allows at most 140 uplink messages per day – don't send more often than every ~10 minutes.
- `LowPower.sleep()` turns USB off, so the Serial Monitor disconnects while the board sleeps.
- Never commit Wi-Fi passwords or Arduino Cloud secrets (`arduino_secrets.h`).
