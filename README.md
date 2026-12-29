# ESP32_Relay_X2_Modbus_V1.1 — 2 реле, 2 входа, RS485

![Плата ESP32_Relay_X2_Modbus_V1.1](github/images/relay-x2-modbus/front.png)

**Коротко:** `vuesp.relay-x2-modbus1-1` — прошивка Vuesp **7.2.0** для платы **LC Technology ESP32_Relay_X2_Modbus_V1.1** на ESP32. Два реле, два оптоизолированных входа, RS485 и локальный веб-интерфейс. Modbus RTU работает в обоих режимах: **slave** с универсальным банком регистров и **master** с профилем внешних устройств.

## Особенности

- 2 реле: `GPIO33` и `GPIO25`, активный низкий уровень, NO/COM/NC.
- 2 оптоизолированных входа: `GPIO27` и `GPIO26`, активный низкий уровень, до ~24 В.
- Свободные пады: `G5`, `RX2`, `TX2`, `G21`, `G22`, `G23` (GPIO5/16/17/21/22/23).
- RS485: `GPIO19` TX, `GPIO18` RX, `GPIO32` DE — Modbus RTU **slave и master**.
- Веб-интерфейс: dashboard с реле, входами и падами, GPIO, Modbus, файлы, настройки, OTA.
- ScriptRunner: `relay()`, `input()`, `mbRead()`, `mbWrite()`, `mbWritable()`, `mbQuality()`, `getData()`, `emit()`.
- События: `btn`, `btn_c`, `btn_l`, `btn_r`, `time`, `udp`, `remote`, `modbus_read`, `modbus_write`, `modbus_error`.

## Документация

Подробное описание платы, распиновка, схема подключения, карта Modbus-регистров, ScriptRunner, профиль master и ограничения — в [DOCS.md](./DOCS.md).

## Modbus

На странице `/device/modbus/` выбирается режим **Off / Slave / Master**. Настройки RS485 общие: скорость `4800/9600/19200`, чётность `None/Even/Odd`, стоп-биты `1/2`. Slave и master взаимоисключающие — на плате один UART и один DE.

- **Slave**: адрес `1` по умолчанию, фиксированная карта (реле, входы, маски, системные регистры) и универсальный банк `100–227`, типы значений в котором задаёт скрипт через `DEF_MB_*`.
- **Master**: до 8 устройств и 64 точек; опрос по интервалам, таймауты и повторы; типы `U16/S16/U32/S32/U64/S64/Float32/Float64/Bool/String/Bit/Enum/BCD`; запись в writable-точки и проверка точки из диалога. Значения точек лежат в банке по адресу `local`.

Профиль master хранится бинарно в `/tmp/modbus.bin` и переносится экспортом/импортом `.bin`. Dashboard получает изменения банка по WebSocket и декодирует их по профилю.

## Плата и окружение

- PlatformIO env: `esp32` (`esp32dev`, `espressif32@7.0.1`).
- Прошивка ESP32-only.
- Конфигурация проекта: `vuesp.config.yaml`, модули: `config/modules/`, карта платы: `config/boards/esp32.yaml`, карта Modbus: `config/modbus/map.yaml`.
- Web UI: `vue/`, Vue 3.5 + Vite 6 + `vuesp-components@7.1.4`.
- Файловая система: LittleFS, веб-сборка попадает в `data/www`, стартовые скрипты — в `data/scripts/*.bc`.

## Сборка

```bash
cd vue
npm ci
npm run check
npm run build-web
```

Полная сборка (web + прошивка):

```bash
cd vue
npm run build
```

Либо отдельно:

```bash
~/.platformio/penv/bin/pio run
~/.platformio/penv/bin/pio run -t buildfs
```
