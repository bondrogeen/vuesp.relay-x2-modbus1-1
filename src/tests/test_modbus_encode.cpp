#include <stdio.h>
#include <string.h>

#include "../modbus/modbus.h"
#include "../modbus/modbus_codec.h"

static int g_failures = 0;

static void expect(bool condition, const char* message) {
  if (!condition) {
    printf("FAIL: %s\n", message);
    g_failures++;
  }
}

static const uint8_t kFlags[] = {
    0,
    MODBUS_FLAG_BYTE_LITTLE,
    MODBUS_FLAG_WORD_LITTLE,
    (uint8_t)(MODBUS_FLAG_BYTE_LITTLE | MODBUS_FLAG_WORD_LITTLE),
};

static const uint8_t kFlagCount = sizeof(kFlags) / sizeof(kFlags[0]);

static void expectBytes(const uint8_t* data, const uint8_t* expected, size_t length, const char* message) {
  for (size_t i = 0; i < length; i++) {
    if (data[i] != expected[i]) {
      printf("FAIL: %s (byte %u: %02X, expected %02X)\n", message, (unsigned)i, data[i], expected[i]);
      g_failures++;
      return;
    }
  }
}

static void expectFloat32RoundTrip(float value, uint8_t flags) {
  uint8_t data[MODBUS_ENCODE_MAX_REGS * 2] = {0};
  mbEncode(MODBUS_TYPE_FLOAT32, 2, (double)value, NULL, flags, data);
  const double decoded = mbDecode(MODBUS_TYPE_FLOAT32, data, 2, flags, NULL, 0);
  char message[96];
  snprintf(message, sizeof(message), "float32 round-trip %g, flags %u", (double)value, (unsigned)flags);
  expect((float)decoded == value, message);
}

static void expectU32RoundTrip(uint32_t value, uint8_t registers, uint8_t flags) {
  uint8_t data[MODBUS_ENCODE_MAX_REGS * 2] = {0};
  mbEncode(MODBUS_TYPE_U32, registers, (double)value, NULL, flags, data);
  const double decoded = mbDecode(MODBUS_TYPE_U32, data, registers, flags, NULL, 0);
  char message[96];
  snprintf(message, sizeof(message), "u32 %u/%u regs round-trip %lu, flags %u", (unsigned)registers,
           (unsigned)mbCodecRegisters(MODBUS_TYPE_U32, registers), (unsigned long)value, (unsigned)flags);
  expect((uint32_t)decoded == value, message);
}

static void expectS32RoundTrip(int32_t value, uint8_t flags) {
  uint8_t data[MODBUS_ENCODE_MAX_REGS * 2] = {0};
  mbEncode(MODBUS_TYPE_S32, 2, (double)value, NULL, flags, data);
  const double decoded = mbDecode(MODBUS_TYPE_S32, data, 2, flags, NULL, 0);
  char message[96];
  snprintf(message, sizeof(message), "s32 round-trip %ld, flags %u", (long)value, (unsigned)flags);
  expect((int32_t)decoded == value, message);
}

static void testFloat32RoundTrip() {
  const float values[] = {1234.0f, -77.0f, 3.5f, 0.0f};
  for (size_t v = 0; v < sizeof(values) / sizeof(values[0]); v++) {
    for (uint8_t f = 0; f < kFlagCount; f++) expectFloat32RoundTrip(values[v], kFlags[f]);
  }
}

static void testIntegerRoundTrip() {
  const uint32_t unsignedValues[] = {0, 1234, 70000, 0x89ABCDEFu};
  for (size_t v = 0; v < sizeof(unsignedValues) / sizeof(unsignedValues[0]); v++) {
    for (uint8_t f = 0; f < kFlagCount; f++) {
      expectU32RoundTrip(unsignedValues[v], 2, kFlags[f]);
      expectU32RoundTrip(unsignedValues[v], 4, kFlags[f]);
    }
  }

  const int32_t signedValues[] = {0, 1234, -77, -2000000000};
  for (size_t v = 0; v < sizeof(signedValues) / sizeof(signedValues[0]); v++) {
    for (uint8_t f = 0; f < kFlagCount; f++) expectS32RoundTrip(signedValues[v], kFlags[f]);
  }
}

