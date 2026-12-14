#include <Arduino.h>
#include "PowerController.h"
#include "config.h"

constexpr uint8_t LDR_PIN = 6;
constexpr uint8_t RED_LED_PIN = 7;
constexpr uint8_t GREEN_LED_PIN = 16;
constexpr uint8_t BLUE_LED_PIN = 17;
constexpr uint8_t INCOME_SIGNAL_PIN = 15;
constexpr uint8_t ADC_RESOLUTION_BITS = 12;


PowerController powerController = PowerController(
  config::VOLTAGE_ON_THRESHOLD,
  config::VOLTAGE_OFF_THRESHOLD
);

volatile bool inputChanged = false;

void IRAM_ATTR onInputChange() {
  inputChanged = true;
}
uint32_t lastLdrCheck = 0;
uint32_t lastRedToggleCheck = 0;

void applyLeds() {
  digitalWrite(RED_LED_PIN, powerController.getRedLedState());
  digitalWrite(GREEN_LED_PIN, powerController.getGreenLedState());
  digitalWrite(BLUE_LED_PIN, powerController.getBlueLedState());
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(ADC_RESOLUTION_BITS);
  pinMode(INCOME_SIGNAL_PIN, INPUT_PULLDOWN);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(BLUE_LED_PIN, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(INCOME_SIGNAL_PIN), onInputChange, CHANGE);
  delay(500);
}


void loop() {

  uint32_t now = millis();
  bool ldrDue = now - lastLdrCheck >= config::MAX_INPUT_CHANGE_DELAY;
  bool needRedToggle = !powerController.getGreenLedState() && (now - lastRedToggleCheck >= config::RED_LED_TOGGLE_DELAY);


  if (needRedToggle) {
    powerController.updateRedLedToggleDelay();
    lastRedToggleCheck = now;
    applyLeds();
  }
  if (inputChanged || ldrDue) {
    inputChanged = false;
    lastLdrCheck = now;
    int rawMiliVolts = analogReadMilliVolts(LDR_PIN);
    bool isInputVoltageIn = digitalRead(INCOME_SIGNAL_PIN);
    powerController.manageLeds(rawMiliVolts, isInputVoltageIn);
    applyLeds();
  }
}
