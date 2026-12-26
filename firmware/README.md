# ESP32 Pellet Hopper Sensor

The Arduino sketch starts in [firmware.ino](firmware.ino), with its implementation in [src/](src/). It reads the VL53L5CX and reports the average distance from the central 4×4 grid as `pellet_distance` in Zigbee2MQTT.

Install Arduino CLI, the Arduino ESP32 core (version 4.0.0), and the SparkFun VL53L5CX Arduino Library. Run the following commands from `firmware/`.

## Arduino CLI

```sh
export BOARD="esp32:esp32:esp32c6:CDCOnBoot=cdc,FlashSize=8M,PartitionScheme=zigbee,ZigbeeMode=ed,EraseFlash=none"
export PORT=$(ls /dev/cu.usbmodem* | head -n 1)

arduino-cli compile --fqbn "$BOARD" .
arduino-cli upload --fqbn "$BOARD" --port "$PORT" .
make monitor
```

The port command selects the first matching USB modem on macOS. If multiple devices are connected, use `arduino-cli board list` and set `PORT` to the ESP32-C6 port.

## Make targets

| Command                                  | Purpose                                                   |
| ---------------------------------------- | --------------------------------------------------------- |
| `make test`                              | Run the C++ and Python tests                         |
| `make build`                             | Build the firmware for the ESP32-C6                       |
| `make ports`                             | List serial ports                                         |
| `make flash PORT=/dev/cu.usbmodem2101`   | Build and flash the firmware over the specified port      |
| `make monitor PORT=/dev/cu.usbmodem2101` | Read measurements and Zigbee reports over the serial port |

Set `PORT` to the port shown by `make ports`. The [Home Assistant integration](https://github.com/VincentCATILLON/ha-smart-pellet-hopper) uses the reported distance to estimate the remaining volume and fill percentage.

## Distance reporting

The first valid reading after boot is reported immediately. Every five
seconds the firmware checks the central average locally. It ignores changes
up to and including 10 mm relative to the last confirmed distance, so slow
consumption accumulates. A larger change starts a five-minute timer.

The whole-millimeter range across the window must stay within 10 mm.
A larger movement starts a fresh window. Returning to the previous level,
an invalid frame, a long sampling gap or a reconnect cancels the pending
change. After five stable minutes the sensor reports the window average
once. USB diagnostics continue to show unfiltered readings.

This filters short lid openings. A lid held steady for five minutes or
open at startup can still be interpreted as a real level change.

## Reset Zigbee pairing

Enable joining in Zigbee2MQTT. After the sensor is ready, hold BOOT for
at least five seconds, then release it when the serial monitor shows
`Release BOOT to reset Zigbee`. The board resets its Zigbee settings on
release and restarts to search for a network. Keep BOOT released during startup.

Alternatively, send `RESET_ZIGBEE` followed by a newline over USB serial
at 115200 baud. This triggers the same one-time reset. Normal restarts
preserve pairing. Neither method changes Zigbee2MQTT's blocklist.

## Zigbee firmware updates

Build with Arduino-ESP32 4.0.0 and the Makefile's ESP32-C6 Zigbee partition
layout (two 0x140000-byte application slots). Install the OTA-capable
firmware once with `make flash`, then interview the device again in
Zigbee2MQTT to refresh its endpoint descriptors. Keep its pairing.

1. Set `ota::VERSION` in `src/config/ota.h` to a stable SemVer
   release (MAJOR.MINOR.PATCH, up to 16 characters). Increment
   `ota::FILE_VERSION` for each published image, including rebuilds.
   Zigbee2MQTT displays the release as the firmware ID (e.g. `0.4.1`).
   Its OTA version fields use the numeric file version (e.g. `5`).
   Keep the private manufacturer and image type stable for this hardware.
2. Run `make ota` in this directory. The output is
   `.build/ota/hopper-v<VERSION>.zigbee`. This does not flash the board.
3. Open the **device's Info page → OTA → Custom firmware** in Zigbee2MQTT.
   A generated device definition may be missing from the global OTA list.
   Select the local .zigbee file, leave downgrade off, and start the update.
   No permanent server configuration is required. The optional index.json
   assumes the image is in the Zigbee2MQTT data directory.
4. Keep power stable. Reporting pauses during transfer. Watch update.state
   and update.progress in State. After reboot check the installed version
   and confirm that pellet_distance changes again. Serial at 115200 baud
   also reports the running version and OTA verification result.

Firmware 0.6.0 changes the Zigbee model ID from `HOPPER-TOF-DEV-V2` to
`SMART-PELLET-HOPPER`. Update from an earlier release with the current
converter, then replace it with [converter 0.1.1](../zigbee2mqtt/README.md)
or later and interview the device again.

The new application must rejoin Zigbee and process a sensor frame within
120 seconds or it requests rollback. This checks local readiness, not MQTT
delivery. A reset before confirmation also allows bootloader rollback.
Use only trusted images. The SHA-512 digest in the index and ESP image
validation do not authenticate the publisher. Keep USB available for recovery.

## Troubleshooting Zigbee reports

If the distance only changes after a manual refresh in Zigbee2MQTT, check the serial output for `Zigbee report failed` and verify that the device's `genAnalogInput` cluster is bound to the coordinator.
