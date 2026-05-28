# Embedded Systems Course — ATmega328P Driver Library

Laborator de Sisteme Încorporate pentru studenții de la Automatică și Informatică Aplicată, Facultatea de Automatică, Calculatoare și Electronică, Universitatea din Craiova.

Studenti: Caragea Dennis
          David Eduard
Grupa: 3.3A
Specializare: Automatica si Informatica Aplicata

Dacă ești student: forkuiește acest repository și folosește-l pentru laboratoare, teme și curs.

Ai găsit un bug sau vrei să contribui? Deschide un issue și/sau trimite un pull request.

[![Run Tests](https://github.com/mamuleanu/embedded-systems-course-atmega328p/actions/workflows/tests.yml/badge.svg)](https://github.com/mamuleanu/embedded-systems-course-atmega328p/actions/workflows/tests.yml)

---

## Caracteristici

- **Fără librării Arduino**: manipulare directă a registrelor pentru control maxim.
- **Drivere modulare**: fiecare periferic are propriul director cu `.h` și `.c`.
  | Driver | Funcționalitate |
  |---|---|
  | **GPIO** | Init, Write, Read, Toggle pe PORTB/C/D |
  | **Timer0** | System tick 1ms — `Millis()` în mod CTC |
  | **Timer1/2** | Timere de uz general (16-bit / 8-bit) |
  | **PWM** | Wrapper pentru generare PWM pe Timer1 și Timer2 |
  | **ADC** | Conversie analogică 10-bit, blocare până la finalizare |
  | **I2C (TWI)** | Master I2C hardware la orice frecvență SCL |
  | **LCD 1602** | Afișaj HD44780 prin backpack PCF8574 pe I2C, mod 4-bit |
  | **Thermistor** | Citire NTC 10 kΩ + conversie Celsius (ecuația Beta) |
  | **EEPROM** | Read, Write, Update (protecție la uzură) |
  | **Interrupts** | Întreruperi externe INT0/INT1 cu callback |
  | **USART** | Comunicare serială cu init, transmit, receive |

- **Board Support Package (BSP)**: mapare pini pentru **Arduino Nano** și **Uno**.
- **Build system robust**: `Makefile` pentru compilare, flash și teste.
- **Unit testing pe host**: teste fără hardware real, cu mock-uri pentru registre AVR.
- **Code Coverage**: rapoarte HTML cu `lcov`.

---

## Aplicație demo — Monitor de temperatură

`src/main.c` implementează un monitor de temperatură ambiental care:

1. Citește temperatura de la un **termistor NTC 10 kΩ** conectat pe pinul **A0** (canal ADC 0) printr-un divizor de tensiune cu rezistor de 10 kΩ la Vcc.
2. Afișează valoarea în grade Celsius pe un **LCD 1602** conectat prin **I2C** (backpack PCF8574, adresă 0x27) — pinii **A4 (SDA)** și **A5 (SCL)**.
3. Dacă temperatura depășește **30 °C**, aprinde **LED-ul integrat** (D13) și afișează alertă pe LCD; altfel îl stinge.
4. Actualizare la fiecare **1 secundă**, fără blocare (`Millis()` non-blocking).

### Schema de cablare

```
ATmega328P / Arduino Nano
│
├── A0  ──┬── Termistor NTC 10 kΩ ── GND
│         └── Rezistor 10 kΩ ──────── Vcc (5V)
│
├── A4 (SDA) ──── SDA (PCF8574 backpack)
├── A5 (SCL) ──── SCL (PCF8574 backpack)
│                     │
│               LCD 1602 (prin backpack I2C)
│
└── D13 ──── LED integrat pe placă (indicator alertă > 30 °C)
```

### Comportament LCD

| Condiție | Rândul 0 | Rândul 1 |
|---|---|---|
| Normal (≤ 30 °C) | `Temp: 24 C` | `Status: Normal` |
| Alertă (> 30 °C) | `Temp: 33 C` | `! ALERTA: CALD !` |
| Eroare senzor | `Temp: -127 C` | `Senzor eroare!` |

---

## Structura proiectului

```
├── bsp/                        # Board definitions
│   ├── bsp.h                   # Auto-select board via BOARD_NANO / BOARD_UNO
│   ├── nano.h                  # Mapare pini Arduino Nano (D0-D13, A0-A5)
│   └── uno.h                   # Mapare pini Arduino Uno
│
├── drivers/                    # Hardware Abstraction Layer
│   ├── adc/                    # ADC 10-bit
│   ├── eeprom/                 # EEPROM read/write/update
│   ├── gpio/                   # GPIO init/read/write/toggle
│   ├── i2c/                    # I2C (TWI) master driver
│   ├── interrupt/              # Întreruperi externe INT0/INT1
│   ├── lcd/                    # LCD 1602 via PCF8574 I2C backpack
│   ├── pwm/                    # PWM wrapper Timer1/Timer2
│   ├── thermistor/             # NTC 10 kΩ — citire + ecuația Beta
│   ├── timer/                  # Timer0 (Millis), Timer1, Timer2
│   └── usart/                  # USART serial
│
├── src/
│   └── main.c                  # Aplicație: monitor temperatură cu LCD și LED alertă
│
├── test/                       # Unit tests & mocks
│   ├── mocks/                  # Registre AVR simulate (host GCC)
│   ├── framework/              # Mini test runner
│   └── test_*.c
│
├── utils/
│   ├── utils.h                 # Macro-uri manipulare biți (SET_BIT, CLEAR_BIT…)
│   └── delay.h / delay.c       # Delay software blocat
│
└── Makefile
```

---

## Build & Flash

### Dependențe
- `avr-gcc` toolchain
- `avrdude`
- `make`

### Comenzi
| Comandă | Descriere |
|---|---|
| `make all BOARD=nano` | Compilează proiectul pentru Arduino Nano. |
| `make all BOARD=uno` | Compilează proiectul pentru Arduino Uno. |
| `make flash` | Flash firmware pe placă (ajustează `PORT` în Makefile). |
| `make clean` | Șterge artefactele de build. |

---

## Testing & Coverage

Testele rulează pe mașina host (Mac/Linux) prin mock-uri pentru registrele AVR.

### Dependențe (pentru coverage)
- `gcc`
- `lcov` (`brew install lcov`)

### Comenzi
| Comandă | Descriere |
|---|---|
| `make test` | Compilează și rulează toate testele unitare (GPIO, PWM). |
| `make coverage` | Rulează testele și generează date de acoperire. |
| `make coverage-html` | Generează raport HTML vizual al acoperirii codului. |

![Code Coverage Example](/img/code_coverage_example.png)

---

## Roadmap

- [x] GPIO driver
- [x] ADC driver
- [x] EEPROM driver
- [x] Interrupt driver
- [x] Timer driver (Timer0 / Timer1 / Timer2)
- [x] PWM driver
- [x] I2C (TWI) driver
- [x] LCD 1602 driver (I2C / PCF8574)
- [x] Thermistor NTC driver
- [x] USART driver
- [ ] SPI driver
- [ ] Teste unitare pentru I2C, LCD, Thermistor

---

## Exemple de utilizare

### Monitor temperatură (aplicația curentă)

```c
#include "bsp/bsp.h"
#include "drivers/gpio/gpio.h"
#include "drivers/timer/timer0.h"
#include "drivers/adc/adc.h"
#include "drivers/i2c/i2c.h"
#include "drivers/lcd/lcd_i2c.h"
#include "drivers/thermistor/thermistor.h"

int main(void) {
    Timer0_Init();
    ADC_Init();
    GPIO_Init(LED_BUILTIN, GPIO_OUTPUT);
    I2C_Init(100000UL);
    LCD_I2C_Init(LCD_I2C_ADDR_DEFAULT);

    while (1) {
        int16_t temp = Thermistor_ReadCelsius();
        LCD_I2C_SetCursor(0, 0);
        LCD_I2C_PrintStr("Temp: ");
        LCD_I2C_PrintInt(temp);
        LCD_I2C_PrintStr(" C");

        if (temp > 30)
            GPIO_Write(LED_BUILTIN, GPIO_HIGH);
        else
            GPIO_Write(LED_BUILTIN, GPIO_LOW);
    }
}
```

### Blink LED cu Millis() (non-blocking)

```c
#include "drivers/gpio/gpio.h"
#include "drivers/timer/timer0.h"
#include "bsp/nano.h"

int main(void) {
    Timer0_Init();
    GPIO_Init(LED_BUILTIN, GPIO_OUTPUT);
    uint32_t last_time = 0;
    while (1) {
        if (Millis() - last_time >= 1000) {
            last_time = Millis();
            GPIO_Toggle(LED_BUILTIN);
        }
    }
}
```

### PWM — Servo / LED dimming

```c
#include "drivers/pwm/pwm.h"
#include "bsp/uno.h"

int main(void) {
    PWM_Init(UNO_D9, 50);         // 50 Hz pentru servo pe D9
    PWM_SetDutyCycle(UNO_D9, 19); // Puls ~1.5 ms (neutru)

    PWM_Init(UNO_D11, 1000);          // 1 kHz pentru dimming LED pe D11
    PWM_SetDutyCycle(UNO_D11, 128);   // 50% duty cycle
}
```
