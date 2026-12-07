#include <Arduino.h>

#define BUTTON_IN 16  // Кнопка підключена до GPIO 16

volatile uint32_t button_counter = 0;  // volatile обов'язковий для змінних, які змінюються всередині ISR
volatile uint32_t last_click = 0;
volatile uint32_t log_diff = 0;

volatile uint32_t log_last_click = 0;
volatile uint32_t log_log_diff = 0;
volatile uint32_t log_counter = 0;

constexpr uint32_t DEBOUNCE_TIME = 200;

uint32_t last_count = 0; // Змінна для відслідковування змін у головному циклі

// Швидка функція обробки переривань (ISR), яка розміщується в оперативній пам'яті (IRAM)
void IRAM_ATTR button_isr() {
  uint32_t now = millis();
  uint32_t diff = now - last_click;
  if (diff > DEBOUNCE_TIME) {
    button_counter = button_counter + 1;
    last_click = now;
  }
  log_diff = now - log_last_click;
  log_last_click = now;
  log_counter = log_counter + 1;
}

void setup() {
  pinMode(BUTTON_IN, INPUT_PULLUP);
  Serial.begin(115200);

  // Прив'язка переривання. FALLING означає спрацьовування при натисканні (перехід з 1 в 0)
  attachInterrupt(digitalPinToInterrupt(BUTTON_IN), button_isr, FALLING);
}

void loop() {
  if (button_counter != last_count) {
    last_count = button_counter;
    Serial.print("Button Pressed! Count: ");
    Serial.println(last_count);
    Serial.print("Log counter: ");
    Serial.println(log_counter);
  }
  if (log_diff > 0 && log_diff < DEBOUNCE_TIME) {
    Serial.print("Log diff: ");
    Serial.println(log_diff);
    log_diff = 0;
  }

  delay(10);
}