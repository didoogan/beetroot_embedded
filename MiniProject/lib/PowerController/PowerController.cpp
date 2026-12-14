#include "PowerController.h"


PowerController::PowerController(float volategeOnThreashold, float volategeOffThreashold)
      : volategeOnThreashold(volategeOnThreashold),
        volategeOffThreashold(volategeOffThreashold) {}

 void PowerController::switchRedLed(bool state) {
    redLedState = state;
 }

 void PowerController::switchGreenLed(bool state) {
    greenLedState = state;
 }

 void PowerController::switchBlueLed(bool state) {
    blueLedState = state;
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

 void PowerController::manageLeds(int rawMiliVolts, bool isInputVoltageIn) {
    if(isInputVoltageIn) {
      switchGreenLed(true);

      switchRedLed(false);
      redToggleCount = 0;
      switchBlueLed(false);
    } else {
      switchGreenLed(false);
    }

    if (!isInputVoltageIn && rawMiliVolts * 0.001 > volategeOnThreashold) {
      switchBlueLed(true);
    }
    if (!isInputVoltageIn && rawMiliVolts * 0.001 < volategeOffThreashold) {
      switchBlueLed(false);
    }
 }

 bool PowerController::getRedLedState() const {
    return redLedState;
 }

 bool PowerController::getGreenLedState() const {
    return greenLedState;
 }

 bool PowerController::getBlueLedState() const {
    return blueLedState;
 }
