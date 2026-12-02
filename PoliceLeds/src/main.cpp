#include <Arduino.h>
#include <array>

constexpr uint8_t RED_PIN = 4;
constexpr uint8_t BLUE_PIN = 5;
constexpr uint8_t RED2_PIN = 6;
constexpr uint8_t LEDS_COUNT = 3;

constexpr int START_DELAY_TIME = 1000;
constexpr int MIN_DELAY_TIME = 100;
constexpr int DELTA_DELAY_TIME = 10;

class PoliceLeds {
  std::array<uint8_t, LEDS_COUNT> pins;
  int delayTime;
  bool phase = true;

  public:
  PoliceLeds(std::array<uint8_t, LEDS_COUNT> pins, int delayTime)
   : pins(pins), delayTime(delayTime) {
   }

   void begin(){
    for (int pin : pins) pinMode(pin, OUTPUT);
   }

   void blink() {
    for (uint8_t pin : pins) {
      digitalWrite(pin, phase ? HIGH : LOW);
      phase = !phase;

      if (delayTime > MIN_DELAY_TIME) {
        delayTime -= DELTA_DELAY_TIME;
      }
      if (delayTime <= MIN_DELAY_TIME) {
        delayTime = START_DELAY_TIME;
      }
    }
    delay(delayTime);

  }
  };  

PoliceLeds leds({RED_PIN, BLUE_PIN, RED2_PIN}, START_DELAY_TIME);

void setup() {
  leds.begin();
}

void loop() {
  leds.blink();
}
