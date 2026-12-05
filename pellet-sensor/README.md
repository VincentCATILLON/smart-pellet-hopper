# ESP32 Pellet Hopper Sensor

The Arduino firmware is in `firmware/`. It reads the VL53L5CX and reports the average distance from the central 4×4 grid as `pellet_distance` in Zigbee2MQTT.

Install Arduino CLI, the Arduino ESP32 core (version 4.0.0), and the SparkFun VL53L5CX Arduino Library. Run the following commands from `pellet-sensor/`.

## Arduino CLI

```sh
export BOARD="esp32:esp32:esp32c6:CDCOnBoot=cdc,FlashSize=8M,PartitionScheme=zigbee,ZigbeeMode=ed,EraseFlash=none"
export PORT=$(ls /dev/cu.usbmodem* | head -n 1)

arduino-cli compile --fqbn "$BOARD" firmware
arduino-cli upload --fqbn "$BOARD" --port "$PORT" firmware
make monitor
```

The port command selects the first matching USB modem on macOS. If multiple devices are connected, use `arduino-cli board list` and set `PORT` to the ESP32-C6 port.

## Make targets

| Command                                  | Purpose                                                   |
| ---------------------------------------- | --------------------------------------------------------- |
| `make test`                              | Build and run the local C++ tests                         |
| `make build`                             | Build the firmware for the ESP32-C6                       |
| `make ports`                             | List serial ports                                         |
| `make flash PORT=/dev/cu.usbmodem2101`   | Build and flash the firmware over the specified port      |
| `make monitor PORT=/dev/cu.usbmodem2101` | Read measurements and Zigbee reports over the serial port |

Set `PORT` to the port shown by `make ports`. The [Home Assistant integration](../home-assistant-integration/README.md) uses the reported distance to estimate the remaining volume and fill percentage.
