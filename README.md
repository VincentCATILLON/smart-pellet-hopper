<p align="center">
  <img src="docs/smart-pellet-hopper.png" width="100%" alt="An ESP32-C6 measures the pellet level in a hopper and sends it to Home Assistant over Zigbee.">
</p>

<h1 align="center">smart-pellet-hopper</h1>

<p align="center">
  <a href="https://github.com/VincentCATILLON/smart-pellet-hopper/releases?q=%40smart-pellet-hopper%2Ffirmware%40"><img alt="Firmware release" src="https://img.shields.io/github/v/release/VincentCATILLON/smart-pellet-hopper?filter=%40smart-pellet-hopper%2Ffirmware%40*&amp;sort=date&amp;label=&amp;color=007F86"></a>
  <a href="https://github.com/VincentCATILLON/smart-pellet-hopper/releases?q=%40smart-pellet-hopper%2Fhome-assistant%40"><img alt="Home Assistant release" src="https://img.shields.io/github/v/release/VincentCATILLON/smart-pellet-hopper?filter=%40smart-pellet-hopper%2Fhome-assistant%40*&amp;sort=date&amp;label=&amp;color=0079A8"></a>
</p>

Estimate how many liters of pellets are left in a hopper and track its fill level in Home Assistant. An ESP32-C6 reads a downward-facing VL53L5CX distance sensor, and Home Assistant converts the readings into volume using the dimensions of your hopper.

## How it works

```text
VL53L5CX ──I²C──▶ ESP32-C6 ──Zigbee──▶ Zigbee2MQTT ──MQTT──▶ Home Assistant
  8×8 distances          central 4×4 average                  liters and %
```

The firmware acquires an 8×8 frame and averages the valid distances in its central 4×4 region. It samples every five seconds and sends the first valid average after startup. Further reports require a stable change for five minutes. Zigbee2MQTT exposes the reading as `pellet_distance`. The full frame is available over the serial port for diagnostics.

Home Assistant reads the distance entity and estimates the pellet surface height from the hopper's usable height, with the sensor at the full level. It uses the cross-section at each height to calculate the remaining volume and expresses that volume as a percentage of capacity.

## Hardware

The enclosure holds an **ESP32-C6-Zero** and a **VL53L5CX** breakout board. The assembled case measures approximately **33.4 × 39.8 × 18.5 mm**.

| Exploded view | Assembled view |
| :---: | :---: |
| [![Exploded enclosure showing the two boards and wiring](packages/hardware/preview-opened.jpeg)](packages/hardware/preview-opened.jpeg) | [![Assembled enclosure with the sensor opening and USB-C port](packages/hardware/preview-closed.jpeg)](packages/hardware/preview-closed.jpeg) |

### 3D printing

Print one of each part. Import the STL files in millimeters.

