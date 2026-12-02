#include <Arduino.h>

constexpr uint8_t LED = 48;
constexpr uint8_t RES = 8;
constexpr uint8_t DELAY = 1;
constexpr int FREQ = 5000;

class PoliceLeds{
  uint8_t pin;
  uint8_t resolution;
  uint8_t delay_m;
  int frequency;

  public:
   PoliceLeds(uint8_t pin, uint8_t resolution, uint8_t delay, int frequency)
   : pin(pin), resolution(resolution), delay_m(delay), frequency(frequency) {}
  
  void begin() {
    pinMode(pin, OUTPUT);
    ledcAttach(pin, frequency, resolution);
  }

  void blink() {
    uint8_t maxBrightnes = (1 << resolution) - 1;
    for (uint8_t i=0; i < maxBrightnes; i++){
      ledcWrite(pin, i);
      delay(delay_m);
    }
    for (uint8_t i=maxBrightnes; i > 0; i--){
      ledcWrite(pin, i);
      delay(delay_m);
    }
  }
};

PoliceLeds leds = PoliceLeds(LED, RES, DELAY, FREQ);

void setup() {
  leds.begin();
}

void loop() {
  leds.blink();
}