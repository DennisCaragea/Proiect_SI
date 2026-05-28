#include "i2c.h"
#include <avr/io.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

/**
 * @brief Initializes the TWI peripheral at the requested SCL frequency.
 *
 * Prescaler is fixed to 1 (TWPS1:0 = 00).
 * TWBR = (F_CPU / scl_freq - 16) / 2
 */
void I2C_Init(uint32_t scl_freq) {
    TWSR = 0x00;
    TWBR = (uint8_t)((F_CPU / scl_freq - 16) / 2);
    TWCR = (1 << TWEN);
}

/**
 * @brief Sends START condition then SLA+R/W.
 *
 * Blocks until the TWI hardware confirms the operation.
 *
 * @return TWSR & 0xF8 — caller can compare against I2C_STATUS_* constants.
 */
uint8_t I2C_Start(uint8_t addr, uint8_t rw) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));

    TWDR = (uint8_t)((addr << 1) | rw);
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));

    return (TWSR & 0xF8);
}

/**
 * @brief Sends STOP condition.
 *
 * Blocks until the bus is released (TWSTO clears).
 */
void I2C_Stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    while (TWCR & (1 << TWSTO));
}

/**
 * @brief Transmits one byte and blocks until the hardware confirms.
 *
 * @return TWSR & 0xF8 — I2C_STATUS_DATA_ACK (0x28) on success.
 */
uint8_t I2C_WriteByte(uint8_t data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
    return (TWSR & 0xF8);
}

/**
 * @brief Receives one byte.
 *
 * @param ack 1 = reply ACK (more bytes follow), 0 = reply NACK (last byte).
 * @return The received byte from TWDR.
 */
uint8_t I2C_ReadByte(uint8_t ack) {
    if (ack)
        TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    else
        TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}
