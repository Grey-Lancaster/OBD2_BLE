# OBD2_BLE (OBD2-BLE)

The BLE sibling of [CYD-OBD2](https://github.com/Grey-Lancaster/CYD-OBD2): the same OBD-II
gauges and trouble-code reader on a 2.8" "Cheap Yellow Display" (ESP32-2432S028, ILI9341),
but talking to a **BLE** ELM327 adapter (e.g. a **Vgate iCar Pro BLE 4.0**) instead of a
Bluetooth Classic one. Only the original ESP32 has Bluetooth Classic; every ESP32 variant
(including the S3 and C3) has BLE, so this is also the path to running on those boards later.

Everything except the Bluetooth transport — gauges, trouble codes/history, vehicle
auto-detection, WiFi home mode, OTA updates — is carried over unchanged from CYD-OBD2.
See [that README](https://github.com/Grey-Lancaster/CYD-OBD2#readme) for the full feature
rundown (pages, trouble code details, home mode, etc.); this one covers what's different.

## ⚠️ BLE profile: unverified

BLE ELM327 adapters don't share one standard GATT profile the way Classic SPP devices do —
the service/characteristic UUIDs are vendor-specific. [`src/ble_elm.cpp`](src/ble_elm.cpp)
tries, in order:

| Service | Notify | Write | Source |
| --- | --- | --- | --- |
| `18F0` | `2AF0` | `2AF1` | Reported for the iCar Pro BLE 4.0 in a community (ABRP) feature ticket — **not vendor docs** |
| `FFF0` | `FFF1` | `FFF2` | Common generic ELM327 BLE clone default |
| `FFE0` | `FFE1` | `FFE1` | HM-10 / JDY UART-style module (single characteristic) |

If none of those match, it probes every service on the adapter and picks the first
notifying and first writable characteristic it finds, and logs what it tried/found over USB
serial either way. If your adapter still doesn't work, use the **`diag/`** tool below to find
its real profile and add it to `kProfiles` in `ble_elm.cpp`.

### `diag/`: BLE scanner / GATT prober

A standalone sketch (no display code, runs on any ESP32 dev board) for finding out what a
real adapter actually exposes:

```
cd diag
pio run -t upload
pio device monitor
```

Serial commands (115200 baud):

```
scan                          - scan again for 10s
connect AA:BB:CC:DD:EE:FF     - connect and dump every service/characteristic (UUID + properties)
use <serviceUUID> <charUUID>  - pick which characteristic "send" writes to
send <text>                  - write <text> + "\r" to the picked characteristic, e.g.: send ATZ
disconnect
```

Power the adapter (OBD port, key ON), `scan`, find its address, `connect` to it, and read off
the real service/characteristic UUIDs from the dump. Update `kProfiles` in `src/ble_elm.cpp`
with whatever it finds and rebuild the main firmware.

## Build / flash

Easiest: the **[web installer](https://grey-lancaster.github.io/OBD2_BLE/)** (Chrome or Edge) —
plug the board in by USB, pick it from the dropdown, click Install. No PlatformIO needed.

To build from source, same as CYD-OBD2:

```
pio run -e cyd -t upload
```

PlatformIO (`platform = espressif32@6.10.0`, Arduino-ESP32 2.0.17, `partitions.csv`: two OTA
app slots). Libraries: `bodmer/TFT_eSPI@2.5.43`, `powerbroker2/ELMDuino@3.4.1`,
`h2zero/NimBLE-Arduino@^1.4.x` (the BLE transport), TouchWifiProvisioner, ElegantOTA. On
Windows, `.\flash.ps1` finds the CH340 port and flashes `bin/` with esptool.

Build options (same panels as CYD-OBD2): `cyd` (2.8" ILI9341, try first), `cyd2usb` (2.8"
ST7789), `cyd2b` (2.8" ILI9341 inverted), `cyd40` (4.0" ST7796 480×320, resistive touch).

Also supported: `freenove4`, the Freenove FNK0104S 4.0" board — an **ESP32-S3** (native USB,
no CH340 driver needed) with the same 480×320 ST7796 panel as `cyd40` but **FT6336U capacitive
touch** over I2C instead of XPT2046, so no touch calibration is needed on first start.

## Status

Early: the GATT profile above is unverified against real hardware, and BLE pairing/bonding
(for an adapter that requires it) isn't implemented — most of these adapters use "Just Works"
with no bonding, but if yours needs a passkey this will need more work. Everything else
(gauges, DTCs, history, WiFi home mode, OTA) is the same code CYD-OBD2 has been running.
