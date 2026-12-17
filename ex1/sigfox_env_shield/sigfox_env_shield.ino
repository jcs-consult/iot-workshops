/*

  by Jim Sheridan 2021, 2022, 2023, 2024 - 2027

  MKR FOX 1200 + MKR ENV Shield (Rev2)
  Exercise 1ab, slides "Build the code in the Web Editor (Sigfox and ENV-shield)" (step 1)
  and "Void Loop" (step 2)

  Read:
    temperature
    humidity
    Pressure
    illuminance

  Note: LowPower.sleep() switches USB off - the Serial Monitor disconnects while the
  board sleeps. Press reset (or wait) to see the next reading.
*/
#include <Arduino_MKRENV.h>
#include <ArduinoLowPower.h> // Library which saves battery
#include <SigFox.h>          // Enables Sigfox - not needed for MKR 1010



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


  //Sleep for 10 minutes
  LowPower.sleep(10 * 60 * 1000);
}
