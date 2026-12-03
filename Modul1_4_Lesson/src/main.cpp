#include <Arduino.h>

constexpr uint8_t LED = 48;
constexpr uint8_t BUTTON_PIN = 16;
constexpr uint8_t PT_PIN = 4;
constexpr uint8_t RES = 8;


void setup() {
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    analogReadResolution(RES);
    Serial.println("Setup success!");
}

void loop() {
    int buttonState = digitalRead(BUTTON_PIN);
    uint8_t pt_pin_value = analogRead(PT_PIN);

    Serial.println("Button state:");
    Serial.println(buttonState);
    Serial.println("Pot state:");
    Serial.println(pt_pin_value);

    rgbLedWrite(LED, pt_pin_value, 0, 0);
    delay(500);
}