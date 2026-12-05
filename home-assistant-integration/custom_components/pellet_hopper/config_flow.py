"""Configure a pellet hopper from a distance entity."""

from typing import assert_never

import voluptuous as vol

from homeassistant import config_entries
from homeassistant.const import CONF_NAME
from homeassistant.helpers.selector import (
    EntitySelector,
    EntitySelectorConfig,
    NumberSelector,
    NumberSelectorConfig,
    NumberSelectorMode,
    SelectSelector,
    SelectSelectorConfig,
    SelectSelectorMode,
    TextSelector,
)

from .const import (
    BOTTOM_DEPTH, BOTTOM_WIDTH, DEPTH, DOMAIN, HEIGHT, OFFSET, SHAPE, SOURCE,
    STRAIGHT_HEIGHT, TAPER_HEIGHT, WIDTH,
)
from .geometry import HopperShape


def _entry_data(form):
    """Translate the three measurements into the stored geometry."""
    shape = HopperShape(form[SHAPE])
    match shape:
        case HopperShape.TAPERED_BOTTOM:
            return {
                CONF_NAME: form[CONF_NAME],
                SOURCE: form[SOURCE],
                SHAPE: shape.value,
                WIDTH: form[WIDTH],
                DEPTH: form[WIDTH],
                HEIGHT: form[STRAIGHT_HEIGHT] + form[TAPER_HEIGHT],
                TAPER_HEIGHT: form[TAPER_HEIGHT],
                BOTTOM_WIDTH: 0,
                BOTTOM_DEPTH: 0,
                OFFSET: 0,
            }
        case _:
            assert_never(shape)


class PelletHopperConfigFlow(config_entries.ConfigFlow, domain=DOMAIN):
    VERSION = 1

    async def async_step_user(self, user_input=None):
        if user_input is not None:
            return self.async_create_entry(
                title=user_input[CONF_NAME], data=_entry_data(user_input)
            )
        return self.async_show_form(step_id="user", data_schema=self._schema())

    async def async_step_reconfigure(self, user_input=None):
        entry = self._get_reconfigure_entry()
        if user_input is not None:
            return self.async_update_reload_and_abort(
                entry, title=user_input[CONF_NAME], data_updates=_entry_data(user_input)
            )
        taper_height = entry.data.get(TAPER_HEIGHT, 0)
        suggested = {**entry.data, STRAIGHT_HEIGHT: entry.data[HEIGHT] - taper_height}
        if taper_height == 0:
            suggested.pop(TAPER_HEIGHT, None)
        return self.async_show_form(
            step_id="reconfigure",
            data_schema=self.add_suggested_values_to_schema(self._schema(), suggested),
        )

    @staticmethod
    def _schema():
        dimension = NumberSelector(
            NumberSelectorConfig(min=0.1, step="any", mode=NumberSelectorMode.BOX,
                                 unit_of_measurement="cm")
        )
        return vol.Schema({
            vol.Required(CONF_NAME): TextSelector(),
            vol.Required(SOURCE): EntitySelector(EntitySelectorConfig(domain="sensor")),
            vol.Required(SHAPE, default=HopperShape.TAPERED_BOTTOM.value): SelectSelector(
                SelectSelectorConfig(
                    options=[shape.value for shape in HopperShape],
                    mode=SelectSelectorMode.DROPDOWN,
                    translation_key=SHAPE,
                )
            ),
            vol.Required(WIDTH): dimension,
            vol.Required(STRAIGHT_HEIGHT): dimension,
            vol.Required(TAPER_HEIGHT): dimension,
        })
