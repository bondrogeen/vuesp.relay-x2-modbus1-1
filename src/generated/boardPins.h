#ifndef VUESP_GENERATED_BOARD_PINS_H
#define VUESP_GENERATED_BOARD_PINS_H

// AUTO-GENERATED from config/boards/*.yaml — do not edit by hand.
// Run: node scripts/generators/board-pins.mjs

#include <stdint.h>

enum BoardMapId : uint8_t {
  BOARD_MAP_ESP32 = 0,
  BOARD_MAP_COUNT = 1,
};

enum BoardCapability : uint16_t {
  BOARD_CAP_INPUT = 1u << 0,
  BOARD_CAP_OUTPUT = 1u << 1,
  BOARD_CAP_BIDIRECTIONAL = 1u << 2,
  BOARD_CAP_ADC = 1u << 3,
  BOARD_CAP_DAC = 1u << 4,
  BOARD_CAP_PWM = 1u << 5,
  BOARD_CAP_ONEWIRE = 1u << 6,
  BOARD_CAP_INTERRUPT = 1u << 7,
  BOARD_CAP_UART_RX = 1u << 8,
  BOARD_CAP_UART_TX = 1u << 9,
  BOARD_CAP_I2C_SDA = 1u << 10,
  BOARD_CAP_I2C_SCL = 1u << 11,
};

struct BoardOccupied {
  uint8_t gpio;
  const char* reason;
};

struct BoardPin {
  uint8_t gpio;
  uint16_t caps;
  bool reserved;
  const char* reason;  // nullptr when not reserved
  const char* note;
};

struct BoardUart {
  uint8_t id;
  const char* name;
  bool system;
  bool tx;
  bool rx;
  bool txOnly;
  const char* note;
};

struct BoardInfo {
  BoardMapId id;
  const char* name;
  const char* const* boards;
  uint8_t boardCount;
  const char* note;
  bool i2cSupported;
  const uint32_t* i2cFrequencies;
  uint8_t i2cFrequencyCount;
  const char* i2cNote;
  int8_t i2cDefaultSda;
  int8_t i2cDefaultScl;
  const BoardUart* uarts;
  uint8_t uartCount;
  const BoardOccupied* occupied;
  uint8_t occupiedCount;
  const BoardPin* pins;
  uint8_t pinCount;
};

static const char* const kEsp32Boards[] = {
    "esp32",
};

static const uint32_t kEsp32I2cFrequencies[] = {
    100000u,
    400000u,
};

static const BoardUart kEsp32Uarts[] = {
    {0, "UART0", true, true, true, false, "Boot/console UART; default TX GPIO1 / RX GPIO3; remappable via the GPIO matrix."},
    {1, "UART1", false, true, true, false, "Default TX GPIO10 / RX GPIO9 are flash pins; remap via the GPIO matrix."},
    {2, "UART2", false, true, true, false, "Default TX GPIO17 / RX GPIO16; remappable via the GPIO matrix."},
};

static const BoardOccupied kEsp32Occupied[] = {
    {1, "system-uart"},
    {3, "system-uart"},
    {6, "flash"},
    {7, "flash"},
    {8, "flash"},
    {9, "flash"},
    {10, "flash"},
    {11, "flash"},
    {24, "unavailable"},
    {28, "unavailable"},
    {29, "unavailable"},
    {30, "unavailable"},
    {31, "unavailable"},
};

