#include <Wire.h>
#include <BH1750.h>
#include <SensirionI2cScd4x.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

BH1750 lightMeter;
SensirionI2cScd4x co2Sensor;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Screen NOT found - check wiring");
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Starting up...");
  display.display();

  lightMeter.begin();
  co2Sensor.begin(Wire, SCD41_I2C_ADDR_62);
  co2Sensor.stopPeriodicMeasurement();
  co2Sensor.startPeriodicMeasurement();

  Serial.println("co2_ppm,temp_c,humidity_pct,light_lux");
}

void loop() {
  delay(5000);

  bool dataReady = false;
  co2Sensor.getDataReadyStatus(dataReady);
  if (!dataReady) return;

  uint16_t co2 = 0;
  float tempC = 0;
  float humidity = 0;
  if (co2Sensor.readMeasurement(co2, tempC, humidity) != 0) return;
  float lux = lightMeter.readLightLevel();

  // Send to the computer
  Serial.print(co2);         Serial.print(",");
  Serial.print(tempC, 1);    Serial.print(",");
  Serial.print(humidity, 1); Serial.print(",");
  Serial.println(lux, 0);

  // Show on the screen
  display.clearDisplay();

  display.setTextSize(2);        // big text in the yellow strip
  display.setCursor(0, 0);
  display.print("CO2 ");
  display.print(co2);

  display.setTextSize(1);        // smaller text below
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
}
