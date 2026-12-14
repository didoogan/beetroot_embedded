#include "PowerController.h"
#include <Arduino.h>


PowerController::PowerController(
    uint8_t incomeSignalPin,
    uint8_t redLedPin,
    uint8_t greenLedPin,
    uint8_t blueLedPin,
    uint8_t ldrPin,
    uint8_t resolution,
    float volategeOnThreashold,
    float volategeOffThreashold)
      :    incomeSignalPin(incomeSignalPin),
          redLedPin(redLedPin),
          greenLedPin(greenLedPin),
          blueLedPin(blueLedPin),
          ldrPin(ldrPin),
          resolution(resolution),
          volategeOnThreashold(volategeOnThreashold),
          volategeOffThreashold(volategeOffThreashold) {}

 void PowerController::setup() {
    Serial.begin(115200);
    analogReadResolution(resolution);
    pinMode(incomeSignalPin, INPUT_PULLDOWN);
    pinMode(redLedPin, OUTPUT);
    pinMode(greenLedPin, OUTPUT);
    pinMode(blueLedPin, OUTPUT);
    delay(500);
 }

 void PowerController::switchRedLed(bool state) {
    redLedState = state;
    digitalWrite(redLedPin, state);
 }

 void PowerController::switchGreenLed(bool state) {
    digitalWrite(greenLedPin, state);
 }

 void PowerController::switchBlueLed(bool state) {
    digitalWrite(blueLedPin, state);
 }

 void PowerController::updateRedLedToggleDelay() {
    if (greenLedState) return;
    if (redToggleCount >= 10) {
      switchRedLed(false);
      return;
    }
    redToggleCount++;
    switchRedLed(!redLedState);
 }

 void PowerController::manageLeds() {
    int rawMiliVolts = analogReadMilliVolts(ldrPin);
    bool isInputVoltageIn = digitalRead(incomeSignalPin);
    if(isInputVoltageIn) {
      switchGreenLed(true);
      greenLedState = true;

      switchRedLed(false);
      redToggleCount = 0;
      switchBlueLed(false);
    } else {
      switchGreenLed(false);
      greenLedState = false;
    }

    if (!isInputVoltageIn && rawMiliVolts * 0.001 > volategeOnThreashold) {
      switchBlueLed(true);
    }
    if (!isInputVoltageIn && rawMiliVolts * 0.001 < volategeOffThreashold) {
      switchBlueLed(false);
    }
 }

 bool PowerController::getGreenLedState() const {
    return greenLedState;
 }