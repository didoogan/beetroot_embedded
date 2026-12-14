#include <unity.h>
#include "PowerController.h"

// Each test creates its own fresh controller on the stack
PowerController makeController() {
    return PowerController(2.0f, 1.5f);
}

void setUp() {}
void tearDown() {}

void test_all_leds_off_at_start() {
    auto pc = makeController();
    TEST_ASSERT_FALSE(pc.getRedLedState());
    TEST_ASSERT_FALSE(pc.getGreenLedState());
    TEST_ASSERT_FALSE(pc.getBlueLedState());
}

void test_input_voltage_turns_green_on_and_others_off() {
    auto pc = makeController();
    pc.updateRedLedToggleDelay();               // red on
    pc.manageLeds(2500, true);
    TEST_ASSERT_TRUE(pc.getGreenLedState());
    TEST_ASSERT_FALSE(pc.getRedLedState());
    TEST_ASSERT_FALSE(pc.getBlueLedState());
}

void test_red_toggles_then_stops_after_10() {
    auto pc = makeController();
    pc.updateRedLedToggleDelay();
    TEST_ASSERT_TRUE(pc.getRedLedState());
    pc.updateRedLedToggleDelay();
    TEST_ASSERT_FALSE(pc.getRedLedState());
    for (int i = 0; i < 20; i++) pc.updateRedLedToggleDelay();
    TEST_ASSERT_FALSE(pc.getRedLedState());
}

void test_red_does_not_toggle_when_green_on() {
    auto pc = makeController();
    pc.manageLeds(0, true);
    pc.updateRedLedToggleDelay();
    TEST_ASSERT_FALSE(pc.getRedLedState());
}

void test_blue_hysteresis() {
    auto pc = makeController();
    pc.manageLeds(2500, false);   // 2.5 V > 2.0 -> on
    TEST_ASSERT_TRUE(pc.getBlueLedState());
    pc.manageLeds(1800, false);   // between 1.5 and 2.0 -> stays on
    TEST_ASSERT_TRUE(pc.getBlueLedState());
    pc.manageLeds(1000, false);   // 1.0 V < 1.5 -> off
    TEST_ASSERT_FALSE(pc.getBlueLedState());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_all_leds_off_at_start);
    RUN_TEST(test_input_voltage_turns_green_on_and_others_off);
    RUN_TEST(test_red_toggles_then_stops_after_10);
    RUN_TEST(test_red_does_not_toggle_when_green_on);
    RUN_TEST(test_blue_hysteresis);
    return UNITY_END();
}
