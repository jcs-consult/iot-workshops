/*
  Workshop 2 - MKR FOX 1200 + MKR ENV Shield (Rev2): send readings via Sigfox
  Exercise 2ab, slides "Step 1: Libraries, variables & structures" to
  "Step 4: Complete the program (void loop)"
  by Jim Sheridan 2021-2027

  Lines marked (R) are not visible on the slides and were reconstructed -
  compare them with your own sketch.
*/

// ---- Step 1: libraries ----
#include <Arduino_MKRENV.h>
#include <SigFox.h>
#include <ArduinoLowPower.h>

// ---- Step 2: Sigfox mechanism (definitions) ----
#define UINT16_t_MAX  65536          // Max value
#define INT16_t_MAX   UINT16_t_MAX/2 //

/*
    ATTENTION - the structure we are going to send MUST
    be declared "packed" otherwise we'll get padding mismatch
    on the sent data - see http://www.catb.org/esr/structure-packing/#_structure_alignment_and_padding
    for more details
    In the Loop Floats are used in the read statements in order to match the MKRENV library - in order to meet the Sigfox
    mesage constraints - 12 bytes - these are converted to int16.
*/

typedef struct __attribute__ ((packed)) sigfox_message {
  uint8_t status;
  int16_t tm;
  int16_t hm;
  int16_t pm;
  int16_t im;
}

SigfoxMessage;

SigfoxMessage msg;                   // (R) the message we fill and send (9 bytes)

// (R) conversion helpers (as in the Arduino "WeatherMonitor" example)
// Defined before setup()/loop() because of the default argument min = 0
int16_t convertoFloatToInt16(float value, long max, long min) {
  float conversionFactor = (float) (INT16_t_MAX) / (float)(max - min);
  return (int16_t)(value * conversionFactor);
}

uint16_t convertoFloatToUInt16(float value, long max, long min = 0) {
  float conversionFactor = (float) (UINT16_t_MAX) / (float)(max - min);
  return (uint16_t)(value * conversionFactor);
}

// ---- Step 3: setup ----
void setup() {
  if (!SigFox.begin()) {
    NVIC_SystemReset();  //reboot
    Serial.println("Huge error");
    while(1);
  }

  //Send Sigfox module to standby until we need to send a message
  SigFox.end();

  SigFox.debug();

  Serial.begin(9600);
  while (!Serial);

  if (!ENV.begin()) { //Start the shield or send an error
    Serial.println("Failed to initialize MKR ENV shield!");
    while (1);
  }
}

// ---- Step 4: loop ----
void loop()
{
  // read all the sensor values, convert to 16 bit (2 bytes) and pack in Sigfox message
  // NOTE: the return value of convertoFloatToInt16() is not used - msg.tm = temperature
  // stores the whole number only (21.7 -> 21). This matches the Custom Grammar used in
  // the workshop. To keep one decimal: msg.tm = temperature * 10; and divide by 10 in Thinger.
  float temperature = ENV.readTemperature();
  convertoFloatToInt16(temperature, 60, -60);
  msg.tm =  temperature;

  float humidity    = ENV.readHumidity();
  convertoFloatToUInt16(humidity, 110);
  msg.hm =  humidity;

  float pressure    = ENV.readPressure();
  convertoFloatToInt16(pressure, 0, 1200);
  msg.pm = pressure;

  float illuminance = ENV.readIlluminance();
  convertoFloatToInt16(illuminance, 200, -10);
  msg.im = illuminance;

  // print each of the sensor values on Serial monitor
  Serial.print("Temperature = ");
  Serial.print(temperature);           // (R) from here to the end of loop()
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

  // send the message
  SigFox.begin();
  delay(100);                          // wait at least 30 ms after begin()
  SigFox.status();                     // clear pending interrupts
  delay(1);
  SigFox.beginPacket();
  SigFox.write((uint8_t*)&msg, sizeof(msg));
  int ret = SigFox.endPacket();        // 0 = ok
  SigFox.end();
  Serial.println(ret == 0 ? "Transmission ok" : "No transmission");
  Serial.println();

  // Sigfox allows max 140 messages per day (about one every 10.3 minutes)
  LowPower.sleep(15 * 60 * 1000);
}
