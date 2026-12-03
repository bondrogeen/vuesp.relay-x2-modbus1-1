#include "./device.h"

#include "../config/ConfigStore.h"
#include "../const/features.h"
#if VUESP_SCRIPT
#include "../data/DataSchema.h"
#include "../diag/diag.h"
#include "../files/files.h"
#include "../init/init.h"
#include "../runner/bytecode/BytecodeService.h"
#endif

Buffer myBuffer = {KEY_BUFFER};

Device device = {KEY_DEVICE, 0, 100, 1760640900, 2, "text"};
uint32_t lastTimeDevice = 0;
uint32_t lastTimeInfo = 0;

// Function ids come from vuesp.config.yaml (script.functions).
static constexpr uint8_t kFunctionInput = 6;
static constexpr uint8_t kFunctionRelay = 7;

// ESP32_Relay_X2_Modbus_V1.1: relays and inputs are active low.
static const uint8_t kRelayGpios[RELAY_COUNT] = {33, 25};
static const uint8_t kInputGpios[INPUT_COUNT] = {27, 26};

// CircularBuffer<int8_t, 256> buffer(myBuffer);

void onWsEventDevice(void* arg, uint8_t* data, size_t len, uint32_t clientId, uint8_t task) {
  AwsFrameInfo* info = (AwsFrameInfo*)arg;
  if (task == KEY_DEVICE && info->len == sizeof(device)) {
    memcpy(&device, data, sizeof(device));
  }
}

void onSendDevice() {
  wsSendAll((uint8_t*)&device, sizeof(device));
}

// only port.interrupt == GPIO_INTERRUPT_CHANGE
void deviceGPIO(Port* port, uint8_t type) {
#if VUESP_LOG_LEVEL >= 2
  Serial.printf("gpio:%d, value:%d", port->gpio, port->value);
  if (type == EVENT_LONG_PRESS) {
    Serial.print(", type:long");
  } else if (type == EVENT_REPEAT) {
    Serial.print(", type:repeat");
  } else if (type == EVENT_CLICK) {
    Serial.printf(", type:click, count:%d", port->count);
  } else {
    // Serial.print(port->gpio);
  }
  Serial.println("");
#else
  (void)port;
  (void)type;
#endif
}

// void sendNotification(const char* text) {
//   message.type = MESSAGE_TYPE_NOTIFICATION;
//   memset(message.text, 0, sizeof(message.text));
//   strcpy(message.text, text);
//   wsSendAll((uint8_t*)&message, sizeof(message));
// }

#if VUESP_SCRIPT
// input(n) — n: 1..2. Returns 1 when the opto input is active.
bool inputHandler(uint8_t paramCount, const Value* params, Value& result, void* userData) {
  (void)userData;
  if (paramCount != 1) return false;

  const uint32_t index = params[0].uintVal;
  result.type = VAL_INT;
  if (index < 1 || index > INPUT_COUNT) {
    result.intVal = -1;
    return true;
  }

  uint16_t value = 1;
  if (!getValue(kInputGpios[index - 1], value)) {
    result.intVal = -1;
    return true;
  }

  // Active low: GPIO 0 means the input is active.
  result.intVal = value ? 0 : 1;
  return true;
}

// relay(n[, state]) — n: 1..2. Reads the relay state or sets it.
bool relayHandler(uint8_t paramCount, const Value* params, Value& result, void* userData) {
  (void)userData;
  if (paramCount < 1) return false;

  const uint32_t index = params[0].uintVal;
  result.type = VAL_INT;
  if (index < 1 || index > RELAY_COUNT) {
    result.intVal = -1;
    return true;
  }

  const uint8_t gpio = kRelayGpios[index - 1];

  if (paramCount >= 2) {
    const bool on = params[1].uintVal != 0;
    // Active low: logical ON writes GPIO 0.
    const uint16_t value = on ? 0 : 1;
    setValue(gpio, value);
    updatePort(gpio, value);
    result.intVal = on ? 1 : 0;
    return true;
  }

  uint16_t value = 1;
  if (!getValue(gpio, value)) {
    result.intVal = -1;
    return true;
  }

  result.intVal = value ? 0 : 1;
  return true;
}
#endif

void setupDevice() {
#if VUESP_SCRIPT
  bytecodeService.addData("device", &device, kDeviceFields, kDeviceFieldCount);
  bytecodeService.addData("info", &infoFS, kInfoFields, kInfoFieldCount);
  bytecodeService.vm().registerFunction(kFunctionInput, inputHandler);
  bytecodeService.vm().registerFunction(kFunctionRelay, relayHandler);
#endif
}

void setupFirstDevice() {
  const TConfigStatus status =
      configStore.read("device", &device, sizeof(device), CONFIG_DEVICE_VERSION);
  if (status == TConfigStatus::Ok) {
    device.command = 0;
  }
#if VUESP_LOG_LEVEL >= 1
  else if (status != TConfigStatus::NotFound) {
    Serial.printf("[config] device read: %d\n", (int)status);
  }
#endif
}

void loopDevice(uint32_t now) {
  // Periodic push is a template: it shows how a user can stream device state.
  if (now - lastTimeDevice > 10000) {
    lastTimeDevice = now;
    onSendDevice();
  }

#if VUESP_SCRIPT
  // Scripts read info directly from RAM, so refresh it even without a UI.
  if (now - lastTimeInfo > 5000) {
    lastTimeInfo = now;
    getInfo(&infoFS);
    diagFillInfo(infoFS);
  }
#endif

  if (tasks[KEY_BUFFER]) {
    wsSendAll((uint8_t*)&myBuffer, sizeof(myBuffer));
    tasks[KEY_BUFFER] = 0;
  };

  if (tasks[KEY_DEVICE]) {
    if (device.command == CMD_SAVE) {
      device.command = 0;
      const TConfigStatus status =
          configStore.write("device", &device, sizeof(device), CONFIG_DEVICE_VERSION);
#if VUESP_LOG_LEVEL >= 1
      if (status != TConfigStatus::Ok) {
        Serial.printf("[config] device write: %d\n", (int)status);
      }
#endif
    }

    device.command = 0;
    tasks[KEY_DEVICE] = 0;
    onSendDevice();
  };
}