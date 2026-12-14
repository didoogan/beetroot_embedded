#pragma once
#include <Arduino.h>

namespace config {
constexpr uint8_t LDR_PIN = 6;
constexpr uint8_t RED_LED_PIN = 7;
constexpr uint8_t GREEN_LED_PIN = 16;
constexpr uint8_t BLUE_LED_PIN = 17;
constexpr uint8_t INCOME_SIGNAL_PIN = 15;
constexpr float VOLTAGE_ON_THRESHOLD = 2.0f;
constexpr float VOLTAGE_OFF_THRESHOLD = 1.5f;
constexpr uint8_t ADC_RESOLUTION_BITS = 12;
constexpr uint8_t MAX_INPUT_CHANGE_DELAY = 20;
constexpr uint32_t RED_LED_TOGGLE_DELAY = 500; 
}
