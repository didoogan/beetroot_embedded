#include <Arduino.h>

constexpr uint8_t LED_PIN1 = 15;
constexpr uint8_t LED_PIN2 = 16;

constexpr uint8_t BTN_PIN1 = 21;
constexpr uint8_t BTN_PIN2 = 0;

class Lighting {
  uint8_t state = 0;
  bool phase = false;
  int delay_m = 500;

  void modeOff() {
    digitalWrite(LED_PIN1, LOW);
    digitalWrite(LED_PIN2, LOW);
  }

  void mode1() {
    digitalWrite(LED_PIN1, phase ? HIGH : LOW);
    digitalWrite(LED_PIN2, phase ? HIGH : LOW);
    delay_m = 200;
    phase = !phase;
  }

  void mode2() {
    digitalWrite(LED_PIN1, phase ? HIGH : LOW);
    digitalWrite(LED_PIN2, phase ? LOW : HIGH);
    delay_m = 1000;
    phase = !phase;
  }

  void log(int button1State, int button2State) {
    Serial.println("Button1 state: ");
    Serial.println(button1State);

    Serial.println("Button2 state: ");
    Serial.println(button2State);

    Serial.println("State: ");
    Serial.println(state);

    Serial.println("Delay: ");
    Serial.println(delay_m);
  }

  void light() {
    if (state == 0) {
      modeOff();
    } else if (state == 1) {
      mode1();
    } else if (state == 2) {
      mode2();
    }
  }

public:
  void listen() {
    int button1State = digitalRead(BTN_PIN1);
    int button2State = digitalRead(BTN_PIN2);
    log(button1State, button2State);

    if (button1State == LOW) {
      state = 1;
    }
    if (button2State == LOW) {
      state = 2;
    }
    light();
    delay(delay_m);
  }

  void begin() {
    // Serial.begin(115200);
    Serial.begin(9600);
    pinMode(LED_PIN1, OUTPUT);
    pinMode(LED_PIN2, OUTPUT);
    pinMode(BTN_PIN1, INPUT_PULLUP);
    pinMode(BTN_PIN2, INPUT_PULLUP);
  }
};

Lighting lighting = Lighting();

void setup() {
  lighting.begin();
}

void loop() {
  lighting.listen();
}