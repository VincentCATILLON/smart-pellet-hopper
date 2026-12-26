.PHONY: test build ota flash monitor ports dev versions package release

test:
	$(MAKE) -C firmware test
	node --check zigbee2mqtt/smart-pellet-hopper.mjs
	python3 -B tools/release.py versions

build ota flash monitor ports dev:
	$(MAKE) -C firmware $@

versions:
	python3 -B tools/release.py versions

package release:
	python3 -B tools/release.py $@ "$(PACKAGE)"
