#include <Arduino.h>

constexpr uint8_t LDR_PIN = 6;
constexpr uint8_t RED_LED_PIN = 7; // checked source off
constexpr uint8_t GREEN_LED_PIN = 16; // checked source on
constexpr uint8_t BLUE_LED_PIN = 17; // reserve light on
constexpr uint8_t INCOME_SIGNAL_PIN = 15;
constexpr float VOLTAGE_ON_THREASHOLD = 2.0;
constexpr float VOLTAGE_OF_THREASHOLD = 1.5;
constexpr uint32_t MAX_INPUT_CHANGE_DELAY = 20;
constexpr uint32_t RED_LED_TOGGLE_DELAY = 500;
constexpr uint8_t RES = 12;

class PowerController {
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

  public:
   PowerController(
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

  void setup() {
    Serial.begin(115200);
    analogReadResolution(resolution);
    pinMode(incomeSignalPin, INPUT_PULLUP);
    pinMode(redLedPin, OUTPUT);
    pinMode(greenLedPin, OUTPUT);
    pinMode(blueLedPin, OUTPUT);
    delay(500);
  }

  void switchRedLed(bool state) {
    redLedState = state;
    digitalWrite(redLedPin, state);
  }

  void switchGreenLed(bool state) {
    digitalWrite(greenLedPin, state);
  }

  void switchBlueLed(bool state) {
    digitalWrite(blueLedPin, state);
  }

  void updateRedLedToggleDelay() {
    if (greenLedState) return;
    if (redToggleCount >= 10) {
      switchRedLed(false);
      return;
    }
    redToggleCount++;
    switchRedLed(!redLedState);
  }

  void manageLeds() {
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

  bool getGreenLedState() {
    return greenLedState;
  }
};

PowerController powerController = PowerController(
  INCOME_SIGNAL_PIN,
  RED_LED_PIN,
  GREEN_LED_PIN,
  BLUE_LED_PIN,
  LDR_PIN,
  RES,
  VOLTAGE_ON_THREASHOLD,
  VOLTAGE_OF_THREASHOLD
);

volatile bool inputChanged = false;

void IRAM_ATTR onInputChange() {
  inputChanged = true;
}
uint32_t lastLdrCheck = 0;
uint32_t lastRedToggleCheck = 0;

void setup() {
  powerController.setup();
  attachInterrupt(digitalPinToInterrupt(INCOME_SIGNAL_PIN), onInputChange, CHANGE);
}


void loop() {

  uint32_t now = millis();
  bool ldrDue = now - lastLdrCheck >= MAX_INPUT_CHANGE_DELAY;
  bool needRedToggle = !powerController.getGreenLedState() && (now - lastRedToggleCheck >= RED_LED_TOGGLE_DELAY);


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