#include <IOXhop_FirebaseESP32.h>
#include <Wire.h>
#include <SFE_BMP180.h>  // Include the BMP180 library
#include "MAX30100_PulseOximeter.h"
#include <LiquidCrystal_I2C_Hangul.h>
#include <TinyGPS++.h>
// Initialize LCD
LiquidCrystal_I2C_Hangul lcd(0x27, 16, 2);

SFE_BMP180 bmp180;
double T, P;

#define REPORTING_PERIOD_MS 1000
uint32_t tsLastReport = 0;
float BPM = 0;
float SPO2 = 0;
PulseOximeter pox;

#define FIREBASE_HOST "heartattack-e5f53-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "Z007GeTIPW0GnhyWN72dqOJLrTXbMo4PHrerrQEt"
#define WIFI_SSID "PANDA"
#define WIFI_PASSWORD "moon180305"

TinyGPSPlus gps;
volatile float minutes, seconds;
volatile int degree, secs, mins;
double lat_val, lng_val;
float latt = 13.351981242251787;
float longg = 77.72792690160612;


const int buzzer = 13;

struct Button {
  const uint8_t PIN;
  bool pressed;
};

Button button1 = {19,  false};

void IRAM_ATTR isr1() {
  button1.pressed = true;
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600);
  pinMode(buzzer, OUTPUT);
  delay(200);
  // Connect to WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to ");
  Serial.print(WIFI_SSID);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.print("Connected to ");
  Serial.println(WIFI_SSID);
  Serial.print("IP Address is : ");
  Serial.println(WiFi.localIP());
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  delay(200);
  buzzeron();
  // Initialize I2C.
  Wire.begin();

  lcd.init();
  lcd.setBacklight(255);
  lcd.setCursor(0, 0);
  lcd.print("WELCOME");
  delay(2000);

  // Initialize BMP180 sensor
  bool success = bmp180.begin();
  if (success) {
    Serial.println("BMP180 init success");
  } else {
    Serial.println("BMP180 init Failed");
  }
  delay(1000);
  // Initialize Pulse Oximeter
  initMax30100();
  delay(2000);
  pinMode(buzzer, OUTPUT);
  buzzeron();
  
  pinMode(button1.PIN, INPUT_PULLUP);
  attachInterrupt(button1.PIN, isr1, FALLING);
  delay(200);
}



void initMax30100() {
  if (!pox.begin()) {
    Serial.println("MAX FAILED");
    //  for (;;);
  } else {
    Serial.println("MAX SUCCESS");
  }

  // The default current for the IR LED is 50mA and it could be changed
  //   by uncommenting the following line. Check MAX30100_Registers.h for all the
  //   available options.
  pox.setIRLedCurrent(MAX30100_LED_CURR_7_6MA);

  // Register a callback for the beat detection
  pox.setOnBeatDetectedCallback(onBeatDetected);
}

void maxread1() {

  float temp = 0;
  float offset = 0;
  float ratio = 20651.94;
  int av_times = 10;
  int thres = 0;
  int de = av_times - thres - 1;

  if (!pox.begin()) {
    Serial.println("Max FAILED");

  } else {
    Serial.println("Max SUCCESS");
  }
  //  lcd.clear();
  //  lcd.setCursor(0, 0);
  //  lcd.print("MAX Reading..");
  //  //delay(500);

  //Serial.print("Measuring...");
  for (int i = 0; i < av_times; i++) {
    pox.update();
    float tmp1 = pox.getHeartRate();
    float tmp2 = pox.getSpO2();
    // float tmp3 = pox.getTemperature();
    if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
      // Serial.print(av_times - i);
      //Serial.print("..");
      if (i > thres) {
        BPM += tmp1;
        SPO2 += tmp2;
        //temp += tmp3;
      }
      tsLastReport = millis();
    } else
      i--;
  }
  Serial.println("SUCCESS");
  BPM /= de;
  SPO2 /= de;
  // temp /= de;

  //



  BPM = BPM * 3;

  if (BPM < 5) {
    BPM = 0;
  }
  else if (BPM > 5 && BPM < 15)
  {
    BPM = BPM * 5;
  }
  else if (BPM > 15 && BPM < 25)
  {
    BPM = BPM * 3;
  }


  if (SPO2 <= 20) {
    SPO2 = SPO2 * 5;
  }
  else if (SPO2 > 20 && SPO2 <= 35)
  {
    SPO2 = SPO2 * 4.5;
  }
  else if (SPO2 > 35 && SPO2 <= 50)
  {
    SPO2 = SPO2 * 2.5;
  }
  else if (SPO2 > 50 && SPO2 <= 65)
  {
    SPO2 = SPO2 * 1.8 ;
  }
  else if (SPO2 > 65 && SPO2 <= 85)
  {
    SPO2 = SPO2 * 1.4 ;
  }
  else if (SPO2 > 85 && SPO2 < 100) {
    SPO2 = 99;
  }

  if (SPO2 > 100) {
    SPO2 = 99;
  }
  Serial.print("Heart Rate: ");
  Serial.print(BPM, 1);
  Serial.print(" bpm | ");

  Firebase.setFloat("BPM", int(BPM));
  delay(200);

  SPO2 = SPO2 * 0.99;

  Serial.print("SPO2: ");
  Serial.print(SPO2, 1);
  Serial.println("% | ");

  Firebase.setFloat("SPO2", SPO2);
  delay(200);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("BPM:");
  lcd.print(int(BPM));
  lcd.setCursor(7, 0);
  lcd.print("SPO2:");
  lcd.print(int(SPO2));
  delay(500);
  if (BPM > 90)
  {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("HIGH BPM");
    delay(500);
    Firebase.setFloat("bpmflag", 1);
    delay(200);
    Firebase.setFloat("bpmflag", 0);
    delay(200);
  }

}

