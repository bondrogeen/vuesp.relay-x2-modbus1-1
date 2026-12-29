// AUTO-GENERATED from config/boards/*.yaml — do not edit by hand.
// Run: node scripts/generators/board-pins.mjs

export const BOARD_CAPABILITIES = [
  'input',
  'output',
  'bidirectional',
  'adc',
  'dac',
  'pwm',
  'onewire',
  'interrupt',
  'uart_rx',
  'uart_tx',
  'i2c_sda',
  'i2c_scl',
] as const;

export type TBoardCapability = (typeof BOARD_CAPABILITIES)[number];
export type TBoardMapId = 'esp32';

export interface IBoardUart {
  readonly id: number;
  readonly name: string;
  readonly system: boolean;
  readonly tx: boolean;
  readonly rx: boolean;
  readonly txOnly: boolean;
  readonly note: string;
}

export interface IBoardI2c {
  readonly supported: boolean;
  readonly frequencies: readonly number[];
  readonly sda: number | null;
  readonly scl: number | null;
  readonly note: string;
}

export interface IBoardOccupied {
  readonly gpio: number;
  readonly reason: string;
}

export interface IBoardPin {
  readonly gpio: number;
  readonly capabilities: readonly TBoardCapability[];
  readonly reserved: boolean;
  readonly reason: string | null;
  readonly note: string;
}

export interface IBoardMap {
  readonly id: TBoardMapId;
  readonly name: string;
  readonly boards: readonly string[];
  readonly note: string;
  readonly i2c: IBoardI2c;
  readonly uarts: readonly IBoardUart[];
  readonly occupied: readonly IBoardOccupied[];
  readonly pins: readonly IBoardPin[];
}

export interface IBoardPinFilterOptions {
  readonly includeReserved?: boolean;
}

export const BOARD_ALIASES: Readonly<Record<string, TBoardMapId>> = {
  'esp32': 'esp32',
};

