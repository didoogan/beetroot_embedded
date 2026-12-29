#include "esp32-hal-gpio.h"
#include <Arduino.h>

constexpr uint8_t BTN_PIN = 4;
constexpr uint8_t DEBOUNCE_MS = 50;

struct Button {
  const uint8_t PIN;
  volatile uint32_t triggeredTimes;
  volatile uint32_t countedTimes;
  volatile bool pressed;
};

Button button{BTN_PIN, 0, 0, false};
hw_timer_t *timer = nullptr;
volatile uint32_t ticksCounter = 0;

void IRAM_ATTR incrementTicksCounts() {
  ticksCounter += 1;
}

void IRAM_ATTR buttonISR(void *arg) {
  auto s = static_cast<Button *>(arg);
  s->triggeredTimes += 1;
  s->pressed = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(button.PIN, INPUT_PULLUP);

  attachInterruptArg(button.PIN, buttonISR, &button, FALLING);

  timer = timerBegin(1000000);
  timerAttachInterrupt(timer, &incrementTicksCounts);
  timerAlarm(timer, 1000000 / 1000, true, 0);
}

void loop() {
  if (button.pressed) {
    if (ticksCounter >= DEBOUNCE_MS) {
      button.countedTimes += 1;
      ticksCounter = 0;
      Serial.printf("Button has been triggered %" PRIu32 " times, and counted %" PRIu32 " times\n",
                    button.triggeredTimes, button.countedTimes);
    }
    button.pressed = false;
  }
}
