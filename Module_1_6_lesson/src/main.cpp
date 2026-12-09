#include <Arduino.h>

constexpr uint8_t LDR_PIN = 6;
constexpr uint8_t LED_PIN = 48;
constexpr uint8_t RES = 12;

constexpr float ALPHA = 0.2f;
float emaMv = 0.0f;
bool hasReading = false;

void setup() {
  Serial.begin(115200);
  analogReadResolution(RES);
  analogSetPinAttenuation(LDR_PIN, ADC_11db);
  delay(500);
}

void loop() {
    float readingMv = analogReadMilliVolts(LDR_PIN);

    if (!hasReading) {
        emaMv = readingMv;
        hasReading = true;
    } else {
        emaMv = (ALPHA * readingMv) + ((1.0f - ALPHA) * emaMv);
    }

    Serial.print("Raw mV: ");
    Serial.print(readingMv, 0);
    Serial.print(" | Smoothed mV: ");
    Serial.println(emaMv, 1);
    delay(50);
}