#!/usr/bin/env python3
# cc2600 language tests
# Copyright (C) 2026 JCV
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
"""Compiles each tests/lang/*.c (or the multi-file tests in tests/lang/*/),
runs the cartridge on a 6502 core (py65) with F8/F6/F4/EF bank switching
(and Superchip RAM), and
checks the final values of variables.

A test ends its main() with an infinite loop (while (1);). Expected values are
written in the test source:

    // EXPECT name = value
    // EXPECT name[index] = value      (byte of an array)
    // EXPECT_ERROR text               (compilation must fail with this text)

usage: run_tests.py [test names...]
"""
import glob
import os
import re
import subprocess
import sys
import tempfile

from py65.devices.mpu6502 import MPU

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC2600 = os.environ.get("CC2600", os.path.join(ROOT, "target", "release", "cc2600"))
HEADERS = os.path.join(ROOT, "headers")
# ROM size -> (first hotspot, number of banks). 4K has no bank switching
HOTSPOTS = {4096: None, 8192: (0xFF8, 2), 16384: (0xFF6, 4), 32768: (0xFF4, 8), 65536: (0xFE0, 16)}


# Memory map of the 2600 as the CPU core sees it: RAM, a few TIA/RIOT reads and
# the cartridge with its hotspots. Video and sound are ignored, the tests only
# look at the values left in RAM.
class Bus:
    def __init__(self, rom):
        self.rom = rom
        self.ram = bytearray(128)
        self.hot = HOTSPOTS[len(rom)]
        self.bank = 0
        # Superchip: cc2600 fills the first 256 bytes of each bank with $FF
        self.sc = bytearray(128) if len(rom) > 4096 and rom[:256] == b"\xff" * 256 else None

    def __len__(self):
        return 0x10000

    def _hotspot(self, a):
        if self.hot and self.hot[0] <= (a & 0xFFF) < self.hot[0] + self.hot[1]:
            self.bank = (a & 0xFFF) - self.hot[0]

    def __getitem__(self, addr):
        a = addr & 0x1FFF
        if a & 0x1000:
            if self.sc is not None and (a & 0xF80) == 0x080:
                return self.sc[a & 0x7F]
            v = self.rom[self.bank * 0x1000 + (a & 0xFFF)]
            self._hotspot(a)
            return v
        if (a & 0x0280) == 0x0080:
            return self.ram[a & 0x7F]
        return 0  # TIA / RIOT: INTIM = 0, inputs released

    def __setitem__(self, addr, v):
        a = addr & 0x1FFF
        if a & 0x1000:
            if self.sc is not None and (a & 0xF80) == 0:
                self.sc[a & 0x7F] = v
            self._hotspot(a)
        elif (a & 0x0280) == 0x0080:
            self.ram[a & 0x7F] = v


def run(rom, max_steps=2_000_000):
    bus = Bus(rom)
    mpu = MPU(memory=bus)
    mpu.pc = bus[0xFFFC] | (bus[0xFFFD] << 8)
    for _ in range(max_steps):
        pc = mpu.pc
        mpu.step()
        if mpu.pc == pc:  # JMP to itself: end of test
            return bus
    raise RuntimeError("test did not terminate")


def symbols(path):
    syms = {}
    for line in open(path):
        m = re.match(r"(\S+)\s+([0-9a-fA-F]{4})", line)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
    return syms


def run_test(sources):
    text = "".join(open(s).read() for s in sources)
    with tempfile.TemporaryDirectory() as tmp:
        out = os.path.join(tmp, "t.bin")
        res = subprocess.run(
            [CC2600, "-I" + HEADERS, "-g", "-o", out] + sources,
            capture_output=True, text=True, cwd=tmp)
        err = re.search(r"//\s*EXPECT_ERROR\s+(.+)", text)
        if err:
            msg = res.stdout + res.stderr
            if res.returncode != 0 and err.group(1).strip() in msg:
                return []
            return ["expected error '%s', got: %s" % (err.group(1).strip(), msg.strip()[:200])]
        if res.returncode != 0 or not os.path.exists(out):
            return ["compilation failed: " + (res.stdout + res.stderr).strip()[:400]]
        rom = open(out, "rb").read()
        syms = symbols(os.path.join(tmp, "t.sym"))
        bus = run(rom)
        failures = []
        for m in re.finditer(r"//\s*EXPECT\s+(\w+)(?:\[(\d+)\])?\s*=\s*(-?\w+)", text):
            name, index, value = m.group(1), int(m.group(2) or 0), int(m.group(3), 0) & 0xFF
            if name not in syms:
                failures.append("unknown symbol " + name)
                continue
            addr = syms[name] + index
            got = bus.sc[addr & 0x7F] if addr & 0x1000 else bus.ram[addr & 0x7F]
            if got != value:
                failures.append("%s[%d] = %d, expected %d" % (name, index, got, value))
        return failures


def main():
    tests = []
    for path in sorted(glob.glob(os.path.join(ROOT, "tests", "lang", "*"))):
        name = os.path.basename(path)
        if os.path.isdir(path):
            tests.append((name, sorted(glob.glob(os.path.join(path, "*.c")))))
        elif path.endswith(".c"):
            tests.append((name[:-2], [path]))
    if len(sys.argv) > 1:
        tests = [t for t in tests if t[0] in sys.argv[1:]]
    failed = 0
    for name, sources in tests:
        try:
            failures = run_test(sources)
        except Exception as e:  # noqa: BLE001
            failures = [str(e)]
        print(("OK   " if not failures else "FAIL ") + name)
        for f in failures:
            print("     " + f)
        failed += bool(failures)
    print("%d/%d tests passed" % (len(tests) - failed, len(tests)))
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
