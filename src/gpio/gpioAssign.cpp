#include "./gpioInternal.h"

#include "../utils/log.h"
#include "./servicePins.h"
#if VUESP_MODBUS
#include "../generated/modbusMapConfig.h"
#endif

// Default service pin assignment: the shared UART channel used by Modbus.
// The board has no I2C, serial console or USB bridge.
static bool setPortService(uint8_t gpio, uint8_t role, uint8_t channel, uint8_t owner,
                           bool force) {
  Port* portPtr = findPortByGpio(gpio);
  if (!portPtr) return false;
  if (isFixedGpio(gpio)) return false;
  if (!force && servicePinIsService(*portPtr)) return false;
  portPtr->role = role;
  portPtr->channel = channel;
  portPtr->owner = owner;
  servicePinNormalize(*portPtr);
  return true;
}

static bool uartChannelFree(uint8_t channel) {
  for (int i = 0; i < ports_len; i++) {
    const Port& p = ports[i];
    if (!servicePinIsService(p)) continue;
    if (p.channel == channel) return false;
  }
  return true;
}

static bool assignDefaultUart(uint8_t channel, uint8_t rxPin, uint8_t txPin,
                              int8_t dePin) {
  const BoardInfo* board = servicePinsCurrentBoard();
  if (!board) return false;
  if (rxPin == txPin) return false;
  if (dePin >= 0 && (dePin == rxPin || dePin == txPin)) return false;
  if (!servicePinsPinSupportsRole(board, rxPin, PORT_ROLE_UART_RX)) return false;
  if (!servicePinsPinSupportsRole(board, txPin, PORT_ROLE_UART_TX)) return false;
  if (dePin >= 0 && !servicePinsPinSupportsRole(board, (uint8_t)dePin, PORT_ROLE_UART_DE)) {
    return false;
  }

  const BoardUart* uart = nullptr;
  for (uint8_t i = 0; i < board->uartCount; i++) {
    if (board->uarts[i].id == channel) {
      uart = &board->uarts[i];
      break;
    }
  }
  if (!uart || uart->system || uart->txOnly || !uart->rx || !uart->tx) return false;

  Port* rxPort = findPortByGpio(rxPin);
  Port* txPort = findPortByGpio(txPin);
  Port* dePort = dePin >= 0 ? findPortByGpio((uint8_t)dePin) : nullptr;
  if (!rxPort || !txPort) return false;
  if (dePin >= 0 && !dePort) return false;
  if (servicePinIsService(*rxPort) || servicePinIsService(*txPort) ||
      (dePort && servicePinIsService(*dePort))) {
    return false;
  }
  if (!uartChannelFree(channel)) return false;

  setPortService(rxPin, PORT_ROLE_UART_RX, channel, PORT_OWNER_FREE, true);
  setPortService(txPin, PORT_ROLE_UART_TX, channel, PORT_OWNER_FREE, true);
  if (dePort) setPortService((uint8_t)dePin, PORT_ROLE_UART_DE, channel, PORT_OWNER_FREE, true);
  return true;
}

void markUsbBridgePins() {}

#if VUESP_MODBUS
static bool assignModbusUart(uint8_t rxPin, uint8_t txPin, int8_t dePin) {
  const BoardInfo* board = servicePinsCurrentBoard();
  if (!board) return false;
  if (assignDefaultUart(1, rxPin, txPin, dePin)) return true;
  for (uint8_t i = 0; i < board->uartCount; i++) {
    const BoardUart& uart = board->uarts[i];
    if (uart.id == 0 || uart.id == 1 || uart.system || uart.txOnly || !uart.rx ||
        !uart.tx) {
      continue;
    }
    if (assignDefaultUart(uart.id, rxPin, txPin, dePin)) return true;
  }
  return false;
}
#endif

void applyDefaultServicePins() {
#if VUESP_MODBUS
  const uint8_t rxPin = MODBUS_MAP_DEFAULT_RX;
  const uint8_t txPin = MODBUS_MAP_DEFAULT_TX;
  const int8_t dePin = (int8_t)MODBUS_MAP_DEFAULT_DE;
  if (!assignModbusUart(rxPin, txPin, dePin)) {
#if VUESP_LOG_LEVEL >= 1
    VUESP_LOG(1, "[ports] modbus uart not assigned (rx %u, tx %u, de %d)\n",
              (unsigned)rxPin, (unsigned)txPin, (int)dePin);
#endif
  }
#endif
}
