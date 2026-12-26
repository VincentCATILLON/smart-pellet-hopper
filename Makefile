.PHONY: test build ota flash monitor ports dev versions package release

test:
	$(MAKE) -C packages/firmware test
	python3 -B -m unittest discover -s packages/home-assistant/tests
	node --check packages/zigbee2mqtt/smart-pellet-hopper.mjs
	python3 -B tools/release.py versions

build ota flash monitor ports dev:
	$(MAKE) -C packages/firmware $@

versions:
	python3 -B tools/release.py versions

package release:
	python3 -B tools/release.py $@ "$(PACKAGE)"
