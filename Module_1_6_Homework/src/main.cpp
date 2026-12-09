#include <Arduino.h>

constexpr uint8_t LDR_PIN = 6;
constexpr uint8_t RES = 12;

void setup() {
  Serial.begin(115200);
  analogReadResolution(RES);
  delay(500);
}

uint32_t calculateMiliVolts(int adcValue, uint8_t resolution) {
  return (uint32_t)adcValue * 3100 / ((1u << resolution) - 1);
}

void loop() {
    int rawValue = analogRead(LDR_PIN);
    int rawMiliVolts = analogReadMilliVolts(LDR_PIN);
    uint32_t calculatedMiliVolts = calculateMiliVolts(rawValue, RES);
    Serial.print("Normalized LDR value: ");
    Serial.println(rawValue);
    Serial.print("Raw LDR value (V): ");
    Serial.println(rawMiliVolts * 0.001);

    Serial.print("Calculated voltage (V): ");
    Serial.println(calculatedMiliVolts * 0.001);

    Serial.print("Tolerance: ");
    Serial.print(float(rawMiliVolts) / float(calculatedMiliVolts) * 10.0);
    Serial.print(" %");
    delay(300);
}