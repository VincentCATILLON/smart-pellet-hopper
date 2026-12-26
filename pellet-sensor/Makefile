BOARD := esp32:esp32:esp32c6:CDCOnBoot=cdc,PartitionScheme=zigbee,ZigbeeMode=ed,FlashSize=8M,DebugLevel=info,EraseFlash=none
PORT ?= $(firstword $(wildcard /dev/cu.usbmodem*))
SKETCH := firmware

.PHONY: build flash monitor dev ports

build:
	arduino-cli compile --fqbn "$(BOARD)" --build-path "$(CURDIR)/.build/esp32" $(SKETCH)

flash: build
	arduino-cli upload --fqbn "$(BOARD)" --port "$(PORT)" --input-dir "$(CURDIR)/.build/esp32" $(SKETCH)

monitor:
	arduino-cli monitor --port "$(PORT)" --config baudrate=115200

dev: flash
	arduino-cli monitor --port "$(PORT)" --config baudrate=115200

ports:
	arduino-cli board list

.PHONY: test
CXX ?= c++
test:
	python3 -B -m unittest discover -s tests -p "test_*.py"
	mkdir -p .build
	$(CXX) -std=c++17 -Wall -Wextra -Ifirmware/src tests/debounce_test.cpp -o .build/debounce_test
	.build/debounce_test
	$(CXX) -std=c++17 -Wall -Wextra -Ifirmware/src tests/grid_test.cpp firmware/src/processing/grid_processor.cpp firmware/src/processing/volume_calculator.cpp -o .build/grid_test
	.build/grid_test
	$(CXX) -std=c++17 -Wall -Wextra -Ifirmware/src tests/volume_test.cpp firmware/src/processing/volume_calculator.cpp -o .build/volume_test
	.build/volume_test

.PHONY: ota
ota: build
	python3 tools/package_ota.py .build/esp32/firmware.ino.bin .build/ota
