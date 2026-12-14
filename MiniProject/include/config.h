#pragma once
#include <cstdint>

namespace config {
constexpr float VOLTAGE_ON_THRESHOLD = 2.0f;
constexpr float VOLTAGE_OFF_THRESHOLD = 1.5f;
constexpr uint8_t MAX_INPUT_CHANGE_DELAY = 20;
constexpr uint32_t RED_LED_TOGGLE_DELAY = 500; 
}
