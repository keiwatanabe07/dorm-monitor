#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <RTClib.h>
#include <BH1750.h>
#include <SensirionI2cScd4x.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- Settings ----------
const int SD_CS = D2;                       // SD card "chip select" pin
const char* LOG_FILE = "/log.csv";          // file name on the SD card
const unsigned long LOG_INTERVAL = 30000;   // save every 30 seconds

// ---------- Parts ----------
BH1750 lightMeter;
SensirionI2cScd4x co2Sensor;
RTC_DS3231 rtc;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

bool sdReady = false;
unsigned long lastLog = 0;

// Show a short message on the screen
void showMessage(const char* msg) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(msg);
  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin();

  // Screen
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  showMessage("Starting up...");

  // Clock
  rtc.begin();
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  // Sensors
  lightMeter.begin();
  co2Sensor.begin(Wire, SCD41_I2C_ADDR_62);
  co2Sensor.stopPeriodicMeasurement();
  co2Sensor.startPeriodicMeasurement();

  // SD card: write the column names if the file is new
  sdReady = SD.begin(SD_CS);
  if (sdReady && !SD.exists(LOG_FILE)) {
    File file = SD.open(LOG_FILE, FILE_WRITE);
    if (file) {
      file.println("timestamp,co2_ppm,temp_c,humidity_pct,light_lux");
      file.close();
    }
  }
  if (!sdReady) {
    Serial.println("SD card NOT found - not saving data");
  }

  Serial.println("timestamp,co2_ppm,temp_c,humidity_pct,light_lux");
}

void loop() {
  delay(5000);

  // Wait for a new CO2 reading
  bool dataReady = false;
  co2Sensor.getDataReadyStatus(dataReady);
  if (!dataReady) return;

  // Read all sensors
  uint16_t co2 = 0;
  float tempC = 0;
  float humidity = 0;
  if (co2Sensor.readMeasurement(co2, tempC, humidity) != 0) return;
  float lux = lightMeter.readLightLevel();

  // Get the time
  DateTime now = rtc.now();
  char timestamp[20];
  sprintf(timestamp, "%04d-%02d-%02d %02d:%02d:%02d",
          now.year(), now.month(), now.day(),
          now.hour(), now.minute(), now.second());

  // ---------- Update the screen (every reading) ----------
  display.clearDisplay();

  display.setTextSize(2);                // big CO2 in the yellow strip
  display.setCursor(0, 0);
  display.print("CO2 ");
  display.print(co2);

  display.setTextSize(1);                // time in the top-right corner
  display.setCursor(98, 0);
  char clockText[6];
  sprintf(clockText, "%02d:%02d", now.hour(), now.minute());
  display.print(clockText);
  if (!sdReady) {
    display.setCursor(98, 8);
    display.print("noSD");
  }

  display.setCursor(0, 22);
  display.print("Temp:     ");
  display.print(tempC, 1);
  display.println(" C");

  display.setCursor(0, 36);
  display.print("Humidity: ");
  display.print(humidity, 1);
  display.println(" %");

  display.setCursor(0, 50);
  display.print("Light:    ");
  display.print(lux, 0);
  display.println(" lux");

  display.display();

  // ---------- Save data (every 30 seconds) ----------
  if (lastLog == 0 || millis() - lastLog >= LOG_INTERVAL) {
    lastLog = millis();

    char line[80];
    snprintf(line, sizeof(line), "%s,%u,%.1f,%.1f,%.0f",
             timestamp, co2, tempC, humidity, lux);

    Serial.println(line);

    if (sdReady) {
      File file = SD.open(LOG_FILE, FILE_APPEND);
      if (file) {
        file.println(line);
        file.close();
      }
    }
  }
}
