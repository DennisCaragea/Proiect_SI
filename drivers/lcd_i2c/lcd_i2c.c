#include "lcd_i2c.h"
#include "i2c.h"
#include "delay.h"

/*
 * PCF8574 backpack pin mapping to HD44780:
 *   P0 (bit 0) -> RS
 *   P1 (bit 1) -> RW
 *   P2 (bit 2) -> EN
 *   P3 (bit 3) -> Backlight
 *   P4 (bit 4) -> D4
 *   P5 (bit 5) -> D5
 *   P6 (bit 6) -> D6
 *   P7 (bit 7) -> D7
 */
#define LCD_BIT_RS 0x01
#define LCD_BIT_RW 0x02
#define LCD_BIT_EN 0x04
#define LCD_BIT_BL 0x08

static uint8_t s_addr;
static uint8_t s_backlight = LCD_BIT_BL;

// Row start addresses for HD44780
static const uint8_t s_row_offsets[2] = {0x00, 0x40};

static void pcf_write(uint8_t data) {
    I2C_Start(s_addr, I2C_WRITE);
    I2C_WriteByte(data | s_backlight);
    I2C_Stop();
}

static void pulse_en(uint8_t data) {
    pcf_write(data | LCD_BIT_EN);
    Delay(1);
    pcf_write(data & ~LCD_BIT_EN);
    Delay(1);
}

// Send a 4-bit nibble (upper bits of 'nibble' are placed on D4-D7)
static void write4bits(uint8_t nibble, uint8_t rs) {
    uint8_t data = (nibble << 4) | (rs ? LCD_BIT_RS : 0);
    pulse_en(data);
}

// Send a full byte as two 4-bit nibbles (high nibble first)
static void lcd_send(uint8_t val, uint8_t rs) {
    write4bits(val >> 4,   rs);
    write4bits(val & 0x0F, rs);
}

/**
 * @brief HD44780 4-bit initialization sequence over PCF8574 I2C backpack.
 *
 * Follows the datasheet power-on procedure: three 0x03 nibbles to force
 * 8-bit mode recognition, then switch to 4-bit, then configure the display.
 */
void LCD_I2C_Init(uint8_t addr) {
    s_addr = addr;

    Delay(50);

    write4bits(0x03, 0); Delay(5);
    write4bits(0x03, 0); Delay(5);
    write4bits(0x03, 0); Delay(2);
    write4bits(0x02, 0); Delay(2);

    lcd_send(0x28, 0); // Function Set: 4-bit, 2-line, 5x8 font
    lcd_send(0x0C, 0); // Display ON, cursor OFF, blink OFF
    lcd_send(0x01, 0); Delay(2); // Clear display
    lcd_send(0x06, 0); // Entry mode: cursor increment, no display shift
}

void LCD_I2C_Clear(void) {
    lcd_send(0x01, 0);
    Delay(2);
}

void LCD_I2C_SetCursor(uint8_t col, uint8_t row) {
    uint8_t addr = 0x80 | (col + s_row_offsets[row & 0x01]);
    lcd_send(addr, 0);
}

void LCD_I2C_PrintStr(const char *str) {
    while (*str)
        lcd_send((uint8_t)(*str++), 1);
}

void LCD_I2C_PrintInt(int16_t val) {
    char buf[8];
    char tmp[7];
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t neg = 0;

    if (val == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        LCD_I2C_PrintStr(buf);
        return;
    }

    if (val < 0) {
        neg = 1;
        val = (int16_t)(-val);
    }

    while (val > 0) {
        tmp[i++] = (char)('0' + (val % 10));
        val = (int16_t)(val / 10);
    }

    if (neg) buf[j++] = '-';
    while (i > 0) buf[j++] = tmp[--i];
    buf[j] = '\0';

    LCD_I2C_PrintStr(buf);
}

void LCD_I2C_SetBacklight(uint8_t on) {
    s_backlight = on ? LCD_BIT_BL : 0;
    pcf_write(0);
}
