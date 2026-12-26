# Contributing to Smart Pellet Hopper

Each software package has its own SemVer and changelog. The scoped names identify
Git tags and [GitHub releases](https://github.com/VincentCATILLON/smart-pellet-hopper/releases).
No npm account is needed.

For Home Assistant changes, tests and releases, use [ha-smart-pellet-hopper](https://github.com/VincentCATILLON/ha-smart-pellet-hopper#development-and-releases).

## Development and releases

Run commands from the repository root with Python 3.11+, Node.js and a
C++17 compiler. Firmware builds also require the [Arduino toolchain](firmware/README.md).
Use the GitHub CLI authenticated with write access for publication.

```sh
make versions
make test
make ota
make package PACKAGE=zigbee2mqtt
make release PACKAGE=zigbee2mqtt
```

Set `PACKAGE` to `firmware` or `zigbee2mqtt`.
Update the package changelog and its version in `firmware/src/config/ota.h` or `zigbee2mqtt/VERSION`, respectively,
relative to the repository root. Increase the firmware OTA file version
with every firmware release. Commit and push to main before publishing.

Packaging writes to `.build/releases/<package>/<version>/`. Publication
runs locally, checks the package, creates an annotated tag such as
`@smart-pellet-hopper/firmware@0.5.1` and uploads the assets with their
SHA-256 checksums. No hosted runner or paid service is required.
Select the release for the package you need. The repository-wide latest
release can belong to a different package.
