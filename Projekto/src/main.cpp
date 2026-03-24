#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>

#define BME_CS   5
#define BME_SCK  18
#define BME_MISO 19
#define BME_MOSI 23

Adafruit_BME680 bme(BME_CS);

void setup() {
  Serial.begin(115200);
  delay(1000);

  SPI.begin(BME_SCK, BME_MISO, BME_MOSI, BME_CS);

  if (!bme.begin()) {
    Serial.println("BME680 not found!");
    while (1);
  }

  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setTemperatureOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_NONE);
  bme.setGasHeater(0, 0);
}

void loop() {
  if (!bme.performReading()) {
    Serial.println("Read failed");
    return;
  }

  Serial.print("Humidity: ");
  Serial.print(bme.humidity);
  Serial.println(" %");

  delay(2000);
}