/*

  by Jim Sheridan 2021, 2022, 2023, 2024 - 2027

  MKR FOX 1200 + DHT11 (temperature/humidity) + BMP280 (pressure)
  Exercise 1ab, slide "Sigfox and discrete sensors" (steps 1 and 2)

  Read:
    temperature
    humidity
    Pressure
    Altitude

  Lines marked (R) are not visible on the slides and were reconstructed -
  compare them with your own sketch.
*/

#include <ArduinoLowPower.h> // Library which saves battery
#include <SigFox.h>          // Enables Sigfox
#include <DHT.h>             // Sensor Library
#include <Wire.h>            // I2C library
#include <Adafruit_Sensor.h> // Generic sensor library
#include <Adafruit_BMP280.h> // Specific (pressure) library

Adafruit_BMP280 bmp;         // Construct for BMP280
#define DHTPIN 7             // Construct for DHT on pin 7
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);    // (R)

float t, h, p, a;            // (R) temperature, humidity, pressure, altitude

void setup() {                                   // (R) whole setup()
  Serial.begin(9600);
  while (!Serial && millis() < 5000);            // wait max 5 s for the Serial Monitor

  dht.begin();
  if (!bmp.begin(0x76)) {                        // most BMP280 breakouts use 0x76, Adafruit's uses 0x77
    Serial.println("Could not find the BMP280 - check wiring and I2C address");
    while (1);
  }
}

void loop() {
  t = dht.readTemperature();           // Read sensors either BMP or DH
  t =  t-1;                            // Calibrated with -1 - relevant for your location - TEST!

  h = dht.readHumidity();
  h =  h+4;                            // Calibrated with +4 - relevant for your location - TEST!

  p = bmp.readPressure();
  p = p/100;

  a = bmp.readAltitude(p);             // Altitude is dependent on current pressure
                                       // Tip: readAltitude() expects the sea-level pressure in hPa,
                                       // e.g. bmp.readAltitude(1013.25) for an absolute estimate

  Serial.print("T ");
  Serial.println(t);
  Serial.print("H ");
  Serial.println(h);
  Serial.print("P ");
  Serial.println(p); // Show in hPa
  Serial.print("A ");
  Serial.println(a);
  //Sleep for 1 minutes
  LowPower.sleep(1 * 60 * 1000);
}
