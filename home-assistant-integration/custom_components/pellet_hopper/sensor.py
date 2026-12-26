"""Expose estimated remaining volume and fill percentage."""

from homeassistant.components.sensor import (
    SensorDeviceClass,
    SensorEntity,
    SensorEntityDescription,
    SensorStateClass,
)
from homeassistant.config_entries import ConfigEntry
from homeassistant.const import ATTR_UNIT_OF_MEASUREMENT, PERCENTAGE, UnitOfVolume
from homeassistant.core import HomeAssistant, callback
from homeassistant.helpers.entity_platform import AddEntitiesCallback
from homeassistant.helpers.event import async_track_state_change_event

from .const import (
    BOTTOM_DEPTH, BOTTOM_WIDTH, DEPTH, HEIGHT, OFFSET, SHAPE, SOURCE, TAPER_HEIGHT,
    WIDTH,
)
from .geometry import HopperGeometry, HopperShape, calculate_volumes, distance_cm, display_fill, display_volume

SENSORS = (
    SensorEntityDescription(
        key="volume",
        translation_key="volume",
        device_class=SensorDeviceClass.VOLUME_STORAGE,
        native_unit_of_measurement=UnitOfVolume.LITERS,
        suggested_unit_of_measurement=UnitOfVolume.LITERS,
        state_class=SensorStateClass.MEASUREMENT,
    ),
    SensorEntityDescription(
        key="fill",
        suggested_display_precision=0,
        translation_key="fill",
        native_unit_of_measurement=PERCENTAGE,
        state_class=SensorStateClass.MEASUREMENT,
    ),
)


async def async_setup_entry(
    hass: HomeAssistant, entry: ConfigEntry, async_add_entities: AddEntitiesCallback
) -> None:
    async_add_entities(
        PelletHopperSensor(entry, description) for description in SENSORS
    )


class PelletHopperSensor(SensorEntity):
    _attr_has_entity_name = True
    _attr_should_poll = False
    _attr_available = False
    _attr_native_value = None

    def __init__(self, entry, description):
        self.entity_description = description
        self._attr_unique_id = f"{entry.entry_id}_{description.key}"
        self._attr_translation_placeholders = {"hopper": entry.title}
        self._source = entry.data[SOURCE]
        self._geometry = HopperGeometry(
            shape=HopperShape(entry.data.get(SHAPE, HopperShape.TAPERED_BOTTOM)),
            width=entry.data[WIDTH],
            depth=entry.data[DEPTH],
            height=entry.data[HEIGHT],
            offset=entry.data[OFFSET],
            taper_height=entry.data.get(TAPER_HEIGHT, 0),
            bottom_width=entry.data.get(BOTTOM_WIDTH, 0),
            bottom_depth=entry.data.get(BOTTOM_DEPTH, 0),
        )

    async def async_added_to_hass(self):
        await super().async_added_to_hass()
        self.async_on_remove(
            async_track_state_change_event(self.hass, [self._source], self._source_changed)
        )
        self._update(self.hass.states.get(self._source))

    @callback
    def _source_changed(self, event):
        self._update(event.data["new_state"])
        self.async_write_ha_state()

    @callback
    def _update(self, state):
        distance = None
        if state is not None:
            distance = distance_cm(state.state, state.attributes.get(ATTR_UNIT_OF_MEASUREMENT))
        self._attr_available = distance is not None
        if distance is None:
            self._attr_native_value = None
            return
        volumes = calculate_volumes(distance, self._geometry)
        if self.entity_description.key == "volume":
            self._attr_native_value = display_volume(volumes, self._attr_native_value)
        else:
            self._attr_native_value = display_fill(volumes.fill_percent, self._attr_native_value)
