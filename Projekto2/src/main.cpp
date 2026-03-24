#include <Wire.h>
#include <Arduino.h>
#define TMP102_ADDR 0x48

void setup() {
  Serial.begin(115200);
  Wire.begin(); // SDA = 21, SCL = 22 by default on ESP32
}

void loop() {
  Wire.beginTransmission(TMP102_ADDR);
  Wire.write(0x00); // temperature register
  Wire.endTransmission();

  Wire.requestFrom(TMP102_ADDR, 2);

  if (Wire.available() == 2) {
    int msb = Wire.read();
    int lsb = Wire.read();

    int tempRaw = (msb << 4) | (lsb >> 4);

    if (tempRaw & 0x800) { // negative temperature
      tempRaw |= 0xF000;
    }

    float temperature = tempRaw * 0.0625;

    Serial.print("Temperature: ");
    Serial.println(temperature);
  }

  delay(1000);
}