static void testFloat32Bytes() {
  struct Float32Case {
    uint8_t flags;
    uint8_t expected[4];
    const char* name;
  };
  const Float32Case cases[] = {
      {0, {0x3F, 0x80, 0x00, 0x00}, "float32 1.0 big-endian"},
      {MODBUS_FLAG_BYTE_LITTLE, {0x80, 0x3F, 0x00, 0x00}, "float32 1.0 byte-little"},
      {MODBUS_FLAG_WORD_LITTLE, {0x00, 0x00, 0x3F, 0x80}, "float32 1.0 word-little"},
      {(uint8_t)(MODBUS_FLAG_BYTE_LITTLE | MODBUS_FLAG_WORD_LITTLE), {0x00, 0x00, 0x80, 0x3F},
       "float32 1.0 byte- and word-little"},
  };

  for (size_t c = 0; c < sizeof(cases) / sizeof(cases[0]); c++) {
    uint8_t data[4] = {0};
    mbEncode(MODBUS_TYPE_FLOAT32, 2, 1.0, NULL, cases[c].flags, data);
    expectBytes(data, cases[c].expected, 4, cases[c].name);
  }
}

static void testFourRegisterWordOrder() {
  // 0x12345678 in 4 registers: high word first, then the low word, then zeros.
  // WORD_LITTLE reverses all four words, so the low word 5678 comes first and
  // the high word 1234 last — the exact mirror of mbDecode.
  const uint8_t expected[] = {0x00, 0x00, 0x00, 0x00, 0x56, 0x78, 0x12, 0x34};
  uint8_t data[MODBUS_ENCODE_MAX_REGS * 2] = {0};
  mbEncode(MODBUS_TYPE_U32, 4, (double)0x12345678u, NULL, MODBUS_FLAG_WORD_LITTLE, data);
  expectBytes(data, expected, sizeof(expected), "u32 4 registers word-little byte order");
}

static void testBounds() {
  expect(mbCodecRegisters(MODBUS_TYPE_U16, 0) == 1, "u16 default registers");
  expect(mbCodecRegisters(MODBUS_TYPE_FLOAT32, 0) == 2, "float32 default registers");
  expect(mbCodecRegisters(MODBUS_TYPE_FLOAT32, 1) == 2, "float32 below minimum clamped");
  expect(mbCodecRegisters(MODBUS_TYPE_U64, 2) == 4, "u64 below minimum clamped");
  expect(mbCodecRegisters(MODBUS_TYPE_U16, 200) == MODBUS_ENCODE_MAX_REGS, "registers above maximum clamped");

  uint8_t clamped[8] = {0};
  uint8_t minimum[8] = {0};
  mbEncode(MODBUS_TYPE_FLOAT32, 1, 1.0, NULL, 0, clamped);
  mbEncode(MODBUS_TYPE_FLOAT32, 2, 1.0, NULL, 0, minimum);
  expect(memcmp(clamped, minimum, 4) == 0, "encode clamps registers below the type minimum");

  uint8_t guarded[MODBUS_ENCODE_MAX_REGS * 2 + 2];
  memset(guarded, 0xA5, sizeof(guarded));
  mbEncode(MODBUS_TYPE_STRING, 255, 0, "0123456789abcdefghijklmnopqrstuvwxyz", 0, guarded);
  expect(guarded[MODBUS_ENCODE_MAX_REGS * 2] == 0xA5 && guarded[MODBUS_ENCODE_MAX_REGS * 2 + 1] == 0xA5,
         "encode stays inside MODBUS_ENCODE_MAX_REGS registers");
}

int main() {
  testFloat32RoundTrip();
  testIntegerRoundTrip();
  testFloat32Bytes();
  testFourRegisterWordOrder();
  testBounds();

  if (g_failures) {
    printf("%d modbus codec test(s) failed\n", g_failures);
    return 1;
  }
  printf("modbus codec tests passed\n");
  return 0;
}
