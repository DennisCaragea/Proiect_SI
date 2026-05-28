#ifndef THERMISTOR_H
#define THERMISTOR_H

#include <stdint.h>

// ADC channel connected to the thermistor voltage divider (A0)
#define THERMISTOR_ADC_CHANNEL 0

// Voltage divider: Vcc -> R_FIXED -> ADC pin -> Thermistor -> GND
#define THERMISTOR_R_FIXED_OHM 10000UL  // 10 kΩ series resistor
#define THERMISTOR_R0_OHM      10000UL  // Nominal resistance at T0 (10 kΩ)
#define THERMISTOR_T0_CELSIUS  25       // Nominal temperature in °C
#define THERMISTOR_BETA        3950     // Beta coefficient (typical for 10 kΩ NTC)

/**
 * @brief Read temperature from the NTC thermistor using the Beta equation.
 *
 * Uses the ADC to sample the voltage divider and applies:
 *   1/T = 1/T0 + (1/B) * ln(R/R0)
 *
 * ADC_Init() must be called before this function.
 *
 * @return Temperature in whole degrees Celsius (int16_t).
 *         Returns -127 on ADC saturation (open/short circuit).
 */
int16_t Thermistor_ReadCelsius(void);

#endif // THERMISTOR_H
