#include <Arduino.h>

constexpr uint8_t BTN_PIN = 4;

struct Button {
  const uint8_t PIN;
  volatile uint32_t triggeredTimes;
  volatile uint32_t countedTimes;
  volatile bool pressed;
};

Button button{BTN_PIN, 0, 0, false};

void IRAM_ATTR buttonISR(void *arg) {
  auto s = static_cast<Button *>(arg);
  s->triggeredTimes += 1;
  s->pressed = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(button.PIN, INPUT_PULLDOWN);
  attachInterruptArg(button.PIN, buttonISR, &button, FALLING);
}

void loop() {
  if (button.pressed) {
    Serial.printf("Button has been triggered %" PRIu32 " times\n", button.triggeredTimes);
    button.pressed = false;
  }
}