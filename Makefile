BOARD := esp32:esp32:esp32c6:CDCOnBoot=cdc,PartitionScheme=zigbee,ZigbeeMode=ed,FlashSize=8M,DebugLevel=none,EraseFlash=none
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

.PHONY: test
CXX ?= c++
test:
	mkdir -p .build
	$(CXX) -std=c++17 -Wall -Wextra -Ifirmware/src tests/grid_test.cpp firmware/src/processing/grid_processor.cpp firmware/src/processing/volume_calculator.cpp -o .build/grid_test
	.build/grid_test
	$(CXX) -std=c++17 -Wall -Wextra -Ifirmware/src tests/volume_test.cpp firmware/src/processing/volume_calculator.cpp -o .build/volume_test
	.build/volume_test
