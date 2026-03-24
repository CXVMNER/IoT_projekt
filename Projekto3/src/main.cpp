#include <Arduino.h>

#define LIGHT_PIN 34

void setup() {
  Serial.begin(115200);
}

void loop() {
  int light = analogRead(LIGHT_PIN);

  Serial.print("Light level: ");
  Serial.println(light); // raw 0–4095

  delay(2000);
}