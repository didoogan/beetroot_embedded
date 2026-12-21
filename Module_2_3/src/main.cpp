#include <Arduino.h>

struct Led {
  const uint8_t pin;
  const uint16_t timeout;
  uint32_t lastCheck;
  bool state;
};

Led leds[] = {
    Led{2, 200, 0, false},
    Led{15, 500, 0, false},
    Led{16, 1000, 0, false},
};

constexpr uint8_t LEDS_COUNT = std::size(leds);

void initLeds() {
  uint32_t now = millis();
  for (uint8_t i = 0; i < LEDS_COUNT; i++) {
    pinMode(leds[i].pin, OUTPUT);
    leds[i].lastCheck = now;
  }
}

void updateLed(Led *led, uint32_t now) {
  if (now - led->lastCheck >= led->timeout) {
    led->lastCheck = now;
    led->state = !led->state;
    digitalWrite(led->pin, led->state);
  }
}
void setup() {
  initLeds();
}

void loop() {
  uint32_t now = millis();
  for (uint8_t i = 0; i < LEDS_COUNT; i++) {
    updateLed(&leds[i], now);
  }
}
