#pragma once
#include <Arduino.h>

class PowerController {
    public:
        PowerController(
            uint8_t incomeSignalPin,
            uint8_t redLedPin,
            uint8_t greenLedPin,
            uint8_t blueLedPin,
            uint8_t ldrPin,
            uint8_t resolution,
            float volategeOnThreashold,
            float volategeOffThreashold);

        void setup();
        void switchRedLed(bool state);
        void switchGreenLed(bool state); 
        void switchBlueLed(bool state);
        void updateRedLedToggleDelay();
        void manageLeds();
        bool getGreenLedState() const;
    
    private:
        uint8_t incomeSignalPin;
        uint8_t redLedPin;
        uint8_t greenLedPin;
        uint8_t blueLedPin;
        uint8_t ldrPin;
        uint8_t resolution;
        float volategeOnThreashold;
        float volategeOffThreashold;
        uint8_t redToggleCount = 0;
        bool redLedState = false;
        bool greenLedState = false;
    };