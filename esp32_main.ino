#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <RTClib.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BMP280.h>
#include <DHT.h>
#include <Keypad_I2C.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
#define BMP_ADDR 0x76

#define DHTPIN 4
#define DHTTYPE DHT22
#define SOIL_PIN 34
#define LDR_PIN 35
#define SD_CS 5
#define KEYPAD_ADDR 0x20

DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_BMP280 bmp;
RTC_DS3231 rtc;
File dataFile;

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {0,1,2,3};
byte colPins[COLS] = {4,5,6,7};
Keypad_I2C I2C_Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS, KEYPAD_ADDR, PCF8574);

// status flags
bool rtcOK = false;
bool bmpOK = false;
bool sdOK = false;
bool dhtOK = true;

int screenIndex = 0;
unsigned long lastLog = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  dht.begin();

  // OLED setup
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("❌ OLED not found!");
    while (1);
  }
  displayMsg("Initializing...");

  // RTC setup
  if (rtc.begin()) {
    rtcOK = true;
  } else {
    Serial.println("❌ RTC not found!");
    displayMsg("RTC ERROR!");
  }

  // BMP280 setup
  if (bmp.begin(BMP_ADDR)) {
    bmpOK = true;
  } else {
    Serial.println("❌ BMP280 not found!");
    displayMsg("BMP280 ERROR!");
  }

  // SD card setup
  SPI.begin(18, 19, 23, SD_CS);
  if (SD.begin(SD_CS)) {
    sdOK = true;
  } else {
    Serial.println("❌ SD Card Mount Failed!");
    displayMsg("SD ERROR!");
  }

  // Keypad
  I2C_Keypad.begin();

  delay(1500);
  displayMsg("System Ready!");
  delay(1000);
}

void loop() {
  char key = I2C_Keypad.getKey();
  if (key && key >= '0' && key <= '4') screenIndex = key - '0';

  DateTime now = rtcOK ? rtc.now() : DateTime(0,0,0,0,0,0);
  float tempDHT = dht.readTemperature();
  float humDHT  = dht.readHumidity();
  int soil = analogRead(SOIL_PIN);
  int ldr = analogRead(LDR_PIN);
  float tempBMP = bmpOK ? bmp.readTemperature() : NAN;
  float pressure = bmpOK ? bmp.readPressure() / 100.0F : NAN;

  if (isnan(tempDHT) || isnan(humDHT)) {
    dhtOK = false;
  } else {
    dhtOK = true;
  }

  char timeStr[20];
  if (rtcOK)
    sprintf(timeStr, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());
  else
    sprintf(timeStr, "--:--:--");

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(timeStr);

  switch (screenIndex) {
    case 0:
      display.setCursor(0, 20);
      if (dhtOK) {
        display.printf("Temp: %.1f C\nHum:  %.1f %%", tempDHT, humDHT);
      } else {
        display.println("DHT ERROR!");
      }
      break;

    case 1:
      display.setCursor(0, 20);
      display.printf("Soil: %d\nLDR: %d", soil, ldr);
      break;

    case 2:
      display.setCursor(0, 20);
      if (bmpOK) {
        display.printf("BMP T: %.1f C\nPres: %.1f hPa", tempBMP, pressure);
      } else {
        display.println("BMP ERROR!");
      }
      break;

    case 3:
      display.setCursor(0, 20);
      if (!sdOK) display.println("SD ERROR!");
      else display.println("Logging data...");
      break;

    case 4:
      display.setCursor(0, 20);
      display.println("System Status:");
      display.printf("RTC: %s\nSD:  %s\nBMP: %s\nDHT: %s",
        rtcOK ? "OK" : "ERR",
        sdOK ? "OK" : "ERR",
        bmpOK ? "OK" : "ERR",
        dhtOK ? "OK" : "ERR");
      break;
  }
  display.display();

  // Log data every 10 seconds if SD works
  if (millis() - lastLog > 10000 && sdOK) {
    lastLog = millis();
    logToSD(now, tempDHT, humDHT, soil, ldr, tempBMP, pressure);
  }
}

void logToSD(DateTime now, float tDHT, float hDHT, int soil, int ldr, float tBMP, float pres) {
  dataFile = SD.open("/env_log.txt", FILE_APPEND);
  if (dataFile) {
    dataFile.printf("%04d-%02d-%02d %02d:%02d:%02d,%.2f,%.2f,%d,%d,%.2f,%.2f\n",
                    now.year(), now.month(), now.day(),
                    now.hour(), now.minute(), now.second(),
                    tDHT, hDHT, soil, ldr, tBMP, pres);
    dataFile.close();
    Serial.println("✅ Data logged.");
  } else {
    Serial.println("❌ Failed to write SD!");
    sdOK = false;
  }
}

void displayMsg(const char *msg) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 20);
  display.print(msg);
  display.display();
}