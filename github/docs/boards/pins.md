<!-- AUTO-GENERATED from config/boards/*.yaml — do not edit by hand. -->
<!-- Run: node scripts/generators/board-pins.mjs -->

# Карта пинов плат

Единая карта доступных GPIO и периферии для всех поддерживаемых плат.
`config/boards/*.yaml` — источник истины для веб-фильтрации выбора пинов
(I2C/UART/ADC/PWM/OneWire и т.д.) и для валидации в прошивке.

- Исходные описания и формат: [`config/boards/README.md`](../../../config/boards/README.md);
- веб: `vue/src/generated/boardPins.ts` (`BOARD_MAPS`, `filterBoardPins`, `boardHasPinCapability`);
- прошивка: `src/generated/boardPins.h` (`BoardInfo`, `BoardPin`, `BoardUart`);
- перегенерация: `cd vue && npm run board-pins`, проверка: `npm run board-pins:check`.

## Сводка

| Карта | `project.board` | UART | I2C | Занято пинов |
| --- | --- | --- | --- | --- |
| `esp32` | `esp32` | UART0 (system), UART1, UART2 | 100 кГц, 400 кГц | 13 |

## ESP32 (`esp32`)

Платы: `esp32`.

ESP32 (ESP32-WROOM, 4 MB flash). GPIO6-11 are SPI flash; GPIO24 and GPIO28-31 are not valid GPIOs. GPIO34-39 are input-only. ADC2 pins cannot be used while Wi-Fi is active. UART0/1/2 are available; DAC is on GPIO25/26.

### UART

| ID | Контроллер | Системный | TX | RX | Только TX | Примечание |
| --- | --- | --- | --- | --- | --- | --- |
| 0 | UART0 | да | да | да | нет | Boot/console UART; default TX GPIO1 / RX GPIO3; remappable via the GPIO matrix. |
| 1 | UART1 | нет | да | да | нет | Default TX GPIO10 / RX GPIO9 are flash pins; remap via the GPIO matrix. |
| 2 | UART2 | нет | да | да | нет | Default TX GPIO17 / RX GPIO16; remappable via the GPIO matrix. |

### I2C

Поддержка: да. Допустимые частоты: 100 кГц (100000 Гц), 400 кГц (400000 Гц).

Two hardware I2C controllers; default SDA GPIO21 / SCL GPIO22; pins are routable via the GPIO matrix.

### Занятые пины

| GPIO | Причина | Примечание |
| --- | --- | --- |
| 1 | system-uart | UART0 TX (boot console). |
| 3 | system-uart | UART0 RX (boot console). |
| 6 | flash | SPI flash (GPIO6-11); not usable. |
| 7 | flash | SPI flash (GPIO6-11); not usable. |
| 8 | flash | SPI flash (GPIO6-11); not usable. |
| 9 | flash | SPI flash (GPIO6-11); UART1 default RX (remap via GPIO matrix). |
| 10 | flash | SPI flash (GPIO6-11); UART1 default TX (remap via GPIO matrix). |
| 11 | flash | SPI flash (GPIO6-11); not usable. |
| 24 | unavailable | Not a valid GPIO on ESP32. |
| 28 | unavailable | Not a valid GPIO on ESP32. |
| 29 | unavailable | Not a valid GPIO on ESP32. |
| 30 | unavailable | Not a valid GPIO on ESP32. |
| 31 | unavailable | Not a valid GPIO on ESP32. |

### Пины

| GPIO | Reserved | Причина | Capabilities | Примечание |
| --- | --- | --- | --- | --- |
| 0 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | Strapping: boot mode. ADC2 unavailable while Wi-Fi is active. |
| 1 | да | system-uart | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | UART0 TX (boot console). |
| 2 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | Strapping: must be HIGH at reset. ADC2 unavailable while Wi-Fi is active. |
| 3 | да | system-uart | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | UART0 RX (boot console). |
| 4 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | Strapping: sampled at reset. ADC2 unavailable while Wi-Fi is active. |
| 5 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | Strapping: sampled at reset. ADC2 unavailable while Wi-Fi is active. |
| 6 | да | flash | — | SPI flash (GPIO6-11); not usable. |
| 7 | да | flash | — | SPI flash (GPIO6-11); not usable. |
| 8 | да | flash | — | SPI flash (GPIO6-11); not usable. |
| 9 | да | flash | — | SPI flash (GPIO6-11); UART1 default RX (remap via GPIO matrix). |
| 10 | да | flash | — | SPI flash (GPIO6-11); UART1 default TX (remap via GPIO matrix). |
| 11 | да | flash | — | SPI flash (GPIO6-11); not usable. |
| 12 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | Strapping (MTDI): flash voltage selection; must be LOW at reset. ADC2 unavailable while Wi-Fi is active. |
| 13 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | ADC2 unavailable while Wi-Fi is active. |
| 14 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | ADC2 unavailable while Wi-Fi is active. |
| 15 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | Strapping (MTDO): must be LOW at reset. ADC2 unavailable while Wi-Fi is active. |
| 16 | нет | — | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | UART2 default RX; may be used by PSRAM on WROVER modules. |
| 17 | нет | — | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | UART2 default TX; may be used by PSRAM on WROVER modules. |
| 18 | нет | — | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | VSPI SCK (common default). |
| 19 | нет | — | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | VSPI MISO (common default). |
| 20 | нет | — | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | Valid GPIO on ESP32-PICO-D4; not exposed on ESP32-WROOM-32 modules. |
| 21 | нет | — | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | Default I2C SDA. |
| 22 | нет | — | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | Default I2C SCL. |
| 23 | нет | — | `input`, `output`, `bidirectional`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | VSPI MOSI (common default). |
| 24 | да | unavailable | — | Not a valid GPIO on ESP32. |
| 25 | нет | — | `input`, `output`, `bidirectional`, `adc`, `dac`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | ADC2 / DAC1; ADC2 unavailable while Wi-Fi is active. |
| 26 | нет | — | `input`, `output`, `bidirectional`, `adc`, `dac`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | ADC2 / DAC2; ADC2 unavailable while Wi-Fi is active. |
| 27 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | ADC2 unavailable while Wi-Fi is active. |
| 28 | да | unavailable | — | Not a valid GPIO on ESP32. |
| 29 | да | unavailable | — | Not a valid GPIO on ESP32. |
| 30 | да | unavailable | — | Not a valid GPIO on ESP32. |
| 31 | да | unavailable | — | Not a valid GPIO on ESP32. |
| 32 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | ADC1. |
| 33 | нет | — | `input`, `output`, `bidirectional`, `adc`, `pwm`, `onewire`, `interrupt`, `uart_rx`, `uart_tx`, `i2c_sda`, `i2c_scl` | ADC1. |
| 34 | нет | — | `input`, `adc`, `interrupt`, `uart_rx` | Input-only: no output, no internal pull-up/pull-down; ADC1. |
| 35 | нет | — | `input`, `adc`, `interrupt`, `uart_rx` | Input-only: no output, no internal pull-up/pull-down; ADC1. |
| 36 | нет | — | `input`, `adc`, `interrupt`, `uart_rx` | Input-only: no output, no internal pull-up/pull-down; ADC1. |
| 37 | нет | — | `input`, `adc`, `interrupt`, `uart_rx` | Input-only: no output, no internal pull-up/pull-down; ADC1. |
| 38 | нет | — | `input`, `adc`, `interrupt`, `uart_rx` | Input-only: no output, no internal pull-up/pull-down; ADC1. |
| 39 | нет | — | `input`, `adc`, `interrupt`, `uart_rx` | Input-only: no output, no internal pull-up/pull-down; ADC1. |
