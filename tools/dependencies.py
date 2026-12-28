#!/usr/bin/env python3
"""Fetch the Ogg and Vorbis sources that the game was built with into src/lib/.

    tools/dependencies.py       (make dependencies; make setup and every comparison run it too)

config/ogg-vorbis.json names the two releases of Xiph.Org, their hashes and the files the game needs. The files are the
released ones, unchanged. The archives are kept in build/downloads/, so a second time needs no network.
"""
import fcntl
import hashlib
import json
import shutil
import sys
import tarfile
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PINS = ROOT / "config/ogg-vorbis.json"
TARGET = ROOT / "src/lib"
DONE = ROOT / "build/downloads/ogg-vorbis.done"  # the pins that src/lib/ was made from


def archive(pin):
    """The path of the release's archive, downloaded if need be."""
    path = DONE.parent / Path(pin["urls"][0]).name
    if not path.is_file():
        for url in pin["urls"]:
            try:
                with urllib.request.urlopen(url, timeout=60) as response:
                    data = response.read()
            except OSError as error:
                print(f"dependencies: {url}: {error}", file=sys.stderr)
                continue
            path.write_bytes(data)
            break
        else:
            sys.exit(f"dependencies: no {path.name}: download it from {pin['urls'][0]} to {path}")
    if hashlib.sha256(path.read_bytes()).hexdigest() != pin["sha256"]:
        path.unlink()
        sys.exit(f"dependencies: {path.name} was not the pinned release and is deleted; try again")
    return path


def ready():
    """Bring src/lib/ to what the pins say. Costs nothing when it is."""
    text, pins = PINS.read_text(), json.loads(PINS.read_text())
    names = [f"{folder}/{name}" for folder, pin in pins.items() for name in pin["files"]]
    if DONE.is_file() and DONE.read_text() == text and all((TARGET / name).is_file() for name in names):
        return
    DONE.parent.mkdir(parents=True, exist_ok=True)
    with (DONE.parent / ".lock").open("w") as lock:  # one process at a time
        fcntl.flock(lock, fcntl.LOCK_EX)
        fetch(text, pins)


def fetch(text, pins):
    DONE.unlink(missing_ok=True)
    for folder, pin in pins.items():
        path = archive(pin)
        shutil.rmtree(TARGET / folder, ignore_errors=True)
        with tarfile.open(path) as release:
            for name in pin["files"]:
                file = TARGET / folder / name
                file.parent.mkdir(parents=True, exist_ok=True)
                file.write_bytes(release.extractfile(f"{path.name.removesuffix('.tar.gz')}/{name}").read())
    DONE.write_text(text)
    print(f"dependencies: {sum(len(pin['files']) for pin in pins.values())} files of Ogg and Vorbis in {TARGET.relative_to(ROOT)}/", file=sys.stderr)


if __name__ == "__main__":
    if len(sys.argv) > 1:
        sys.exit(__doc__)
    ready()
