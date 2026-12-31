#include <Wire.h>
#include <BH1750.h>
#include <SensirionI2cScd4x.h>

BH1750 lightMeter;
SensirionI2cScd4x co2Sensor;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin();

  if (!lightMeter.begin()) {
    Serial.println("Light sensor NOT found - check wiring");
  }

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
  if (co2Sensor.readMeasurement(co2, tempC, humidity) != 0) {
    Serial.println("CO2 read error");
    return;
  }

  float lux = lightMeter.readLightLevel();

  Serial.print(co2);         Serial.print(",");
  Serial.print(tempC, 1);    Serial.print(",");
  Serial.print(humidity, 1); Serial.print(",");
  Serial.println(lux, 0);
}
