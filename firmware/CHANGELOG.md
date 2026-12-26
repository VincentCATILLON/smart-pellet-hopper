# Firmware

## 0.6.0

Report SMART-PELLET-HOPPER as the Zigbee model ID instead of HOPPER-TOF-DEV-V2. After the update, install Zigbee2MQTT converter 0.1.1 or later and interview the device again. The manufacturer, Zigbee network identity and OTA image type stay unchanged. OTA file version 9.

## 0.5.1

Report VincentCATILLON as the manufacturer. The device model, Zigbee network identity and OTA image type stay unchanged. OTA file version 8.

## 0.5.0

Publish the first valid reading, then wait for five minutes of stability outside the 10 mm tolerance before sending a change. OTA file version 7.

## 0.4.2

Report every five minutes and keep local sampling at five seconds. OTA file version 6.

## 0.4.1

Separate the semantic firmware ID from the numeric Zigbee OTA file version. OTA file version 5.
