#include "config.h"
#include <Arduino.h>

enum class LedState : uint8_t { ON, OFF };

class Led {
  const uint8_t m_pin;
  LedState m_state = LedState::OFF;

public:
  explicit constexpr Led(uint8_t pin) : m_pin(pin) {}

  void init() {
    pinMode(m_pin, OUTPUT);
    set(LedState::OFF);
  }

  void set(LedState state) {
    digitalWrite(m_pin, state == LedState::ON ? HIGH : LOW);
    m_state = state;
  }

  void toggle() {
    set(getState() == LedState::OFF ? LedState::ON : LedState::OFF);
  }

  LedState getState() const {
    return m_state;
  }
};

static Led led{Config::LED_PIN};

void setup() {
  led.init();
  Serial.begin(Config::SERIAL_BAUD_RATE);
}

void loop() {
  static uint32_t lastToggleMs = 0;
  uint32_t now = millis();
  if (now - lastToggleMs >= Config::BLINK_INTERVAL_MS) {
    lastToggleMs = now;
    led.toggle();
  }
}
