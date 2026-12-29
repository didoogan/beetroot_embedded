#include <Arduino.h>

constexpr uint8_t BTN_PIN = 4;
constexpr uint32_t DEBOUNCE_MS = 50;

struct Button {
  const uint8_t PIN;
  volatile uint32_t triggeredTimes;
  uint32_t countedTimes;
  volatile bool pressed;
};

Button button{BTN_PIN, 0, 0, false};
volatile uint32_t lastEdgeMs = 0;

void IRAM_ATTR buttonISR(void *arg) {
  auto s = static_cast<Button *>(arg);
  s->triggeredTimes += 1;
  s->pressed = true;
  lastEdgeMs = millis();
}

void setup() {
  Serial.begin(115200);
  pinMode(button.PIN, INPUT_PULLDOWN);
  attachInterruptArg(button.PIN, buttonISR, &button, RISING);
}

void loop() {
  bool isBtnPressed = digitalRead(BTN_PIN);
  uint32_t now = millis();
  bool readyToCheck = (now - lastEdgeMs) > DEBOUNCE_MS;

  if (button.pressed && readyToCheck) {
    if (isBtnPressed) {
      button.countedTimes += 1;
      Serial.printf("Button has been triggered %" PRIu32 " times, and counted %" PRIu32 " times\n",
                    button.triggeredTimes, button.countedTimes);
    }
    button.pressed = false;
  }
}
