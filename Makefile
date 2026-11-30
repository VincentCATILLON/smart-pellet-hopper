BOARD := esp32:esp32:esp32c6:CDCOnBoot=cdc,PartitionScheme=zigbee,ZigbeeMode=ed,FlashSize=8M,DebugLevel=none,EraseFlash=all

PORT ?= $(firstword $(wildcard /dev/cu.usbmodem*))

SKETCH := firmware

.PHONY: build flash monitor dev ports

build:
	arduino-cli compile --fqbn "$(BOARD)" $(SKETCH)

flash: build
	arduino-cli upload --fqbn "$(BOARD)" --port "$(PORT)" $(SKETCH)

monitor:
	arduino-cli monitor --port "$(PORT)" --config baudrate=115200

dev: flash
	arduino-cli monitor --port "$(PORT)" --config baudrate=115200

ports:
	arduino-cli board list