export const BOARD_MAPS: Readonly<Record<TBoardMapId, IBoardMap>> = {
  "esp32": {
    "id": "esp32",
    "name": "ESP32",
    "boards": [
      "esp32"
    ],
    "note": "ESP32 (ESP32-WROOM, 4 MB flash). GPIO6-11 are SPI flash; GPIO24 and GPIO28-31 are not valid GPIOs. GPIO34-39 are input-only. ADC2 pins cannot be used while Wi-Fi is active. UART0/1/2 are available; DAC is on GPIO25/26.",
    "i2c": {
      "supported": true,
      "frequencies": [
        100000,
        400000
      ],
      "sda": 21,
      "scl": 22,
      "note": "Two hardware I2C controllers; default SDA GPIO21 / SCL GPIO22; pins are routable via the GPIO matrix."
    },
    "uarts": [
      {
        "id": 0,
        "name": "UART0",
        "system": true,
        "tx": true,
        "rx": true,
        "txOnly": false,
        "note": "Boot/console UART; default TX GPIO1 / RX GPIO3; remappable via the GPIO matrix."
      },
      {
        "id": 1,
        "name": "UART1",
        "system": false,
        "tx": true,
        "rx": true,
        "txOnly": false,
        "note": "Default TX GPIO10 / RX GPIO9 are flash pins; remap via the GPIO matrix."
      },
      {
        "id": 2,
        "name": "UART2",
        "system": false,
        "tx": true,
        "rx": true,
        "txOnly": false,
        "note": "Default TX GPIO17 / RX GPIO16; remappable via the GPIO matrix."
      }
    ],
    "occupied": [
      {
        "gpio": 1,
        "reason": "system-uart"
      },
      {
        "gpio": 3,
        "reason": "system-uart"
      },
      {
        "gpio": 6,
        "reason": "flash"
      },
      {
        "gpio": 7,
        "reason": "flash"
      },
      {
        "gpio": 8,
        "reason": "flash"
      },
      {
        "gpio": 9,
        "reason": "flash"
      },
      {
        "gpio": 10,
        "reason": "flash"
      },
      {
        "gpio": 11,
        "reason": "flash"
      },
      {
        "gpio": 24,
        "reason": "unavailable"
      },
      {
        "gpio": 28,
        "reason": "unavailable"
      },
      {
        "gpio": 29,
        "reason": "unavailable"
      },
      {
        "gpio": 30,
        "reason": "unavailable"
      },
      {
        "gpio": 31,
        "reason": "unavailable"
      }
    ],
    "pins": [
      {
        "gpio": 0,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "Strapping: boot mode. ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 1,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": true,
        "reason": "system-uart",
        "note": "UART0 TX (boot console)."
      },
      {
        "gpio": 2,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "Strapping: must be HIGH at reset. ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 3,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": true,
        "reason": "system-uart",
        "note": "UART0 RX (boot console)."
      },
      {
        "gpio": 4,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "Strapping: sampled at reset. ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 5,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "Strapping: sampled at reset. ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 6,
        "capabilities": [],
        "reserved": true,
        "reason": "flash",
        "note": "SPI flash (GPIO6-11); not usable."
      },
      {
        "gpio": 7,
        "capabilities": [],
        "reserved": true,
        "reason": "flash",
        "note": "SPI flash (GPIO6-11); not usable."
      },
      {
        "gpio": 8,
        "capabilities": [],
        "reserved": true,
        "reason": "flash",
        "note": "SPI flash (GPIO6-11); not usable."
      },
      {
        "gpio": 9,
        "capabilities": [],
        "reserved": true,
        "reason": "flash",
        "note": "SPI flash (GPIO6-11); UART1 default RX (remap via GPIO matrix)."
      },
      {
        "gpio": 10,
        "capabilities": [],
        "reserved": true,
        "reason": "flash",
        "note": "SPI flash (GPIO6-11); UART1 default TX (remap via GPIO matrix)."
      },
      {
        "gpio": 11,
        "capabilities": [],
        "reserved": true,
        "reason": "flash",
        "note": "SPI flash (GPIO6-11); not usable."
      },
      {
        "gpio": 12,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "Strapping (MTDI): flash voltage selection; must be LOW at reset. ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 13,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 14,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 15,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "Strapping (MTDO): must be LOW at reset. ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 16,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "UART2 default RX; may be used by PSRAM on WROVER modules."
      },
      {
        "gpio": 17,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "UART2 default TX; may be used by PSRAM on WROVER modules."
      },
      {
        "gpio": 18,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "VSPI SCK (common default)."
      },
      {
        "gpio": 19,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "VSPI MISO (common default)."
      },
      {
        "gpio": 20,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "Valid GPIO on ESP32-PICO-D4; not exposed on ESP32-WROOM-32 modules."
      },
      {
        "gpio": 21,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "Default I2C SDA."
      },
      {
        "gpio": 22,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "Default I2C SCL."
      },
      {
        "gpio": 23,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "VSPI MOSI (common default)."
      },
      {
        "gpio": 24,
        "capabilities": [],
        "reserved": true,
        "reason": "unavailable",
        "note": "Not a valid GPIO on ESP32."
      },
      {
        "gpio": 25,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "dac",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "ADC2 / DAC1; ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 26,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "dac",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "ADC2 / DAC2; ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 27,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "ADC2 unavailable while Wi-Fi is active."
      },
      {
        "gpio": 28,
        "capabilities": [],
        "reserved": true,
        "reason": "unavailable",
        "note": "Not a valid GPIO on ESP32."
      },
      {
        "gpio": 29,
        "capabilities": [],
        "reserved": true,
        "reason": "unavailable",
        "note": "Not a valid GPIO on ESP32."
      },
      {
        "gpio": 30,
        "capabilities": [],
        "reserved": true,
        "reason": "unavailable",
        "note": "Not a valid GPIO on ESP32."
      },
      {
        "gpio": 31,
        "capabilities": [],
        "reserved": true,
        "reason": "unavailable",
        "note": "Not a valid GPIO on ESP32."
      },
      {
        "gpio": 32,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "ADC1."
      },
      {
        "gpio": 33,
        "capabilities": [
          "input",
          "output",
          "bidirectional",
          "adc",
          "pwm",
          "onewire",
          "interrupt",
          "uart_rx",
          "uart_tx",
          "i2c_sda",
          "i2c_scl"
        ],
        "reserved": false,
        "reason": null,
        "note": "ADC1."
      },
      {
        "gpio": 34,
        "capabilities": [
          "input",
          "adc",
          "interrupt",
          "uart_rx"
        ],
        "reserved": false,
        "reason": null,
        "note": "Input-only: no output, no internal pull-up/pull-down; ADC1."
      },
      {
        "gpio": 35,
        "capabilities": [
          "input",
          "adc",
          "interrupt",
          "uart_rx"
        ],
        "reserved": false,
        "reason": null,
        "note": "Input-only: no output, no internal pull-up/pull-down; ADC1."
      },
      {
        "gpio": 36,
        "capabilities": [
          "input",
          "adc",
          "interrupt",
          "uart_rx"
        ],
        "reserved": false,
        "reason": null,
        "note": "Input-only: no output, no internal pull-up/pull-down; ADC1."
      },
      {
        "gpio": 37,
        "capabilities": [
          "input",
          "adc",
          "interrupt",
          "uart_rx"
        ],
        "reserved": false,
        "reason": null,
        "note": "Input-only: no output, no internal pull-up/pull-down; ADC1."
      },
      {
        "gpio": 38,
        "capabilities": [
          "input",
          "adc",
          "interrupt",
          "uart_rx"
        ],
        "reserved": false,
        "reason": null,
        "note": "Input-only: no output, no internal pull-up/pull-down; ADC1."
      },
      {
        "gpio": 39,
        "capabilities": [
          "input",
          "adc",
          "interrupt",
          "uart_rx"
        ],
        "reserved": false,
        "reason": null,
        "note": "Input-only: no output, no internal pull-up/pull-down; ADC1."
      }
    ]
  }
};

export const getBoardMap = (board: string): IBoardMap | undefined => {
  const alias = BOARD_ALIASES[board];
  if (alias) return BOARD_MAPS[alias];
  if (board in BOARD_MAPS) return BOARD_MAPS[board as TBoardMapId];
  return undefined;
};

export const getBoardUarts = (board: string): readonly IBoardUart[] =>
  getBoardMap(board)?.uarts ?? [];

export const getBoardPin = (board: string, gpio: number): IBoardPin | undefined =>
  getBoardMap(board)?.pins.find((pin) => pin.gpio === gpio);

export const pinHasCapability = (pin: IBoardPin, capability: TBoardCapability): boolean =>
  pin.capabilities.includes(capability);

export const boardHasPinCapability = (
  board: string,
  gpio: number,
  capability: TBoardCapability,
): boolean => {
  const pin = getBoardPin(board, gpio);
  return pin ? pinHasCapability(pin, capability) : false;
};

export const filterBoardPins = (
  board: string,
  capabilities: readonly TBoardCapability[] = [],
  options: IBoardPinFilterOptions = {},
): readonly IBoardPin[] => {
  const map = getBoardMap(board);
  if (!map) return [];
  const includeReserved = options.includeReserved === true;
  return map.pins.filter(
    (pin) =>
      (includeReserved || !pin.reserved) &&
      capabilities.every((capability) => pinHasCapability(pin, capability)),
  );
};
