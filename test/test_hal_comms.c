// test/test_hal_comms.c

#include "unity/src/unity.h"
#include "hal.h"
#include "hal_config.h"

// Note: The global setUp/tearDown functions are called before and after each test.
void setUp(void) {
    //I will assume the test setup code handles any necessary register resets.
}

void tearDown(void) {
    // Clear the specific comms registers after a test if needed.
    HAL_REG_Write(MOCK_REG_I2C_STATUS, 0x00);
}

// =========================================================================
// Test 1: I2C Master Transmit Success
// =========================================================================
void test_i2c_transmit_success(void) {
    const uint8_t slave_addr = 0x42;
    uint8_t tx_data[] = {0xAA, 0xBB};
    
    // SETUP: Ensure no NACK status is set
    HAL_REG_Write(MOCK_REG_I2C_STATUS, 0x00); 

    // ACTION
    bool result = HAL_I2C_Master_Transmit(slave_addr, tx_data, sizeof(tx_data));
    
    // VERIFICATION 1: Function should return true
    TEST_ASSERT_TRUE(result);

    // VERIFICATION 2: Check MOCK_REG_I2C_DATA (should hold the first byte, 0xAA)
    uint32_t data_reg = HAL_REG_Read(MOCK_REG_I2C_DATA);
    TEST_ASSERT_EQUAL_HEX8(0xAA, (uint8_t)data_reg);

    // VERIFICATION 3: Check MOCK_REG_I2C_CMD (should hold slave_addr in upper bits)
    uint32_t cmd_reg = HAL_REG_Read(MOCK_REG_I2C_CMD);
    // Expected value: (0x42 << 8) | 0xAA 
    TEST_ASSERT_EQUAL_HEX32((0x42 << 8) | 0xAA, cmd_reg);
}

// =========================================================================
// Test 2: I2C Master Receive Success
// =========================================================================
void test_i2c_receive_success(void) {
    const uint8_t slave_addr = 0x42;
    uint8_t rx_buffer[2] = {0};
    
    // SETUP: Mock the hardware receiving a known value (0xDE)
    HAL_REG_Write(MOCK_REG_I2C_DATA, 0xDE); 
    
    // ACTION
    bool result = HAL_I2C_Master_Receive(slave_addr, rx_buffer, sizeof(rx_buffer));
    
    // VERIFICATION 1: Function should return true
    TEST_ASSERT_TRUE(result);
    
    // VERIFICATION 2: Check the data placed in the user buffer
    TEST_ASSERT_EQUAL_HEX8(0xDE, rx_buffer[0]);

    // VERIFICATION 3: Check MOCK_REG_I2C_CMD (should hold slave_addr and a read flag 0x01)
    uint32_t cmd_reg = HAL_REG_Read(MOCK_REG_I2C_CMD);
    TEST_ASSERT_EQUAL_HEX32((0x42 << 8) | 0x01, cmd_reg);
}


// =========================================================================
// Test 3: SPI Transfer
// =========================================================================
void test_spi_transfer(void) {
    const uint8_t slave_id = 0x03;
    const uint8_t tx_byte = 0xF0;
    
    // SETUP: Mock the received byte from the slave to be 0x05
    HAL_REG_Write(MOCK_REG_SPI_RX_DATA, 0x05); 
    
    // ACTION
    uint8_t rx_byte = HAL_SPI_Transfer(slave_id, tx_byte);
    
    // VERIFICATION 1: Check the returned received byte
    TEST_ASSERT_EQUAL_HEX8(0x05, rx_byte);

    // VERIFICATION 2: Check MOCK_REG_SPI_TX_DATA (should hold the transmitted byte 0xF0)
    uint32_t tx_data_reg = HAL_REG_Read(MOCK_REG_SPI_TX_DATA);
    TEST_ASSERT_EQUAL_HEX8(tx_byte, (uint8_t)tx_data_reg);
    
    // VERIFICATION 3: Check MOCK_REG_SPI_CONTROL (should be reset to 0x00 at the end of transfer)
    uint32_t ctrl_reg = HAL_REG_Read(MOCK_REG_SPI_CONTROL);
    TEST_ASSERT_EQUAL_HEX32(0x00, ctrl_reg);
}


// =========================================================================
// Test 4: UART Transmit Success
// =========================================================================
void test_uart_transmit_success(void) {
    // 1. Define the buffer and its length
    uint8_t tx_buffer[] = {0xAF}; // The byte to transmit
    size_t len = sizeof(tx_buffer);
    
    // SETUP 1: Ensure TX is NOT busy (TX_BUSY bit 0x02 is LOW)
    HAL_REG_Write(MOCK_REG_UART_STATUS, 0x00); 

    // ACTION
    bool result = HAL_UART_Transmit(tx_buffer, len);
    
    // VERIFICATION 1: Function should return true
    TEST_ASSERT_TRUE(result);

    // VERIFICATION 2: Check MOCK_REG_UART_TX_DATA (should hold the transmitted byte 0xAF)
    uint32_t data_reg = HAL_REG_Read(MOCK_REG_UART_TX_DATA);
    TEST_ASSERT_EQUAL_HEX8(0xAF, (uint8_t)data_reg);
}

// =========================================================================
// Test 5: UART Transmit Failure (Busy)
// =========================================================================
void test_uart_transmit_busy_failure(void) {
    uint8_t tx_buffer[] = {0xAF}; 
    size_t len = sizeof(tx_buffer);
    
    // SETUP 1: Set the TX_BUSY bit (0x02) in the status register
    HAL_REG_Write(MOCK_REG_UART_STATUS, UART_STATUS_TX_BUSY); 

    // ACTION
    bool result = HAL_UART_Transmit(tx_buffer, len);
    
    // VERIFICATION 1: Function should return false (because it was busy)
    TEST_ASSERT_FALSE(result);
}


// =========================================================================
// Main entry point for the test runner
// =========================================================================
int main(int argc, char **argv) {
    UNITY_BEGIN(); 
    
    RUN_TEST(test_i2c_transmit_success);
    RUN_TEST(test_i2c_receive_success);
    RUN_TEST(test_spi_transfer);
    RUN_TEST(test_uart_transmit_success);
    RUN_TEST(test_uart_transmit_busy_failure);
    
    return UNITY_END(); 
}