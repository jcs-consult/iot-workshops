/*
 * PIR sensor tester
 *
 * Workshop 3 - MKR FOX 1200 + PIR sensor (e.g. HC-SR505) on pin 2
 * Counts movements and sends the count via Sigfox every 15 minutes.
 * Exercise 3ab, slide "No SD card (i.e. On the Sigfox MKR)... Step 1"
 * by Jim Sheridan 2021-2027
 *
 * Only the first part (up to SigFox.reset() in setup) is on the slide.
 * Lines marked (R) were reconstructed - compare them with your own sketch.
 */
 #include <SigFox.h>
 #include <ArduinoLowPower.h>

int ledPin = 10;                  // choose the pin for the LED - optional
int inputPin = 2;                 // choose the input pin (for PIR sensor)
int pirState = LOW;               // we start, assuming no motion detezcted
int val = 0;                      // variable for reading the pin status
int Count;                        // counter
String occupied = "";             // null the Sigfox string

const int sensorMin = 0;          // PIR LOW value for switch
const int sensorMax = 1;          // PIR HIGH value for switch

const unsigned long SEND_INTERVAL = 15UL * 60UL * 1000UL;  // (R) max 140 messages/day
unsigned long lastSend = 0;                                // (R)

void setup() {
  pinMode(ledPin, OUTPUT);        // declare LED as output - optional
  pinMode(inputPin, INPUT);       // declare sensor as input
  Count = 0;                      // zero the counter
  Serial.begin(9600);
  SigFox.debug();
  SigFox.begin();
    if (!SigFox.begin()) {
      Serial.println("Something is wrong, try rebooting device");
      SigFox.reset();
      while (1);                  // (R)
    }
  SigFox.end();                   // (R) standby until we need to send
}

void loop() {                                         // (R) whole loop()
  val = digitalRead(inputPin);    // read the PIR
  if (val == sensorMax) {
    digitalWrite(ledPin, HIGH);
    if (pirState == LOW) {        // new movement started
      Count++;
      Serial.print("Motion detected - count = ");
      Serial.println(Count);
      pirState = HIGH;
    }
  } else {
    digitalWrite(ledPin, LOW);
    if (pirState == HIGH) {       // movement ended
      Serial.println("Motion ended");
      pirState = LOW;
    }
  }

  if (millis() - lastSend >= SEND_INTERVAL) {
    occupied = String(Count);     // send the count as text (max 12 characters)
    SigFox.begin();
    delay(100);
    SigFox.status();
    delay(1);
    SigFox.beginPacket();
    SigFox.print(occupied);
    int ret = SigFox.endPacket(); // 0 = ok
    SigFox.end();
    Serial.println(ret == 0 ? "Sent " + occupied : "No transmission");
    Count = 0;
    lastSend = millis();
  }
  delay(50);
}