| Part | 3D model | Download |
| --- | --- | --- |
| Front cover with sensor opening | [front-wall.stl](packages/hardware/front-wall.stl) | [Download front cover](https://raw.githubusercontent.com/VincentCATILLON/smart-pellet-hopper/main/packages/hardware/front-wall.stl) |
| Center frame | [body.stl](packages/hardware/body.stl) | [Download frame](https://raw.githubusercontent.com/VincentCATILLON/smart-pellet-hopper/main/packages/hardware/body.stl) |
| Rear cover | [back-wall.stl](packages/hardware/back-wall.stl) | [Download rear cover](https://raw.githubusercontent.com/VincentCATILLON/smart-pellet-hopper/main/packages/hardware/back-wall.stl) |

### Soldering

The diagram shows the **underside** with the rear cover removed and the USB-C port on the right. Match the board labels to the table below. The I²C pins follow the [firmware configuration](packages/firmware/firmware/src/config/config.h).

| ESP32-C6-Zero | VL53L5CX breakout | Wire |
| --- | --- | --- |
| 3V3 | VIN | Red |
| GND | GND | Black |
| GPIO1 | SDA | Blue |
| GPIO2 | SCL | Green |

<p align="center">
  <a href="packages/hardware/components-soldering.png"><img src="packages/hardware/components-soldering.png" width="520" alt="Solder-side wiring between the ESP32-C6-Zero and VL53L5CX breakout"></a>
</p>

## Hopper shapes in Home Assistant

| Shape | Availability | Measurements |
| :---: | --- | --- |
| <img src="docs/hopper-pointed.svg" width="64" height="64" alt="Square top, pointed bottom"> | **Square top, pointed bottom** · Available in the setup wizard | Measure the inside width of the square opening. Measure both heights vertically, from the rim to the start of the slope and from there to the tip. |

Enter all three measurements in centimeters. The integration uses the same width and depth and assumes the four sloping sides meet at a point.

Existing configurations with straight walls and a flat bottom still work. This shape is unavailable in the setup wizard.

## Packages

| Package | Role | Release assets |
| --- | --- | --- |
| [`@smart-pellet-hopper/firmware`](packages/firmware/README.md) | Reads the VL53L5CX over I²C, filters short changes and reports distance over Zigbee. | Zigbee OTA image, application binary and OTA index |
| [`@smart-pellet-hopper/zigbee2mqtt`](packages/zigbee2mqtt/README.md) | Names the device, binds its analog input and exposes `pellet_distance` as whole millimeters. | External converter module |
| [`@smart-pellet-hopper/home-assistant`](packages/home-assistant/README.md) | Converts a distance entity into liters and fill percentage for a configured hopper. | ZIP containing `custom_components/pellet_hopper` |

Each software package has its own SemVer and changelog. The scoped names identify
Git tags and [GitHub releases](https://github.com/VincentCATILLON/smart-pellet-hopper/releases).
No npm account is needed.

## Getting started

1. Mount the VL53L5CX above the pellets, pointing down. Build and flash the firmware onto an ESP32-C6. [Firmware instructions](packages/firmware/README.md)
2. Install the [external converter](packages/zigbee2mqtt/README.md). Pair the ESP32-C6 with Zigbee2MQTT and check that `pellet_distance` updates after the measured distance changes.
3. Install [Pellet Hopper via HACS](https://my.home-assistant.io/redirect/hacs_repository/?owner=VincentCATILLON&repository=ha-pellet-hopper&category=integration) in Home Assistant, select the distance entity, and enter the hopper's interior dimensions. [Integration instructions](packages/home-assistant/README.md)

## Measurement and diagnostics

The supported hopper shape has a square straight section and a pointed bottom. A wider upper section holds more pellets per centimeter of height, so half the height can represent less than half the capacity. The estimate uses the distance near the center of the hopper, and uneven piles can affect its accuracy.

If the distance only changes after a manual refresh in Zigbee2MQTT, check the firmware's serial output for `Zigbee report failed` and inspect the `genAnalogInput` binding to the coordinator. The Home Assistant estimates update when the source distance entity receives a new value.

## Development and releases

Run commands from the repository root with Python 3.11+, Node.js and a
C++17 compiler. Firmware builds also require the [Arduino toolchain](packages/firmware/README.md).
Use the GitHub CLI authenticated with write access for publication.

```sh
make versions
make test
make ota
make package PACKAGE=home-assistant
make release PACKAGE=home-assistant
```

Set `PACKAGE` to `firmware`, `home-assistant` or `zigbee2mqtt`.
Update the package changelog and its version in `firmware/src/config/ota.h`,
`custom_components/pellet_hopper/manifest.json` or `VERSION`, respectively,
relative to the package directory. Increase the firmware OTA file version
with every firmware release. Commit and push to main before publishing.

Packaging writes to `.build/releases/<package>/<version>/`. Publication
runs locally, checks the package, creates an annotated tag such as
`@smart-pellet-hopper/firmware@0.5.1` and uploads the assets with their
SHA-256 checksums. No hosted runner or paid service is required.
Select the release for the package you need. The repository-wide latest
release can belong to a different package.
