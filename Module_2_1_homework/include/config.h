#pragma once
#include <stdint.h>

struct Config {
  static constexpr uint8_t LED_PIN = 2;
  static constexpr uint32_t SERIAL_BAUD_RATE = 115200;
  static constexpr uint32_t BLINK_INTERVAL_MS = 1000;
};
