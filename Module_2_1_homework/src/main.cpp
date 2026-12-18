#include "Led.h"
#include "config.h"
#include <Arduino.h>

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
