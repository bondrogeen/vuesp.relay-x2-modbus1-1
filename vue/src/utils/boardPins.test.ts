import test from 'node:test';
import assert from 'node:assert/strict';

import {
  BOARD_MAPS,
  boardHasPinCapability,
  filterBoardPins,
  getBoardMap,
  getBoardPin,
  getBoardUarts,
  pinHasCapability,
} from '../generated/boardPins.ts';

import type { TBoardCapability } from '../generated/boardPins.ts';

test('project board map resolves esp32 and rejects foreign boards', () => {
  const map = getBoardMap('esp32');
  assert.ok(map);
  assert.equal(map.id, 'esp32');
  assert.equal(getBoardMap('esp32'), map);
  assert.equal(getBoardMap('esp8266'), undefined);
  assert.equal(getBoardMap('esp32-c3-devkitm-1'), undefined);
  assert.equal(getBoardMap('esp32-s3'), undefined);
  assert.equal(getBoardMap('pico32'), undefined);
  assert.equal(getBoardMap('unknown-board'), undefined);
});

test('every board map has unique sorted pins and matching occupied list', () => {
  for (const map of Object.values(BOARD_MAPS)) {
    assert.ok(map.pins.length > 0, `${map.id} has pins`);
    const gpios = map.pins.map((pin) => pin.gpio);
    assert.equal(new Set(gpios).size, gpios.length, `${map.id} unique gpio`);
    assert.deepEqual(
      gpios,
      [...gpios].sort((a, b) => a - b),
      `${map.id} sorted gpio`,
    );

    const reserved = map.pins.filter((pin) => pin.reserved).map((pin) => pin.gpio);
    assert.deepEqual(
      map.occupied.map((entry) => entry.gpio),
      reserved,
      `${map.id} occupied matches reserved pins`,
    );
    for (const entry of map.occupied) {
      const pin = map.pins.find((item) => item.gpio === entry.gpio);
      assert.ok(pin, `${map.id} occupied GPIO ${entry.gpio} exists`);
      assert.equal(pin.reason, entry.reason);
    }
  }
});

test('ESP32 map covers input-only pins, flash, DAC and three UARTs', () => {
  assert.equal(getBoardUarts('esp32').length, 3);
  assert.equal(getBoardUarts('esp32')[0]?.system, true);
  assert.equal(getBoardUarts('esp32')[1]?.id, 1);
  assert.equal(getBoardUarts('esp32')[2]?.id, 2);

  assert.equal(getBoardPin('esp32', 10)?.reason, 'flash');
  assert.equal(getBoardPin('esp32', 24)?.reason, 'unavailable');

  for (const gpio of [34, 35, 36, 37, 38, 39]) {
    const pin = getBoardPin('esp32', gpio);
    assert.ok(pin);
    assert.equal(pin.reserved, false);
    assert.equal(pinHasCapability(pin, 'input'), true);
    assert.equal(pinHasCapability(pin, 'adc'), true);
    assert.equal(pinHasCapability(pin, 'output'), false);
    assert.equal(pinHasCapability(pin, 'pwm'), false);
    assert.equal(pinHasCapability(pin, 'i2c_sda'), false);
  }

  assert.equal(boardHasPinCapability('esp32', 25, 'dac'), true);
  assert.equal(boardHasPinCapability('esp32', 26, 'dac'), true);
  assert.equal(boardHasPinCapability('esp32', 27, 'dac'), false);
  assert.equal(boardHasPinCapability('esp32', 18, 'uart_rx'), true);
  assert.equal(boardHasPinCapability('esp32', 19, 'uart_tx'), true);
  assert.equal(boardHasPinCapability('esp32', 32, 'output'), true);
});

test('ESP32 map declares default I2C SDA/SCL pins with matching capabilities', () => {
  const map = getBoardMap('esp32');
  assert.ok(map);
  assert.equal(map.i2c.sda, 21);
  assert.equal(map.i2c.scl, 22);
  assert.equal(boardHasPinCapability('esp32', 21, 'i2c_sda'), true);
  assert.equal(boardHasPinCapability('esp32', 22, 'i2c_scl'), true);
});

test('filterBoardPins filters by capability and skips reserved pins by default', () => {
  const capabilities: readonly TBoardCapability[] = ['pwm'];
  const pwmPins = filterBoardPins('esp32', capabilities);
  assert.ok(pwmPins.length > 0);
  assert.ok(pwmPins.every((pin) => !pin.reserved && pinHasCapability(pin, 'pwm')));

  const adcPins = filterBoardPins('esp32', ['adc', 'input']);
  assert.ok(adcPins.some((pin) => pin.gpio === 34));
  assert.ok(!adcPins.some((pin) => pin.gpio === 6));

  const reservedPins = filterBoardPins('esp32', ['adc'], { includeReserved: true });
  assert.ok(reservedPins.some((pin) => pin.gpio === 34));
  assert.deepEqual(filterBoardPins('unknown-board', ['adc']), []);
});
