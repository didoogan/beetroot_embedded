#include <Arduino.h>

constexpr uint8_t LED = 48;
constexpr uint8_t BREADBOARD_LED = 4;
constexpr uint32_t FREQ = 5000;
constexpr uint8_t RES = 8;

void setup() {
    Serial.begin(115200);

    pinMode(BREADBOARD_LED, OUTPUT);
    Serial.println("Setup completed!");
    ledcAttach(BREADBOARD_LED, FREQ, RES);
}

void loop() {
    rgbLedWrite(LED, 255, 0, 0);
    delay(500);
    rgbLedWrite(LED, 0, 255, 0);
    delay(500);
    rgbLedWrite(LED, 0, 0, 255);
    delay(500);
    rgbLedWrite(LED, 0, 0, 0);
    for (uint8_t i = 0; i < 255; ++i){ ledcWrite(BREADBOARD_LED, i); delay(5); }
    for (uint8_t i = 255; i > 0; --i){ ledcWrite(BREADBOARD_LED, i); delay(5); }
    delay(500);
}