#include <Arduino.h>
#include <stdint.h>

constexpr uint8_t LED_PIN = 48;
constexpr uint8_t BTN_PIN = 2;

constexpr uint32_t WAIT_MIN = 1500;
constexpr uint32_t WAIT_MAX = 4000;

volatile bool btnEvent = false;
volatile uint32_t btnTime  = 0;

void IRAM_ATTR onButton() {
  btnTime = millis();
  btnEvent = true;
}

// state machine: 4 states
enum State { IDLE, WAITING, SIGNAL, RESULT };

State    state    = IDLE;
uint32_t tMark    = 0;
uint32_t waitFor  = 0;
uint32_t signalAt = 0;

void ledOn()  { rgbLedWrite(LED_PIN, 255, 0, 0); }
void ledOff() { rgbLedWrite(LED_PIN, 0, 0, 0); }

void io_init() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BTN_PIN), onButton, FALLING);
}

void setup() {
  Serial.begin(115200);
  io_init();
  randomSeed(micros());
  Serial.println("Press the button to begin!");
}

void loop() {
  bool pressed = btnEvent;
  if (pressed) btnEvent = false;

  switch (state) {
    case IDLE:
      ledOff();
      if (pressed) {
        waitFor = WAIT_MIN + random(WAIT_MAX - WAIT_MIN);
        tMark = millis();
        state = WAITING;
        Serial.println("Get ready... wait for the signal!");
      }
      break;

    case WAITING:
      if (pressed) {
        Serial.println("Too early! Press the button to retry");
        state = IDLE;
      } else if (millis() - tMark >= waitFor) {
        ledOn();
        signalAt = millis();
        state = SIGNAL;
      }
      break;

    case SIGNAL:
      if (pressed) {
        uint32_t reactionTime = btnTime - signalAt;
        ledOff();
        Serial.print("Reaction time: ");
        Serial.print(reactionTime);
        Serial.println(" ms");
        state = RESULT;
      }
      break;

    case RESULT:
      Serial.println("Press the button for the new round");
      state = IDLE;
      break;
  }
}