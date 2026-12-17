/*
  First sketch - any MKR board (MKR WiFi 1010, MKR FOX 1200, ...)
  Blinks the on-board LED and counts on the Serial Monitor (9600 baud).
  Exercise 0 - "How to program an Arduino board"
*/

int counter = 0;                 // global variable: keeps its value between loops

void setup() {                   // runs once, after power-on or reset
  pinMode(LED_BUILTIN, OUTPUT);  // the small built-in LED on the board
  Serial.begin(9600);            // start the serial connection to the computer
  while (!Serial && millis() < 5000);  // wait max 5 s for the Serial Monitor
  Serial.println("Hello from my MKR board!");
}

void loop() {                    // runs again and again
  digitalWrite(LED_BUILTIN, HIGH);   // LED on
  delay(500);                        // wait 500 ms
  digitalWrite(LED_BUILTIN, LOW);    // LED off
  delay(500);

  counter = counter + 1;
  Serial.print("Blink number ");
  Serial.println(counter);

  if (counter % 10 == 0) {           // every 10th blink
    Serial.println("10 more blinks!");
  }
}
