/*
  Workshop 1 - MKR ENV Shield (Rev2) on any MKR board (e.g. MKR WiFi 1010)
  Reads temperature, humidity, pressure and illuminance and prints them.

  Exercise 1ab, slide "Build the code in the Web Editor (Env Shield and any MKR board)"
  by Jim Sheridan 2021-2027

  2027: on the MKR WiFi 1010 the sketch uses delay() instead of LowPower.sleep(),
  so the USB port (and the Serial Monitor) stays connected.
  The Sigfox version of this sketch is ../ex1/sigfox_env_shield.ino
*/
#include <Arduino_MKRENV.h>

void setup() {
  Serial.begin(9600);
  while (!Serial);

  if (!ENV.begin()) {
    Serial.println("Failed to initialize MKR ENV shield!");
    while (1);
  }
}

void loop() {

  // read all the sensor values
  float temperature = ENV.readTemperature();

  float humidity    = ENV.readHumidity();

  float pressure    = ENV.readPressure();

  float illuminance = ENV.readIlluminance();

  // print each of the sensor values
  Serial.print("Temperature = ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Humidity    = ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Pressure    = ");
  Serial.print(pressure);
  Serial.println(" kPa");

  Serial.print("Illuminance = ");
  Serial.print(illuminance);
  Serial.println(" lx");

  // print an empty line
  Serial.println();

  // wait 10 seconds
  delay(10000);
}
