#include "thermistor.h"
#include "adc.h"
#include <math.h>
#include <stdint.h>

#define ADC_MAX        1023.0f
#define T0_KELVIN      (THERMISTOR_T0_CELSIUS + 273.15f)
#define R_FIXED        ((float)THERMISTOR_R_FIXED_OHM)
#define R0             ((float)THERMISTOR_R0_OHM)
#define BETA           ((float)THERMISTOR_BETA)

/**
 * @brief Beta equation: T = 1 / (1/T0 + ln(R/R0) / B)
 *
 * Voltage divider wiring assumed:
 *   Vcc -> R_FIXED (10 kΩ) -> ADC pin -> Thermistor -> GND
 *
 * R_thermistor = R_FIXED * ADC / (ADC_MAX - ADC)
 */
int16_t Thermistor_ReadCelsius(void) {
    uint16_t raw = ADC_Read(THERMISTOR_ADC_CHANNEL);

    // Protect against division by zero (open or short circuit)
    if (raw == 0 || raw == 1023)
        return -127;

    float R = R_FIXED * ((float)raw / (ADC_MAX - (float)raw));
    float T_kelvin = 1.0f / (1.0f / T0_KELVIN + logf(R / R0) / BETA);

    return (int16_t)(T_kelvin - 273.15f);
}
