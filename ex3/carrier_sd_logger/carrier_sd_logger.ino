/*
  Workshop 3 - MKR WiFi 1010 + MKR IoT Carrier (Rev1): log all sensors to the SD card
  Button 0 = start logging, button 4 = stop. The file log-0000.csv can be opened in Excel.
  Exercise 3ab, slides "Step 1: Includes, variables", "Void setup .... Step 2",
  "void loop... depends on counting mode.. Step 3"
  by Jim Sheridan 2021-2027

  Lines marked (R) are not visible on the slides and were reconstructed -
  compare them with your own sketch.
*/

// ---- Step 1: includes and variables ----
#include <Arduino_MKRIoTCarrier.h>
MKRIoTCarrier carrier;

//This boolean is used to toggle between "counting" and "not counting" mode
bool counting_mode = false;

// variables
float temperature = 0;
float humidity = 0;
float pressure = 0;
int light = 0;
int r, g, b;

//Buttons - setting viable thresholds
int threshold = 700;
int threshold_btn_0 = 530;
int threshold_btn_1 = 600;
int threshold_btn_2 = 700;
int threshold_btn_3 = 550;
int threshold_btn_4 = 550;


// gyroscope
float Gx, Gy, Gz;

//accelerometer
float Ax, Ay, Az;

//track how many measurements have been made
int counter = 0;

// file object
File dataFile;

// ---- Step 2: setup ----
void setup() {
  Serial.begin(9600);

  //Initialize the IoT carrier and output any errors in the serial monitor
  //carrier.withCase(); //only with enclosure
  carrier.begin();
  carrier.Buttons.update();
  carrier.display.setRotation(0);

  // init SD card
  if (!SD.begin(SD_CS)) {

    carrier.display.setTextSize(0);
    carrier.display.setCursor(35, 70);
    carrier.display.print("SD card failed");
    carrier.display.setCursor(45, 110);
    carrier.display.print("to initialise");
    while (1);
  }
  carrier.display.setRotation(0);
  // init the logfile
  dataFile = SD.open("log-0000.csv", FILE_WRITE);
  delay(1000);

  // init the CSV file with headers
  dataFile.println("temperature,humidity,pressure,light,Ax,Ay,Az,Gx,Gy,Gz");

  // close the file
  dataFile.close();
  delay(100);

}

// ---- Step 3: loop ----
void loop() {
  // init the logfile
  dataFile = SD.open("log-0000.csv", FILE_WRITE);

  carrier.display.setRotation(2);

  // read the sensors values
  temperature = carrier.Env.readTemperature();
  humidity = carrier.Env.readHumidity();
  pressure = carrier.Pressure.readPressure();

  while (!carrier.Light.colorAvailable()) {
    delay(5);
  }
  carrier.Light.readColor(r, g, b, light);

  // read the IMU values
  carrier.IMUmodule.readAcceleration(Ax, Ay, Az);
  carrier.IMUmodule.readGyroscope(Gx, Gy, Gz);

 // counting_mode = true; //just for debug

  //If we press button 0, counting_mode changes to true

 // Do analog read (onTouchDown seems to have issues)
 if (analogRead(0) > threshold_btn_0){
    counting_mode = true;
    delay(500);
  }

  //If we press button 4, counting_mode changes to false
 if (analogRead(4) > threshold_btn_4){
    counting_mode = false;
    delay(500);
  }

  if (counting_mode) {                       // (R) from here to the end of loop()
    counter++;

    // write one CSV row - same order as the header
    dataFile.print(temperature); dataFile.print(",");
    dataFile.print(humidity);    dataFile.print(",");
    dataFile.print(pressure);    dataFile.print(",");
    dataFile.print(light);       dataFile.print(",");
    dataFile.print(Ax);          dataFile.print(",");
    dataFile.print(Ay);          dataFile.print(",");
    dataFile.print(Az);          dataFile.print(",");
    dataFile.print(Gx);          dataFile.print(",");
    dataFile.print(Gy);          dataFile.print(",");
    dataFile.println(Gz);

    carrier.display.fillScreen(ST77XX_GREEN);
    carrier.display.setTextColor(ST77XX_WHITE);
    carrier.display.setTextSize(3);
    carrier.display.setCursor(40, 100);
    carrier.display.print("Rows: ");
    carrier.display.print(counter);
  } else {
    carrier.display.fillScreen(ST77XX_RED);
    carrier.display.setTextColor(ST77XX_WHITE);
    carrier.display.setTextSize(2);
    carrier.display.setCursor(30, 60);
    carrier.display.print("Start (btn 0)");
    carrier.display.setCursor(30, 150);
    carrier.display.print("Stop  (btn 4)");
  }

  // close the file so the data is saved
  dataFile.close();
  delay(1000);
}
