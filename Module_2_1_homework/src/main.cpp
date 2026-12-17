#include <Arduino.h>

constexpr uint8_t LED_PIN = 2;
constexpr uint32_t SERIAL_PORT = 115200;


constexpr enum LedState {ON, OFF};

volatile uint32_t ledLastToggle  = 0;
constexpr uint16_t DELAY = 1000;

void IRAM_ATTR onLedDelay() {
  ledDelay = millis();
}

class Led {
  uint8_t ledPin;
  LedState m_state = LedState::OFF;

  public:
  Led(uint8_t ledPin) 
  : ledPin(ledPin) {}

  void init() {
    pinMode(ledPin, OUTPUT);
  }

  void setState(LedState state) {
    digitalWrite(ledPin, state == LedState::ON ? HIGH : LOW);
    m_state = state;
  }

  LedState getState() {
    return m_state;
  }
};

Led led = Led(LED_PIN);

void setup() {
  Serial.begin(SERIAL_PORT);
  ledLastToggle = millis();
}

void loop() {
  uint32_t now = millis();
  if (now - ledLastToggle >= DELAY) {
    ledLastToggle = now;
    led.setState(led.getState() == LedState::OFF ? LedState::ON : LedState::OFF);
  }
}
