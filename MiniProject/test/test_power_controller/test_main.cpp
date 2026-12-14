#include <Arduino.h>
#include <unity.h>
#include "PowerController.h"
#include "config.h"

// Real hardware test: runs on the ESP32, no mocks.
// On ESP32, OUTPUT pins can be read back with digitalRead().

PowerController *pc;

void setUp() {
  pc = new PowerController(
      config::INCOME_SIGNAL_PIN, config::RED_LED_PIN, config::GREEN_LED_PIN,
      config::BLUE_LED_PIN, config::LDR_PIN, config::ADC_RESOLUTION_BITS,
      config::VOLTAGE_ON_THRESHOLD, config::VOLTAGE_OFF_THRESHOLD);
  pc->setup();
}

void tearDown() {
  delete pc;
}

void test_green_led_is_off_after_creation() {
  TEST_ASSERT_FALSE(pc->getGreenLedState());
}

void test_switch_red_led_on_and_off() {
  pc->switchRedLed(true);
  TEST_ASSERT_EQUAL(HIGH, digitalRead(config::RED_LED_PIN));

  pc->switchRedLed(false);
  TEST_ASSERT_EQUAL(LOW, digitalRead(config::RED_LED_PIN));
}

void test_red_led_toggles_on_each_update() {
  pc->updateRedLedToggleDelay();
  TEST_ASSERT_EQUAL(HIGH, digitalRead(config::RED_LED_PIN));

  pc->updateRedLedToggleDelay();
  TEST_ASSERT_EQUAL(LOW, digitalRead(config::RED_LED_PIN));
}

void test_red_led_stays_off_after_10_toggles() {
  for (int i = 0; i < 10; i++) {
    pc->updateRedLedToggleDelay();
  }
  // 11th and later calls must keep it off
  pc->updateRedLedToggleDelay();
  TEST_ASSERT_EQUAL(LOW, digitalRead(config::RED_LED_PIN));
  pc->updateRedLedToggleDelay();
  TEST_ASSERT_EQUAL(LOW, digitalRead(config::RED_LED_PIN));
}

void setup() {
  delay(2000);  // give the USB serial time to connect
  UNITY_BEGIN();
  RUN_TEST(test_green_led_is_off_after_creation);
  RUN_TEST(test_switch_red_led_on_and_off);
  RUN_TEST(test_red_led_toggles_on_each_update);
  RUN_TEST(test_red_led_stays_off_after_10_toggles);
  UNITY_END();
}

void loop() {}
