// test/test_hal_gpio.c

#include "unity/src/unity.h"
#include "hal.h"
#include "hal_config.h"

// Note: The global setUp/tearDown functions are called before and after each test.
void setUp(void) {
    // Before each test: Reset the mock environment if necessary.
    // In this case, since HAL_REG_Read/Write use static memory, we don't strictly need a reset,
    // but it's good practice. For now, we'll keep it simple.
}

void tearDown(void) {
    // After each test: Clean up any resources.
}

// =========================================================================
// Test 1: Verify HAL_GPIO_Write sets the correct bit in the mock register
// =========================================================================
void test_gpio_write_led_red_on_off(void) {
    // 1. Initialize the pin (sets it to output, state is false/low)
    HAL_GPIO_Init(PIN_LED_RED, true);

    // 2. Write the pin HIGH (true)
    HAL_GPIO_Write(PIN_LED_RED, true);
    
    // 3. Check the Mock Register: The bit corresponding to PIN_LED_RED (13) should be set.
    uint32_t reg_value = HAL_REG_Read(MOCK_REG_GPIO_OUTPUT);
    
    // Check if only the 13th bit is set (if no other bits were modified)
    TEST_ASSERT_BIT_HIGH(PIN_LED_RED, reg_value);

    // 4. Write the pin LOW (false)
    HAL_GPIO_Write(PIN_LED_RED, false);
    
    // 5. Check the Mock Register again: The 13th bit should now be low.
    reg_value = HAL_REG_Read(MOCK_REG_GPIO_OUTPUT);
    TEST_ASSERT_BIT_LOW(PIN_LED_RED, reg_value);
}

// =========================================================================
// Test 2: Verify HAL_GPIO_Read reflects the state (simple loopback simulation)
// =========================================================================
void test_gpio_read_subsystem_power(void) {
    // 1. Initialize power pin as output
    HAL_GPIO_Init(PIN_SUBSYSTEM_PWR, true);

    // 2. Set the pin HIGH (Power ON simulation)
    HAL_GPIO_Write(PIN_SUBSYSTEM_PWR, true);
    
    // 3. Read the state and verify it is true
    bool read_state = HAL_GPIO_Read(PIN_SUBSYSTEM_PWR);
    TEST_ASSERT_TRUE(read_state);

    // 4. Set the pin LOW (Power OFF simulation)
    HAL_GPIO_Write(PIN_SUBSYSTEM_PWR, false);

    // 5. Read the state and verify it is false
    read_state = HAL_GPIO_Read(PIN_SUBSYSTEM_PWR);
    TEST_ASSERT_FALSE(read_state);
}

// =========================================================================
// Main entry point for the test runner
// =========================================================================
int main(int argc, char **argv) {
    UNITY_BEGIN(); // Start the test runner
    
    RUN_TEST(test_gpio_write_led_red_on_off);
    RUN_TEST(test_gpio_read_subsystem_power);
    
    return UNITY_END(); // Stop the test runner
}