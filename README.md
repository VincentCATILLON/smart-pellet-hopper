<p align="center">
  <img src="docs/smart-pellet-hopper.png" width="100%" alt="An ESP32-C6 measures the pellet level in a hopper and sends it to Home Assistant over Zigbee.">
</p>

<h1 align="center">Smart pellet hopper</h1>

<p align="center"><em>
Measure the distance to the pellet surface inside your hopper using a ToF sensor.</em></p>

<p align="center">
  <a href="https://github.com/VincentCATILLON/smart-pellet-hopper/releases?q=%40smart-pellet-hopper%2Ffirmware%40"><img alt="Firmware release" src="https://img.shields.io/github/v/release/VincentCATILLON/smart-pellet-hopper?filter=%40smart-pellet-hopper%2Ffirmware%40*&amp;sort=date&amp;label=&amp;color=007F86"></a>
  <a href="https://github.com/VincentCATILLON/ha-smart-pellet-hopper/releases/latest"><img alt="Home Assistant release" src="https://img.shields.io/github/v/release/VincentCATILLON/ha-smart-pellet-hopper?label=Home%20Assistant&amp;color=0079A8"></a>
  <a href="https://github.com/Koenkk/zigbee-herdsman-converters/pull/14276"><img alt="Zigbee2MQTT PR open" src="https://img.shields.io/badge/Zigbee2MQTT-PR%20open-F4A300?logo=zigbee2mqtt&amp;logoColor=white"></a>
</p>

<p align="center">
  <a href="#overview">Overview</a> ·
  <a href="#getting-started">Getting started</a> ·
  <a href="#hardware">Hardware</a> ·
  <a href="#software">Software</a> ·
  <a href="#documentation">Documentation</a>
</p>

## Overview

See how many liters of pellets are left and how full your hopper is, without opening the lid. If you already have a compatible distance sensor in Home Assistant, skip straight to [configuration](#home-assistant).

- Measure the pellet level without touching the pellets.
- Filter out brief changes while you refill the hopper.
- Send readings over Zigbee and update the firmware over the air.
- Print a three-piece enclosure for the sensor and controller.

## How it works

```mermaid
flowchart LR
    A[VL53L5CX] -->|I²C| B[ESP32-C6]
    B -->|Zigbee| C[Zigbee2MQTT]
    C -->|MQTT| D[Home Assistant]
```

The sensor looks down at the pellets. As the hopper empties, the measured distance increases. Home Assistant uses that distance and the hopper's dimensions to estimate how much fuel remains.

## Getting started

| Step | What to do |
| --- | --- |
| 01 · [Build](#hardware) | Print the enclosure, wire the boards and mount the sensor. |
| 02 · [Flash](#firmware) | Install the firmware on the ESP32-C6 over USB. |
| 03 · [Connect](#zigbee2mqtt) | Pair the device and check the distance reading. |
| 04 · [Configure](#home-assistant) | Install the integration and enter your hopper measurements. |

## Hardware

### Components

| Component | Purpose | Quantity |
| --- | --- | ---: |
| ESP32-C6-Zero | Zigbee controller | 1 |
| VL53L5CX breakout | Time-of-flight distance sensor | 1 |
| Insulated 30 AWG wire | Power and I²C connections | 4 lengths |

### Enclosure

| Exploded view | Assembled view |
| :---: | :---: |
| [![Exploded enclosure showing the two boards and wiring](hardware/preview-opened.png)](hardware/preview-opened.png) | [![Assembled enclosure with the sensor opening and USB-C port](hardware/preview-closed.png)](hardware/preview-closed.png) |

**Assembled size** · 33.4 × 39.8 × 18.5 mm

Print one of each part in millimeters. [Front cover](hardware/front-wall.stl) · [Center frame](hardware/body.stl) · [Rear cover](hardware/back-wall.stl)

### Wiring

<details>
<summary>View soldering diagram</summary>

Bottom view with the rear cover removed and the USB-C port on the right. Select the diagram for the original soldering layout.

<p align="center">
  <a href="hardware/components-soldering.png"><img src="hardware/wiring.svg" width="520" alt="ESP32-C6-Zero to VL53L5CX wiring: 3V3 to VIN, GND to GND, GPIO1 to SDA, GPIO2 to SCL"></a>
</p>

</details>

[Download the STL files and follow the assembly guide](hardware/README.md)

## Software

### Firmware

The ESP32-C6 reports the first valid reading after startup. It then samples every five seconds and waits for a change of more than 10 mm to remain stable for five minutes before reporting again.

[USB installation and OTA updates](firmware/README.md) · [Firmware releases](https://github.com/VincentCATILLON/smart-pellet-hopper/releases?q=firmware)

### Zigbee2MQTT

Install the external converter, pair the sensor and check that `pellet_distance` appears in the device's **State** tab.

[Pairing guide](zigbee2mqtt/README.md) · [Download the converter](zigbee2mqtt/smart-pellet-hopper.mjs)

### Home Assistant

[Smart Pellet Hopper](https://github.com/VincentCATILLON/ha-smart-pellet-hopper) converts the distance reading into liters and fill percentage. The integration has its own repository for [installation and setup](https://github.com/VincentCATILLON/ha-smart-pellet-hopper#install-with-hacs), [supported hopper shapes](https://github.com/VincentCATILLON/ha-smart-pellet-hopper#supported-hopper-shapes), [releases](https://github.com/VincentCATILLON/ha-smart-pellet-hopper/releases) and [issues](https://github.com/VincentCATILLON/ha-smart-pellet-hopper/issues).

[![Open Smart Pellet Hopper in HACS](https://my.home-assistant.io/badges/hacs_repository.svg)](https://my.home-assistant.io/redirect/hacs_repository/?owner=VincentCATILLON&repository=ha-smart-pellet-hopper&category=integration)

## Documentation

| Guide | Topics |
| --- | --- |
| [Hardware](hardware/README.md) | 3D models, soldering and assembly |
| [Firmware](firmware/README.md) | Flashing, filtering, OTA and diagnostics |
| [Zigbee2MQTT](zigbee2mqtt/README.md) | Converter installation and pairing |
| [Home Assistant](https://github.com/VincentCATILLON/ha-smart-pellet-hopper) | Helper setup, measurements and volume calculations |

## Contributing

[Open an issue](https://github.com/VincentCATILLON/smart-pellet-hopper/issues) to report a problem or suggest a feature. See the [contributing guide](CONTRIBUTING.md) for build commands, tests and releases.

## License

[MIT License](LICENSE) © 2026 Vincent Catillon.
