"""Build and publish a single independently versioned package from main."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import zipfile

PACKAGES = ("firmware", "home-assistant", "zigbee2mqtt")
ROOT = Path(__file__).resolve().parents[1]
REPO = "VincentCATILLON/smart-pellet-hopper"
INSTALL = {
    "firmware": "Choose the .zigbee file in Zigbee2MQTT → OTA → Custom firmware. The .bin is an application image for the existing ESP32-C6 partition layout.",
    "home-assistant": "Extract the ZIP into /config/, restart Home Assistant and open Settings → Devices & services → Helpers.",
    "zigbee2mqtt": "Save the .mjs file under Settings → Dev console → External converters. Replace any existing converter for this model, then interview the device.",
}


def run(*args):
    subprocess.run(args, cwd=ROOT, check=True)


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, text=True).strip()


def metadata(package):
    folder = ROOT / "packages" / package
    if package == "firmware":
        config = (folder / "firmware/src/config/ota.h").read_text()
        version = re.search(r'char VERSION\[\] = "([^"]+)"', config)[1]
    elif package == "home-assistant":
        version = json.loads((folder / "custom_components/pellet_hopper/manifest.json").read_text())["version"]
    else:
        version = (folder / "VERSION").read_text().strip()
    if not re.fullmatch(r"(?:0|[1-9][0-9]*)(?:\.(?:0|[1-9][0-9]*)){2}", version):
        raise ValueError(f"Invalid release version: {version}")
    notes = (folder / "CHANGELOG.md").read_text().split(f"## {version}\n", 1)
    if len(notes) != 2 or not (body := notes[1].split("\n## ", 1)[0].strip()):
        raise ValueError(f"Missing changelog entry for {package} {version}")
    return folder, version, body


def tag_name(package, version):
    return f"@smart-pellet-hopper/{package}@{version}"


def output_dir(package, version):
    path = ROOT / ".build/releases" / package / version
    path.mkdir(parents=True, exist_ok=True)
    return path


def firmware_assets(image, output, version, number):
    data = image.read_bytes()
    if (struct.unpack_from("<I5HI", data) != (0x0BEEF11E, 256, 56, 0, 0xFFF1, 0x484F, number)
            or struct.unpack_from("<IHI", data, 52) != (len(data), 0, len(data) - 62)
            or (version + "\0").encode() not in data[62:]):
        raise ValueError(f"Firmware header or embedded version mismatch for {image}")
    ota = output / image.name
    shutil.copyfile(image, ota)
    binary = ota.with_suffix(".bin")
    binary.write_bytes(data[62:])
    index = output / "index.json"
    entry = dict(manufacturerCode=0xFFF1, imageType=0x484F, fileVersion=number,
                 fileSize=len(data), sha512=hashlib.sha512(data).hexdigest(), url=ota.name)
    index.write_text(json.dumps([entry], indent=2) + "\n")
    return [ota, binary, index]


def ha_assets(folder, output, version):
    component = folder / "custom_components/pellet_hopper"
    archive = output / f"pellet-hopper-{version}.zip"
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED) as z:
        if (folder / "LICENSE").is_file():
            z.write(folder / "LICENSE", "custom_components/pellet_hopper/LICENSE")
        for path in sorted(component.rglob("*")):
            if path.is_file() and path.suffix in {".py", ".json", ".png"} and not path.is_symlink():
                z.write(path, path.relative_to(folder))
    with zipfile.ZipFile(archive) as z:
        if z.testzip() or json.loads(z.read("custom_components/pellet_hopper/manifest.json"))["version"] != version:
            raise ValueError("Invalid Home Assistant archive")
    return [archive]


def build(package, folder, version):
    output = output_dir(package, version)
    if package == "firmware":
        run("make", "-C", folder, "test", "ota")
        config = (folder / "firmware/src/config/ota.h").read_text()
        number = int(re.search(r"FILE_VERSION = (\d+);", config)[1])
        return firmware_assets(folder / f".build/ota/hopper-v{version}.zigbee", output, version, number)
    if package == "home-assistant":
        run("python3", "-B", "-m", "unittest", "discover", "-s", folder / "tests")
        return ha_assets(folder, output, version)
    module = folder / "smart-pellet-hopper.mjs"
    run("node", "--check", module)
    return [Path(shutil.copyfile(module, output / module.name))]


def checksums(assets):
    sums = assets[0].parent / "SHA256SUMS"
    sums.write_text("".join(f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}\n" for p in assets))
    return [*assets, sums]


def publish(package, version, body, assets, commit):
    tag = tag_name(package, version)
    if git("tag", "--list", tag):
        if git("rev-parse", tag + "^{commit}") != commit:
            raise ValueError(f"{tag} already points to another commit")
    else:
        run("git", "tag", "-a", tag, commit, "-m", tag)
    run("git", "push", "origin", f"refs/tags/{tag}")
    run("gh", "release", "create", tag, "--repo", REPO, "--verify-tag", "--title", tag,
        "--notes", body + "\n\n" + INSTALL[package], "--latest=false", *assets)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("command", choices=["versions", "package", "release"])
    parser.add_argument("package", nargs="?", choices=PACKAGES)
    args = parser.parse_args()
    if args.command == "versions":
        for name in PACKAGES:
            print(tag_name(name, metadata(name)[1]))
        return
    if not args.package:
        parser.error("Choose one package")
    folder, version, body = metadata(args.package)
    if args.command == "release":
        commit = git("rev-parse", "HEAD")
        if (git("branch", "--show-current") != "main" or git("status", "--porcelain")
                or git("ls-remote", "origin", "refs/heads/main").split()[0] != commit):
            parser.error("Publish from a clean main branch synchronized with origin/main")
    assets = checksums(build(args.package, folder, version))
    print(assets[0].parent)
    if args.command == "release":
        if git("status", "--porcelain") or git("rev-parse", "HEAD") != commit:
            parser.error("Source changed during packaging")
        publish(args.package, version, body, assets, commit)


if __name__ == "__main__":
    main()
