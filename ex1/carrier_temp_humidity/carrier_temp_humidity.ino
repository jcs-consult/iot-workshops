/*
  Workshop 1 - MKR WiFi 1010 + MKR IoT Carrier (Rev1)
  Temperature and humidity on the Serial Monitor and on the carrier display.
  Touch button 0 shows temperature, touch button 1 shows humidity.

  Exercise 1ab, steps 1-6 (slides "Build the code ... (IoT Carrier)" to "Final sketch and testing")
  by Jim Sheridan 2021-2027
*/

// ---- Step 1: library, carrier object and variables ----
#include <Arduino_MKRIoTCarrier.h>
MKRIoTCarrier carrier;

float temperature = 0;
float humidity = 0;

// ---- Step 5: variables to calibrate the sensitivity of the touch buttons ----
int threshold = 700;
int threshold_btn_0 = 530;
int threshold_btn_1 = 600;
int threshold_btn_2 = 700;
int threshold_btn_3 = 550;
int threshold_btn_4 = 550;

// ---- Step 2: setup ----
void setup() {
  Serial.begin(9600);
  //Wait to open the Serial monitor to start the program and see details on errors

  //Set if it has the Enclosure mounted
  //carrier.withCase(); //only with enclosure
  //Initialize the IoT carrier and output any errors in the serial monitor
  carrier.begin();
  //Initialize buttons with threshold values
  Serial.println(threshold);
  Serial.println(threshold_btn_0);
}

// ---- Step 3 + 6: loop ----
void loop() {
  // read the sensor values
  temperature = carrier.Env.readTemperature();
  humidity = carrier.Env.readHumidity();

  //Update touch buttons
  carrier.Buttons.update();

  // print each of the sensor values in the Monitor
  Serial.print("Temperature = ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Humidity = ");
  Serial.print(humidity);
  Serial.println(" %");

  //function to display values on OLED display
  if (analogRead(0) > threshold_btn_0)
  {
    displayTemperature();
  }

  if (analogRead(1) > threshold_btn_1) {
    displayHumidity();
  }
}

// ---- Step 4: functions to be called from void loop ----
void displayTemperature() {
  //configuring display, setting background color, text size and text color
  carrier.display.fillScreen(ST77XX_RED); //red background
  carrier.display.setTextColor(ST77XX_WHITE); //white text
  carrier.display.setTextSize(4); //medium sized text

  carrier.display.setCursor(30, 50); //sets position for displaying (Text)
  carrier.display.print("Temp: ");
  //carrier.display.setTextSize(4); //decreasing text size
  carrier.display.setCursor(40, 120); //sets new position for displaying (x and y)
  carrier.display.print(temperature);
  carrier.display.print(" C");
}

void displayHumidity() {
  //configuring display, setting background color, text size and text color
  carrier.display.fillScreen(ST77XX_BLUE); //blue background
  carrier.display.setTextColor(ST77XX_WHITE); //white text
  carrier.display.setTextSize(4); //medium sized text

  carrier.display.setCursor(30, 50); //sets position for displaying (Text)
  carrier.display.print("Humi: ");
  carrier.display.setCursor(40, 120); //sets new position for displaying (x and y)
  carrier.display.print(humidity);
  carrier.display.println(" %");
}
