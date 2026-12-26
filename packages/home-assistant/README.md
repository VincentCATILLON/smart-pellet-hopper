# Pellet Hopper for Home Assistant

Pellet Hopper uses an existing distance sensor to estimate how much fuel is left in a hopper. It creates two Home Assistant sensors.

- **Fill level** in whole percentages. To avoid flicker near a rounding boundary, 42% changes to 43% at 42.7% and back at 42.3%.
- **Remaining volume** in liters, with two decimal places. Changes below 0.4 L (or 1% of capacity for smaller hoppers) accumulate relative to the last published value. Empty and full readings update immediately.

The original distance remains available on the source entity. Supported units are `mm`, `cm`, `m`, `in`, and `ft`.

## Install

1. Extract the release ZIP into `/config/` or copy the [`custom_components/pellet_hopper`](custom_components/pellet_hopper) folder to `/config/custom_components/pellet_hopper` on your Home Assistant instance.
2. Restart Home Assistant.
3. Go to **Settings → Devices & services → Helpers → Create helper** and search for **Pellet Hopper**.

## Configure

Select the distance entity provided by Zigbee2MQTT and choose **Square top, pointed bottom**. Enter three interior measurements in centimeters.

| Setting                 | Where to measure                                |
| ----------------------- | ----------------------------------------------- |
| Interior width          | Across one side of the square straight section  |
| Straight section height | From the full level to where the slope starts   |
| Pointed section height  | From the start of the slope down to the bottom  |

Take both height measurements vertically. They add up to the usable height. The model assumes the sensor points down from the full level and both sides of the square taper to a point.

To change the measurements later, open the integration menu and choose **Reconfigure**.

## Example

With a **30 cm** width, a **10 cm** straight section, and a **10 cm** pointed section, the hopper holds **12 L** when full. At the start of the slope, it holds **3 L**, or **25%** of its capacity.

## Extend the geometry

The pure functions in [`geometry.py`](custom_components/pellet_hopper/geometry.py) return liters. Use `get_total_capacity` for the full volume, `get_empty_capacity` for the space above the pellets, and `get_computed_capacity` to subtract the empty volume from the total.

When adding a member to `HopperShape`, provide its volume calculation in the `match` in `_volume_below` and update the configuration form. From this directory, run the following command with mypy installed. The `assert_never` branch makes mypy reject any enum member missing from the geometry calculation.

```sh
python -m mypy --strict --follow-imports=skip custom_components/pellet_hopper/geometry.py
```
