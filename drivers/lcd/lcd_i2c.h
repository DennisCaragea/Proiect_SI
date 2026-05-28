#ifndef LCD_I2C_H
#define LCD_I2C_H

#include <stdint.h>

// Default PCF8574 backpack address (A0=A1=A2=1)
#define LCD_I2C_ADDR_DEFAULT 0x27

// Display dimensions
#define LCD_COLS 16
#define LCD_ROWS 2

/**
 * @brief Initialize the LCD 1602 via the PCF8574 I2C backpack.
 *
 * Runs the standard HD44780 4-bit initialization sequence.
 * I2C_Init() must be called before this function.
 *
 * @param addr 7-bit I2C address of the PCF8574 (typically 0x27 or 0x3F).
 */
void LCD_I2C_Init(uint8_t addr);

/**
 * @brief Clear the display and return cursor to home position.
 */
void LCD_I2C_Clear(void);

/**
 * @brief Move the cursor to the specified column and row.
 * @param col Column index (0-based, 0 to LCD_COLS-1).
 * @param row Row index (0-based, 0 = top row, 1 = bottom row).
 */
void LCD_I2C_SetCursor(uint8_t col, uint8_t row);

/**
 * @brief Print a null-terminated string at the current cursor position.
 * @param str Pointer to the string to display.
 */
void LCD_I2C_PrintStr(const char *str);

/**
 * @brief Print a signed 16-bit integer at the current cursor position.
 * @param val Value to display.
 */
void LCD_I2C_PrintInt(int16_t val);

/**
 * @brief Turn the backlight on or off.
 * @param on 1 = backlight on, 0 = backlight off.
 */
void LCD_I2C_SetBacklight(uint8_t on);

#endif // LCD_I2C_H
