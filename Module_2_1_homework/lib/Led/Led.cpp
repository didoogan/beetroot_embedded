#include "Led.h"
#include <Arduino.h>

void Led::init() {
  pinMode(m_pin, OUTPUT);
  set(LedState::OFF);
}

void Led::set(LedState state) {
  digitalWrite(m_pin, state == LedState::ON ? HIGH : LOW);
  m_state = state;
}

void Led::toggle() {
  set(getState() == LedState::OFF ? LedState::ON : LedState::OFF);
}

LedState Led::getState() const {
  return m_state;
}