void onBeatDetected() {
  Serial.println("Beat!");
}

void readtemp() {
  char status;
  bool success = false;

  status = bmp180.startTemperature();

  if (status != 0) {
    delay(1000);
    status = bmp180.getTemperature(T);

    if (status != 0) {
      status = bmp180.startPressure(3);

      if (status != 0) {
        delay(status);
        status = bmp180.getPressure(P, T);

        if (status != 0) {
          //Serial.print("Pressure: ");
          P = P / 10;
          //          Serial.print(P);
          //          Serial.println(" hPa");
          //          Firebase.setFloat("Pressure", P);
          //          delay(200);
          Serial.print("Temperature: ");
          Serial.print(T);
          Serial.println(" C");
          Firebase.setFloat("Temp", T);
          delay(200);
          lcd.setCursor(0, 1);
          lcd.print("Temp:");
          lcd.print(T);
          delay(500);

        }
      }
    }
  }
}

void gpslocation()
{
  Serial.println("*****");
  smartDelay(100);
  unsigned long start;

  bool loc_valid, alt_valid, time_valid;
  lat_val = gps.location.lat();
  loc_valid = gps.location.isValid();
  lng_val = gps.location.lng();

  if (!loc_valid)
  {
    Serial.print("Latitude : ");
    Serial.println(latt, 6);

    Serial.print("Longitude : ");
    Serial.println(longg, 6);
    Firebase.setFloat("Lat", latt);
    delay(200);
    Firebase.setFloat("Long", longg);
    delay(200);
    char buffer1[10]; // Buffer to hold the formatted string
    dtostrf(latt, 8, 6, buffer1);
    char buffer2[10]; // Buffer to hold the formatted string
    dtostrf(longg, 8, 6, buffer2);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("LAT:");
    lcd.setCursor(5, 0);
    lcd.print(buffer1);
    lcd.setCursor(0, 1);
    lcd.print("LNG:");
    lcd.setCursor(5, 1);
    lcd.print(buffer2);
    delay(500);

  }
  else
  {
    DegMinSec(lat_val);
    Serial.print("Latitude in Decimal Degrees : ");
    Serial.println(lat_val, 6);

    Firebase.setFloat("Lat", lat_val);
    delay(200);
    Serial.print("Longitude in Decimal Degrees : ");
    Serial.println(lng_val, 6);
    Firebase.setFloat("Long", lng_val);
    delay(200);
    char buffer1[10]; // Buffer to hold the formatted string
    dtostrf(lat_val, 8, 6, buffer1);
    char buffer2[10]; // Buffer to hold the formatted string
    dtostrf(lng_val, 8, 6, buffer2);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("LAT:");
    lcd.setCursor(5, 0);
    lcd.print(buffer1);
    lcd.setCursor(0, 1);
    lcd.print("LNG:");
    lcd.setCursor(5, 1);
    lcd.print(buffer2);
    delay(500);
  }
  delay(300);
}

static void smartDelay(unsigned long ms)
{
  unsigned long start = millis();
  do
  {
    while (Serial2.available())  /* Encode data read from GPS while data is available on serial port */
      gps.encode(Serial2.read());
    /* Encode basically is used to parse the string received by the GPS and to store it in a buffer so that information can be extracted from it */
  } while (millis() - start < ms);
}

void DegMinSec( double tot_val)   /* Convert data in decimal degrees into degrees minutes seconds form */
{
  degree = (int)tot_val;
  minutes = tot_val - degree;
  seconds = 60 * minutes;
  minutes = (int)seconds;
  mins = (int)minutes;
  seconds = seconds - minutes;
  seconds = 60 * seconds;
  secs = (int)seconds;
}

void buzzeron()
{
  digitalWrite(buzzer, HIGH);
  delay(1000);
  digitalWrite(buzzer, LOW);
  delay(100);
}



void loop()
{
  if (button1.pressed)
  {
    digitalWrite(buzzer, HIGH);
    Serial.println("EMERGENCY" );
    buzzeron();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("EMERGENCY");
    delay(500);
    Firebase.setFloat("emflag", 1);
    delay(200);
    Firebase.setFloat("emflag", 0);
    delay(200);
    button1.pressed = false;
    delay(2000);

  }
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Hold Your Thumb");
  delay(200);
  maxread1();
  readtemp();
  gpslocation();

}
