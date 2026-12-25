"""Package an Arduino ESP32-C6 application as a Zigbee upgrade image."""
import hashlib
import json
from pathlib import Path
import re
import struct
import sys


def release_version(config):
    match = re.search(r'^constexpr char VERSION\[\] = "([^"]+)";', config, re.MULTILINE)
    number = r"(?:0|[1-9][0-9]*)"
    if not match or not re.fullmatch(rf"{number}\.{number}\.{number}", match[1]) or len(match[1]) > 16:
        raise ValueError("Expected MAJOR.MINOR.PATCH with at most 16 characters")
    return match[1]


def package(binary, output):
    app = binary.read_bytes()
    if len(app) < 24 or app[0] != 0xE9 or app[12:14] != b'\x0d\x00':
        raise ValueError("Expected ESP32-C6 application")
    if len(app) > 0x140000:
        raise ValueError("Application exceeds the Zigbee OTA partition")
    config = Path("firmware/src/config/ota.h").read_text()
    release = release_version(config)
    fields = dict(re.findall(r"constexpr uint\d+_t (\w+) = (\w+);", config))
    manufacturer, kind, version = (int(fields[k], 0) for k in ("MANUFACTURER", "IMAGE_TYPE", "FILE_VERSION"))
    if not 0 < version < 0xFFFFFFFF:
        raise ValueError("Invalid version")
    payload = struct.pack("<HI", 0, len(app)) + app
    header = struct.pack("<I5HIH32sI", 0x0BEEF11E, 0x0100, 56, 0, manufacturer,
                         kind, version, 2, b"HOPPER-TOF-DEV-V2", 56 + len(payload))
    image = header + payload
    output.mkdir(parents=True, exist_ok=True)
    file = output / f"hopper-v{release}.zigbee"
    file.write_bytes(image)
    entry = dict(manufacturerCode=manufacturer, imageType=kind, fileVersion=version,
                 fileSize=len(image), sha512=hashlib.sha512(image).hexdigest(),
                 url=file.name)
    (output / "index.json").write_text(json.dumps([entry], indent=2) + "\n")
    print(file.resolve())


if __name__ == "__main__":
    package(Path(sys.argv[1]), Path(sys.argv[2]))
