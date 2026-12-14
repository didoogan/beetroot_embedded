#include <Arduino.h>
#include "PowerController.h"
#include "config.h"

PowerController powerController = PowerController(
  config::INCOME_SIGNAL_PIN,
  config::RED_LED_PIN,
  config::GREEN_LED_PIN,
  config::BLUE_LED_PIN,
  config::LDR_PIN,
  config::ADC_RESOLUTION_BITS,
  config::VOLTAGE_ON_THRESHOLD,
  config::VOLTAGE_OFF_THRESHOLD
);

volatile bool inputChanged = false;

void IRAM_ATTR onInputChange() {
  inputChanged = true;
}
uint32_t lastLdrCheck = 0;
uint32_t lastRedToggleCheck = 0;

void setup() {
  powerController.setup();
  attachInterrupt(digitalPinToInterrupt(config::INCOME_SIGNAL_PIN), onInputChange, CHANGE);
}


void loop() {

  uint32_t now = millis();
  bool ldrDue = now - lastLdrCheck >= config::MAX_INPUT_CHANGE_DELAY;
  bool needRedToggle = !powerController.getGreenLedState() && (now - lastRedToggleCheck >= config::RED_LED_TOGGLE_DELAY);


  if (needRedToggle) {
    powerController.updateRedLedToggleDelay();
    lastRedToggleCheck = now;
  }
  if (inputChanged || ldrDue) {
    inputChanged = false;
    lastLdrCheck = now;
    powerController.manageLeds();
  }
}