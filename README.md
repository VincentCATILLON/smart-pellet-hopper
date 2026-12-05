# Pellet Hopper Sensor

Estimate how many liters of pellets are left in a hopper and track its fill level in Home Assistant. An ESP32-C6 reads a downward-facing VL53L5CX distance sensor, and Home Assistant converts the readings into volume using the dimensions of your hopper.

## How it works

```text
VL53L5CX ──I²C──▶ ESP32-C6 ──Zigbee──▶ Zigbee2MQTT ──MQTT──▶ Home Assistant
  8×8 distances          central 4×4 average                  liters and %
```

The firmware acquires an 8×8 frame and averages the valid distances in its central 4×4 region. It attempts to send the average in millimeters every five seconds. Zigbee2MQTT exposes the reading as `pellet_distance`. The full frame is available over the serial port for diagnostics.

Home Assistant reads the distance entity and estimates the pellet surface height from the hopper's usable height, with the sensor at the full level. It uses the cross-section at each height to calculate the remaining volume and expresses that volume as a percentage of capacity.

## Repository layout

### `pellet-sensor/`

The Arduino firmware handles sensor initialization, distance measurements, filtering of invalid zones, and Zigbee reporting. This folder contains the sketch, Makefile, and C++ tests. Run build, flash, and serial monitor commands from here. [Firmware setup and commands](pellet-sensor/README.md)

### `home-assistant-integration/`

The custom **Pellet Hopper** integration takes an existing Home Assistant distance entity as input. Select the entity and enter the hopper dimensions in the Home Assistant interface. The integration creates two sensors, **remaining volume** in liters and **fill level** in percent. It can also use a compatible distance entity from another source. [Integration installation and configuration](home-assistant-integration/README.md)

## Getting started

1. Mount the VL53L5CX above the pellets, pointing down. Build and flash the firmware onto an ESP32-C6. [Firmware instructions](pellet-sensor/README.md)
2. Pair the ESP32-C6 with Zigbee2MQTT and check that `pellet_distance` updates after the measured distance changes.
3. Install **Pellet Hopper** in Home Assistant, select the distance entity, and enter the hopper's interior dimensions. [Integration instructions](home-assistant-integration/README.md)

## Measurement and diagnostics

The supported hopper shape has a square straight section and a pointed bottom. A wider upper section holds more pellets per centimeter of height, so half the height can represent less than half the capacity. The estimate uses the distance near the center of the hopper, and uneven piles can affect its accuracy.

If the distance only changes after a manual refresh in Zigbee2MQTT, check the firmware's serial output for `Zigbee report failed` and inspect the `genAnalogInput` binding to the coordinator. The Home Assistant estimates update when the source distance entity receives a new value.
