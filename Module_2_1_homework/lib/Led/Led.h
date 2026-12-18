#pragma once
#include <stdint.h>

enum class LedState : uint8_t { ON, OFF };

class Led {
  const uint8_t m_pin;
  LedState m_state = LedState::OFF;

public:
  explicit constexpr Led(uint8_t pin) : m_pin(pin) {}
  void init();
  void set(LedState state);
  void toggle();
  LedState getState() const;
};
