#include <SPI.h>
#include <SD.h>

const int SD_CS = D2;

void setup() {
  Serial.begin(115200);
  delay(1000);

  if (!SD.begin(SD_CS)) {
    Serial.println("SD card NOT found - check wiring and card");
    return;
  }
  Serial.println("SD card found!");

  File file = SD.open("/test.txt", FILE_APPEND);
  if (file) {
    file.println("Hello from my dorm monitor!");
    file.close();
    Serial.println("Wrote to test.txt");
  } else {
    Serial.println("Could not open file");
  }
}

void loop() {
}
