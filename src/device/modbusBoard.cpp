#include "../const/features.h"

#if VUESP_MODBUS

#include <Arduino.h>

#include "../gpio/gpio.h"
#include "../modbus/board.h"

// ESP32_Relay_X2_Modbus_V1.1: relays 1/2 on GPIO33/GPIO25 and opto inputs
// 1/2 on GPIO27/GPIO26. Both are active low; the Modbus map sets
// invert: true, so these hooks expose the raw GPIO levels.

static const uint8_t kRelayGpios[2] = {33, 25};
static const uint8_t kInputGpios[2] = {27, 26};

bool modbusBoardReadInput(uint16_t index) {
  if (index > 1) return false;
  uint16_t value = 1;
  if (!getValue(kInputGpios[index], value)) return false;
  return value != 0;
}

bool modbusBoardReadOutput(uint16_t index) {
  if (index > 1) return false;
  uint16_t value = 1;
  if (!getValue(kRelayGpios[index], value)) return false;
  return value != 0;
}

bool modbusBoardWriteOutput(uint16_t index, bool on) {
  if (index > 1) return false;
  const uint8_t gpio = kRelayGpios[index];
  const uint16_t value = on ? 1 : 0;
  setValue(gpio, value);
  updatePort(gpio, value);
  return true;
}

bool modbusBoardReadInputRaw(uint16_t index) { return modbusBoardReadInput(index); }

bool modbusBoardReadOutputRaw(uint16_t index) { return modbusBoardReadOutput(index); }

bool modbusBoardWriteAnalog(uint8_t gpio, uint16_t value) {
  (void)gpio;
  (void)value;
  return false;
}

#endif
