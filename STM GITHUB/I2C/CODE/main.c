#include "stm32f401xe.h"
#include "stdint.h"

// I2C EEPROM addresses
#define I2C_WRITE_ADDRESS (0xA0UL)
#define I2C_READ_ADDRESS  (0xA1UL)

// PINOUT
// PB8 - SCL
// PB9 - SDA
//#define SM100KHz 80
// TPCLK => 16MHz => 1/16 => 0.0625 us => 62.5 ns

//USE CCR REGISTER => 503
// Standard mode
// Standard mode => 100KHz => 1/100 => 0.01 ms => 0.01 * 1000 * 1000 => 10000 ns
// THIGH && TLOW => 5000 ns
// THIGH => CCR * TPCLK
// CCR => THIGH / TPCLK => 5000 / 62.5 => 80
// TLOW => CCR * TPCLK
// CCR => TLOW / TPCLK => 5000 / 62.5 => 80

// Timing constants
#define SM100KHz 80

void I2C_CONFIGURATION();
void START();
void STOP();
void RESTART();
void WRITE_TO_EEPROM(uint16_t MSB, uint8_t BYTE);
uint8_t READ_FROM_EEPROM(uint16_t MSB);
void DELAY(uint32_t ms);

void I2C_CONFIGURATION()
{
    // Enable GPIOB clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

    // Configure PB8 and PB9 for I2C1
    GPIOB->MODER |= (0x1UL << 19U) | (0x1UL << 17U); // Alternate function mode
    GPIOB->MODER &= ~((0x1UL << 18U) | (0x1UL << 16U)); // Clear bits for alternate function
    GPIOB->OTYPER |= (0x1UL << 8) | (0x1UL << 9); //In open-drain mode, a pin can only pull the line low or leave it floating.
    //This is necessary because the I2C bus requires external pull-up resistors.

    // Set alternate function AF4 for I2C1
    GPIOB->AFR[1] |= (0x4UL << 0U) | (0x4UL << 4U); // AF4 for I2C1

    // Enable I2C1 clock
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    I2C1->CR2 = (0x1UL << 4U); // APB1 clock frequency (16 MHz).010000.
    I2C1->CCR = SM100KHz; // 100kHz speed.
    //SM Mode (Standard Mode) =>  Speed: Up to 100 kHz.
    //FM Mode (Fast Mode) => Speed: Up to 400 kHz.
    I2C1->CR1 |= I2C_CR1_PE; // Peripheral enable
}

void START()
{
    I2C1->CR1 |= I2C_CR1_START; // start generation
    while (!(I2C1->SR1 & I2C_SR1_SB)); // Start condition generated.start condition has been successfully generated on the bus.
}

void STOP()
{
    I2C1->CR1 |= I2C_CR1_STOP; // Release the SCL and SDA lines after the current byte transfer.
    while (I2C1->CR1 & I2C_CR1_STOP); // Wait for stop condition to be cleared
}

void RESTART()
{
    STOP();
    START();
}

void WRITE_TO_EEPROM(uint16_t MSB, uint8_t BYTE)
{
    START();
    I2C1->DR = I2C_WRITE_ADDRESS;
    while (!(I2C1->SR1 & I2C_SR1_ADDR)); // Transmitted  address matched.
    (void)I2C1->SR2; // Clear address flag

    I2C1->DR = (MSB >> 8) & 0xFF;
    while (!(I2C1->SR1 & I2C_SR1_BTF)); //Waiting for Data byte transfer succeeded
    I2C1->DR = MSB & 0xFF;
    while (!(I2C1->SR1 & I2C_SR1_BTF)); // Waiting for Data byte transfer succeeded

    I2C1->DR = BYTE;
    while (!(I2C1->SR1 & I2C_SR1_BTF)); //Waiting for Data byte transfer succeeded

    STOP();
}

uint8_t READ_FROM_EEPROM(uint16_t MSB)
{
    uint8_t read_data;

    START();
    I2C1->DR = I2C_WRITE_ADDRESS;
    while (!(I2C1->SR1 & I2C_SR1_ADDR)); // Wait for address sent

    I2C1->DR = (MSB >> 8) & 0xFF;
    while (!(I2C1->SR1 & I2C_SR1_BTF)); // Waiting for Data byte transfer succeeded

    I2C1->DR = MSB & 0xFF;
    while (!(I2C1->SR1 & I2C_SR1_BTF)); // Wait for byte transfer

    RESTART();
    I2C1->DR = I2C_READ_ADDRESS;
    while (!(I2C1->SR1 & I2C_SR1_ADDR)); // Wait for address sent

    while (!(I2C1->SR1 & I2C_SR1_RXNE)); // Wait for data to be received
    read_data = I2C1->DR; // Read data

    STOP();

    return read_data;
}

int main()
{
    uint32_t read_data;
    I2C_CONFIGURATION();
    WRITE_TO_EEPROM(0X0000, 'J');
    DELAY(100);
    read_data = READ_FROM_EEPROM(0x0000);
    while(1); // Infinite loop
}

void DELAY(uint32_t ms)
{
    uint32_t i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 16000; j++); // Delay loop
}
