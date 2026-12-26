# Zigbee2MQTT converter

The [external converter](smart-pellet-hopper.mjs) matches `SMART-PELLET-HOPPER`
by model, including units with the legacy manufacturer name. The vendor
shown in the converter is VincentCATILLON. Firmware 0.6.0 and later
reports this model ID. Earlier firmware reports `HOPPER-TOF-DEV-V2` and
needs converter 0.1.0 until it is updated.

## Install or update

Open Settings → Dev console → External converters in Zigbee2MQTT.
Save the module as `smart-pellet-hopper.mjs`. For an existing installation,
replace the content of the existing converter under its original filename.
Keep only one converter for this model. Interview the device again to
refresh its attributes, then reconfigure it to bind endpoint 1. Check
`pellet_distance` under State.

Endpoint 1 uses the following Zigbee clusters.

| Cluster | Role | Data |
| --- | --- | --- |
| genBasic | Server | Manufacturer, model, DC power, hardware revision, firmware build ID and build date (YYYYMMDD) |
| genIdentify | Server | Standard identification cluster |
| genAnalogInput | Server | presentValue in mm, averaged over valid central 4×4 zones |
| genOta | Client | Firmware update queries |

The converter binds the analog input to the coordinator. It publishes
`pellet_distance` as whole millimeters using `Math.floor` and supports manual
reads. Zigbee2MQTT provides `linkquality` from received packets. Its OTA
status is separate from the firmware build ID. No battery, tank dimensions
or fill percentage are reported by the sensor.
