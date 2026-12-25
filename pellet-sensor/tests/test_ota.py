import hashlib
import json
from pathlib import Path
import struct
import tempfile
import unittest

from tools.package_ota import package, release_version


class PackageTest(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.binary = self.root / "app.bin"
        self.header = b"\xe9" + bytes(11) + b"\x0d" + bytes(11)

    def test_release_version(self):
        for value in ("4", "v1.0.0", "01.2.3", "1.02.3", "1.0.0-beta", "1234567890123.0.0"):
            with self.assertRaises(ValueError):
                release_version(f'constexpr char VERSION[] = "{value}";')
        self.assertEqual(release_version('constexpr char VERSION[] = "0.4.1";'), "0.4.1")

    def test_round_trip(self):
        app = self.header + b"sample payload"
        self.binary.write_bytes(app)
        package(self.binary, self.root)
        entry, = json.loads((self.root / "index.json").read_text())
        version = release_version(Path("firmware/src/config/ota.h").read_text())
        self.assertEqual(entry["url"], f"hopper-v{version}.zigbee")
        self.assertGreater(entry["fileVersion"], 4)
        data = (self.root / entry["url"]).read_bytes()
        self.assertEqual(data[:10], bytes.fromhex("1ef1ee0b000138000000"))
        self.assertEqual(struct.unpack_from("<HHIH", data, 10),
                         (0xFFF1, 0x484F, entry["fileVersion"], 2))
        self.assertEqual(struct.unpack_from("<IHI", data, 52), (len(data), 0, len(app)))
        self.assertEqual(data[62:], app)
        self.assertEqual(entry["fileSize"], len(data))
        self.assertEqual(entry["sha512"], hashlib.sha512(data).hexdigest())

    def test_invalid_images(self):
        for app in (b"", bytes(24), self.header + bytes(0x140000)):
            self.binary.write_bytes(app)
            with self.assertRaises(ValueError):
                package(self.binary, self.root)
