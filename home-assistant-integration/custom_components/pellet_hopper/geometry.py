"""Pure geometry and distance conversion for pellet hoppers."""

from dataclasses import dataclass
from enum import StrEnum
from math import isfinite
from typing import assert_never


class HopperShape(StrEnum):
    TAPERED_BOTTOM = "tapered_bottom"


@dataclass(frozen=True)
class HopperGeometry:
    shape: HopperShape
    width: float
    depth: float
    height: float
    offset: float
    taper_height: float = 0
    bottom_width: float = 0
    bottom_depth: float = 0


@dataclass(frozen=True)
class HopperVolumes:
    capacity_l: float
    empty_l: float
    remaining_l: float

    @property
    def fill_percent(self) -> float:
        return 100 * self.remaining_l / self.capacity_l


def display_volume(volumes: HopperVolumes, previous: float | None) -> float:
    """Suppress jitter relative to the last published value, not the last sample."""
    current = round(volumes.remaining_l, 2)
    if previous is None or current <= 0 or current >= round(volumes.capacity_l, 2):
        return current
    # Limit the deadband to 1% of capacity for small hoppers.
    threshold = min(0.4, volumes.capacity_l / 100)
    if round(abs(current - previous), 2) < threshold:
        return previous
    return current


def display_fill(percent: float, previous: int | None) -> int:
    """Hold the last integer an extra 0.2 percentage points past a rounding boundary."""
    if previous is not None and previous - 0.7 < percent < previous + 0.7:
        return previous
    return int(percent + 0.5)


_CM_PER_UNIT = {"mm": 0.1, "cm": 1, "m": 100, "in": 2.54, "ft": 30.48}


def distance_cm(value: str, unit: str | None) -> float | None:
    factor = _CM_PER_UNIT.get(unit or "")
    if factor is None:
        return None
    try:
        distance = float(value) * factor
    except (TypeError, ValueError):
        return None
    return distance if isfinite(distance) and distance > 0 else None


def _volume_below(height: float, geometry: HopperGeometry) -> float:
    """Integrate the horizontal section from the bottom to height, in liters."""
    shape = geometry.shape
    match shape:
        case HopperShape.TAPERED_BOTTOM:
            taper = geometry.taper_height
            straight_area = geometry.width * geometry.depth
            if taper == 0:
                # Entries created before the format selector have straight walls.
                return straight_area * height / 1000

            tapered_height = min(height, taper)
            fraction = tapered_height / taper
            width_gain = (geometry.width - geometry.bottom_width) * fraction
            depth_gain = (geometry.depth - geometry.bottom_depth) * fraction
            # Width and depth vary linearly, so the section area is quadratic.
            tapered_volume = tapered_height * (
                geometry.bottom_width * geometry.bottom_depth
                + (geometry.bottom_width * depth_gain + geometry.bottom_depth * width_gain) / 2
                + width_gain * depth_gain / 3
            )
            straight_volume = straight_area * (height - tapered_height)
            return (tapered_volume + straight_volume) / 1000
        case _:
            assert_never(shape)


def get_total_capacity(geometry: HopperGeometry) -> float:
    """Return the full hopper capacity in liters."""
    return _volume_below(geometry.height, geometry)


def get_empty_capacity(distance: float, geometry: HopperGeometry) -> float:
    """Return the headspace in liters for a sensor distance in centimeters."""
    surface_height = min(geometry.height, max(0, geometry.height + geometry.offset - distance))
    return get_total_capacity(geometry) - _volume_below(surface_height, geometry)


def get_computed_capacity(total_capacity: float, empty_capacity: float) -> float:
    """Return the volume occupied by pellets, in liters."""
    return total_capacity - empty_capacity


def calculate_volumes(distance: float, geometry: HopperGeometry) -> HopperVolumes:
    """Compose the capacity calculations for one sensor reading."""
    capacity_l = get_total_capacity(geometry)
    empty_l = get_empty_capacity(distance, geometry)
    return HopperVolumes(capacity_l, empty_l, get_computed_capacity(capacity_l, empty_l))
