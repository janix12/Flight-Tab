"""Package a local Tab5 build for Pages and a self-contained offline USB install."""
import hashlib
import json
import re
import shutil
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "firmware"
PUBLIC = ROOT / "install"
VERSION = re.search(r'FW_VERSION "(\d+\.\d+\.\d+)"', (ROOT / "FlightTab/firmware_version.h").read_text())[1]
OUT = PUBLIC / VERSION

def main():
    OUT.mkdir(parents=True, exist_ok=True)
    full = (BUILD / "FlightTab-Tab5-full.bin").read_bytes()
    # Read the selector from the merged build so the package uses the same Arduino core.
    parts = [
        ("bootloader", 0x2000, (BUILD / "FlightTab.ino.bootloader.bin").read_bytes()),
        ("partitions", 0x8000, (BUILD / "FlightTab.ino.partitions.bin").read_bytes()),
        ("app", 0x10000, (BUILD / "FlightTab.ino.bin").read_bytes()),
        ("world", 0x6d0000, (ROOT / "maps/WORLD.FDM").read_bytes()),
        ("boot_app0", 0xe000, full[0xe000:0x10000]),
    ]
    records = {}
    sums = []
    for name, offset, data in parts:
        if not data or len(data) % 4 or full[offset:offset+len(data)] != data:
            raise ValueError(f"{name} differs from the merged build")
        if name in ("app", "bootloader") and (data[0] != 0xe9 or int.from_bytes(data[12:14], "little") != 18):
            raise ValueError(f"{name} is not an ESP32-P4 image")
        filename = "WORLD.FDM" if name == "world" else f"FlightTab-{name}.bin"
        path = OUT / filename
        if path.exists() and path.read_bytes() != data:
            raise ValueError(f"Existing version has different bytes. Bump FW_VERSION before publishing {name}.")
        path.write_bytes(data)
        digest = hashlib.sha256(data).hexdigest()
        records[name] = dict(file=filename, address=offset, size=len(data), sha256=digest, md5=hashlib.md5(data).hexdigest())
        sums.append(f"{digest}  {filename}")
    (OUT / "manifest.json").write_text(json.dumps(dict(version=VERSION, chip="ESP32-P4", parts=records), indent=2)+"\n")
    (OUT / "SHA256SUMS.txt").write_text("\n".join(sums)+"\n", encoding="ascii")
    versions = [d.name for d in PUBLIC.iterdir() if d.is_dir() and re.fullmatch(r"\d+\.\d+\.\d+", d.name) and (d/"manifest.json").is_file()]
    versions.sort(key=lambda version: tuple(map(int, version.split("."))), reverse=True)
    (PUBLIC/"versions.json").write_text(json.dumps(versions)+"\n")
    with zipfile.ZipFile(BUILD / f"FlightTab-{VERSION}-USB.zip", "w", zipfile.ZIP_DEFLATED) as archive:
        for path in sorted(OUT.iterdir()):
            archive.write(path, path.name)
        archive.write(ROOT / "docs/usb.md", "USB.md")
    print(f"Flight Tab {VERSION}: {len(parts)} verified segments")

if __name__ == "__main__":
    main()
