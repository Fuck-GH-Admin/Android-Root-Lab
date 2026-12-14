#!/usr/bin/env python3
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import tarfile
import tempfile


def main():
    bundle = Path(__file__).resolve().parent
    archive = bundle / "libusb-1.0.29.tar.bz2"
    expected = "5977fc950f8d1395ccea9bd48c06b3f808fd3c2c961b44b0c2e6e29fc3a70a85"
    with archive.open("rb") as stream:
        if hashlib.file_digest(stream, "sha256").hexdigest() != expected:
            raise SystemExit("The libusb source does not match the release checksum.")

    environment = os.environ.copy()
    environment.setdefault("CFLAGS", "-O2")
    compiler = environment.get("CC", "cc")
    with tempfile.TemporaryDirectory(prefix="sh51a-usb-") as workspace:
        work = Path(workspace)
        with tarfile.open(archive) as release:
            release.extractall(work, filter="data")
        source = work / "libusb-1.0.29"
        subprocess.run(["./configure", "--disable-static"], cwd=source, env=environment, check=True)
        subprocess.run(["make", "-j", str(min(8, os.cpu_count() or 1))], cwd=source, env=environment, check=True)

        library = (source / "libusb/.libs/libusb-1.0.so.0").resolve(strict=True)
        executable = work / "sh51a-usb-check"
        subprocess.run([
            compiler, "-O2", "-Wall", "-Wextra", "-Werror", "-I", str(source / "libusb"),
            str(bundle / "usb-check.c"), str(library), "-Wl,-rpath,$ORIGIN/../lib",
            "-o", str(executable),
        ], check=True)
        (bundle / "bin").mkdir(exist_ok=True)
        (bundle / "lib").mkdir(exist_ok=True)
        shutil.copy2(library, bundle / "lib/libusb-1.0.so.0")
        shutil.copy2(executable, bundle / "bin/sh51a-usb-check")


if __name__ == "__main__":
    main()