static const BoardPin kEsp32Pins[] = {
    {0, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "Strapping: boot mode. ADC2 unavailable while Wi-Fi is active."},
    {1, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), true, "system-uart", "UART0 TX (boot console)."},
    {2, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "Strapping: must be HIGH at reset. ADC2 unavailable while Wi-Fi is active."},
    {3, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), true, "system-uart", "UART0 RX (boot console)."},
    {4, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "Strapping: sampled at reset. ADC2 unavailable while Wi-Fi is active."},
    {5, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "Strapping: sampled at reset. ADC2 unavailable while Wi-Fi is active."},
    {6, 0, true, "flash", "SPI flash (GPIO6-11); not usable."},
    {7, 0, true, "flash", "SPI flash (GPIO6-11); not usable."},
    {8, 0, true, "flash", "SPI flash (GPIO6-11); not usable."},
    {9, 0, true, "flash", "SPI flash (GPIO6-11); UART1 default RX (remap via GPIO matrix)."},
    {10, 0, true, "flash", "SPI flash (GPIO6-11); UART1 default TX (remap via GPIO matrix)."},
    {11, 0, true, "flash", "SPI flash (GPIO6-11); not usable."},
    {12, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "Strapping (MTDI): flash voltage selection; must be LOW at reset. ADC2 unavailable while Wi-Fi is active."},
    {13, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "ADC2 unavailable while Wi-Fi is active."},
    {14, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "ADC2 unavailable while Wi-Fi is active."},
    {15, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "Strapping (MTDO): must be LOW at reset. ADC2 unavailable while Wi-Fi is active."},
    {16, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "UART2 default RX; may be used by PSRAM on WROVER modules."},
    {17, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "UART2 default TX; may be used by PSRAM on WROVER modules."},
    {18, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "VSPI SCK (common default)."},
    {19, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "VSPI MISO (common default)."},
    {20, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "Valid GPIO on ESP32-PICO-D4; not exposed on ESP32-WROOM-32 modules."},
    {21, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "Default I2C SDA."},
    {22, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "Default I2C SCL."},
    {23, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "VSPI MOSI (common default)."},
    {24, 0, true, "unavailable", "Not a valid GPIO on ESP32."},
    {25, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_DAC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "ADC2 / DAC1; ADC2 unavailable while Wi-Fi is active."},
    {26, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_DAC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "ADC2 / DAC2; ADC2 unavailable while Wi-Fi is active."},
    {27, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "ADC2 unavailable while Wi-Fi is active."},
    {28, 0, true, "unavailable", "Not a valid GPIO on ESP32."},
    {29, 0, true, "unavailable", "Not a valid GPIO on ESP32."},
    {30, 0, true, "unavailable", "Not a valid GPIO on ESP32."},
    {31, 0, true, "unavailable", "Not a valid GPIO on ESP32."},
    {32, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "ADC1."},
    {33, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_OUTPUT | BOARD_CAP_BIDIRECTIONAL | BOARD_CAP_ADC | BOARD_CAP_PWM | BOARD_CAP_ONEWIRE | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX | BOARD_CAP_UART_TX | BOARD_CAP_I2C_SDA | BOARD_CAP_I2C_SCL), false, nullptr, "ADC1."},
    {34, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_ADC | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX), false, nullptr, "Input-only: no output, no internal pull-up/pull-down; ADC1."},
    {35, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_ADC | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX), false, nullptr, "Input-only: no output, no internal pull-up/pull-down; ADC1."},
    {36, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_ADC | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX), false, nullptr, "Input-only: no output, no internal pull-up/pull-down; ADC1."},
    {37, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_ADC | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX), false, nullptr, "Input-only: no output, no internal pull-up/pull-down; ADC1."},
    {38, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_ADC | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX), false, nullptr, "Input-only: no output, no internal pull-up/pull-down; ADC1."},
    {39, (uint16_t)(BOARD_CAP_INPUT | BOARD_CAP_ADC | BOARD_CAP_INTERRUPT | BOARD_CAP_UART_RX), false, nullptr, "Input-only: no output, no internal pull-up/pull-down; ADC1."},
};

static const BoardInfo kEsp32Info = {
    BOARD_MAP_ESP32,
    "ESP32",
    kEsp32Boards,
    1,
    "ESP32 (ESP32-WROOM, 4 MB flash). GPIO6-11 are SPI flash; GPIO24 and GPIO28-31 are not valid GPIOs. GPIO34-39 are input-only. ADC2 pins cannot be used while Wi-Fi is active. UART0/1/2 are available; DAC is on GPIO25/26.",
    true,
    kEsp32I2cFrequencies,
    2,
    "Two hardware I2C controllers; default SDA GPIO21 / SCL GPIO22; pins are routable via the GPIO matrix.",
    21,
    22,
    kEsp32Uarts,
    3,
    kEsp32Occupied,
    13,
    kEsp32Pins,
    40,
};

static const BoardInfo* const kBoardMaps[BOARD_MAP_COUNT] = {
    &kEsp32Info,
};

static inline const BoardInfo* boardMapGet(BoardMapId id) {
  const uint8_t index = (uint8_t)id;
  return index < (uint8_t)BOARD_MAP_COUNT ? kBoardMaps[index] : nullptr;
}

static inline const BoardPin* boardMapFindPin(const BoardInfo& board, uint8_t gpio) {
  for (uint8_t i = 0; i < board.pinCount; i++) {
    if (board.pins[i].gpio == gpio) return &board.pins[i];
  }
  return nullptr;
}

static inline bool boardMapPinHasCapability(const BoardPin* pin, uint16_t capability) {
  return pin != nullptr && (pin->caps & capability) != 0;
}

#endif
