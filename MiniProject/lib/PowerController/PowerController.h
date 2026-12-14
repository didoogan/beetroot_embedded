#pragma once
#include <cstdint>

// Pure logic: decides which LEDs should be on.
// No hardware access — main.cpp reads inputs and writes the pins.
class PowerController {
    public:
        PowerController(float volategeOnThreashold, float volategeOffThreashold);

        void switchRedLed(bool state);
        void switchGreenLed(bool state);
        void switchBlueLed(bool state);
        void updateRedLedToggleDelay();
        void manageLeds(int rawMiliVolts, bool isInputVoltageIn);

        bool getRedLedState() const;
        bool getGreenLedState() const;
        bool getBlueLedState() const;

    private:
        float volategeOnThreashold;
        float volategeOffThreashold;
        uint8_t redToggleCount = 0;
        bool redLedState = false;
        bool greenLedState = false;
        bool blueLedState = false;
    };
