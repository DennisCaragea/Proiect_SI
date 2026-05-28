#include "bsp/bsp.h"
#include "drivers/gpio/gpio.h"
#include "drivers/timer/timer0.h"
#include "drivers/adc/adc.h"
#include "drivers/i2c/i2c.h"
#include "drivers/lcd/lcd_i2c.h"
#include "drivers/thermistor/thermistor.h"

// Temperature threshold for the alert LED (degrees Celsius)
#define TEMP_ALERT_THRESHOLD 30

// How often to sample the sensor and refresh the LCD (milliseconds)
#define SAMPLE_INTERVAL_MS   1000UL

// ─── helpers ────────────────────────────────────────────────────────────────

// Print a right-padded string that always fills exactly 'width' characters.
// Prevents leftover characters when shorter strings replace longer ones.
static void lcd_print_padded(const char *str, uint8_t width) {
    uint8_t written = 0;
    while (*str && written < width) {
        LCD_I2C_PrintStr((char[]){*str++, '\0'});
        written++;
    }
    while (written++ < width)
        LCD_I2C_PrintStr(" ");
}

// ─── main ────────────────────────────────────────────────────────────────────

int main(void) {
    // System tick (1 ms resolution via Timer0 CTC + ISR)
    Timer0_Init();

    // 10-bit ADC, AVCC reference, prescaler 128
    ADC_Init();

    // Built-in LED on D13 as temperature alert output
    GPIO_Init(LED_BUILTIN, GPIO_OUTPUT);
    GPIO_Write(LED_BUILTIN, GPIO_LOW);

    // I2C at 100 kHz (standard mode)
    I2C_Init(100000UL);

    // LCD 1602 on default PCF8574 address 0x27
    LCD_I2C_Init(LCD_I2C_ADDR_DEFAULT);

    // Splash screen
    LCD_I2C_SetCursor(0, 0);
    LCD_I2C_PrintStr("  Temp Monitor  ");
    LCD_I2C_SetCursor(0, 1);
    LCD_I2C_PrintStr(" Initializing.. ");

    // Give the sensor time to stabilise after power-on
    uint32_t boot_start = Millis();
    while (Millis() - boot_start < 2000UL);

    LCD_I2C_Clear();

    uint32_t last_sample = 0;

    while (1) {
        if (Millis() - last_sample >= SAMPLE_INTERVAL_MS) {
            last_sample = Millis();

            int16_t temp = Thermistor_ReadCelsius();

            // ── Row 0: temperature value ────────────────────────────────
            LCD_I2C_SetCursor(0, 0);
            LCD_I2C_PrintStr("Temp: ");
            LCD_I2C_PrintInt(temp);
            LCD_I2C_PrintStr(" C");
            // Pad to 16 characters to clear any leftover digits
            if (temp < 10 && temp > -10)
                LCD_I2C_PrintStr("        ");  // 8 spaces: "Temp: X C       "
            else if (temp < 100 && temp > -100)
                LCD_I2C_PrintStr("       ");   // 7 spaces
            else
                LCD_I2C_PrintStr("      ");    // 6 spaces

            // ── Row 1: status / alert ───────────────────────────────────
            LCD_I2C_SetCursor(0, 1);

            if (temp == -127) {
                lcd_print_padded("Senzor eroare!  ", LCD_COLS);
                GPIO_Write(LED_BUILTIN, GPIO_LOW);
            } else if (temp > TEMP_ALERT_THRESHOLD) {
                lcd_print_padded("! ALERTA: CALD !", LCD_COLS);
                GPIO_Write(LED_BUILTIN, GPIO_HIGH);
            } else {
                lcd_print_padded("Status: Normal  ", LCD_COLS);
                GPIO_Write(LED_BUILTIN, GPIO_LOW);
            }
        }
    }
}
