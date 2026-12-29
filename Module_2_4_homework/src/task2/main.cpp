#include <Arduino.h>
#include <cstdint>

constexpr uint8_t BTN_PIN = 4;
constexpr uint8_t DEBOUNCE_MS = 50;
constexpr uint32_t TIMER_FREQ_HZ = 1'000'000;
constexpr uint32_t TICK_RATE_HZ = 1'000;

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

  pinMode(button.PIN, INPUT_PULLDOWN);

  attachInterruptArg(button.PIN, buttonISR, &button, RISING);

  timer = timerBegin(TIMER_FREQ_HZ);
  timerAttachInterrupt(timer, &incrementTicksCounts);
  timerAlarm(timer, TIMER_FREQ_HZ / TICK_RATE_HZ, true, 0);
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
