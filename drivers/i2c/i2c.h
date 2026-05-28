#ifndef I2C_H
#define I2C_H

#include <stdint.h>

#define I2C_READ  1
#define I2C_WRITE 0

// TWI status codes (TWSR & 0xF8)
#define I2C_STATUS_START      0x08
#define I2C_STATUS_REP_START  0x10
#define I2C_STATUS_SLA_W_ACK  0x18
#define I2C_STATUS_SLA_W_NACK 0x20
#define I2C_STATUS_DATA_ACK   0x28
#define I2C_STATUS_DATA_NACK  0x30
#define I2C_STATUS_SLA_R_ACK  0x40
#define I2C_STATUS_SLA_R_NACK 0x48
#define I2C_STATUS_RX_ACK     0x50
#define I2C_STATUS_RX_NACK    0x58

/**
 * @brief Initialize the TWI (I2C) peripheral.
 * @param scl_freq SCL clock frequency in Hz (e.g. 100000UL for 100kHz).
 */
void I2C_Init(uint32_t scl_freq);

/**
 * @brief Send START condition and address+R/W bit.
 * @param addr 7-bit device address.
 * @param rw   I2C_WRITE (0) or I2C_READ (1).
 * @return TWI status byte (TWSR & 0xF8).
 */
uint8_t I2C_Start(uint8_t addr, uint8_t rw);

/**
 * @brief Send STOP condition and release the bus.
 */
void I2C_Stop(void);

/**
 * @brief Transmit one byte.
 * @param data Byte to send.
 * @return TWI status byte (TWSR & 0xF8).
 */
uint8_t I2C_WriteByte(uint8_t data);

/**
 * @brief Receive one byte.
 * @param ack 1 = send ACK after byte (more data expected), 0 = send NACK (last byte).
 * @return Received byte.
 */
uint8_t I2C_ReadByte(uint8_t ack);

#endif // I2C_H
