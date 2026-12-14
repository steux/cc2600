#!/usr/bin/env python3
# Copyright (C) 2026 JCV
# SPDX-License-Identifier: GPL-3.0-or-later
"""Functional check of a cc2600 CDFJ ROM without an emulator.

Runs the 6507 code of a CDFJ cartridge (py65 6502 core) against a minimal
model of the CDFJ cartridge (banks, hotspots, DSPTR/DSWRITE, fast fetch) and a
Python stand-in for the ARM code of examples/cdfj. It checks bank switching,
the 6507 -> ARM communication and that every datastream fast fetch reads the
intended stream (and that no other LDA # is hijacked).

It does not model TIA/RIOT timing: use Stella for that.

usage: cdfj_sim_check.py game.bin game_cdfj_layout.h
"""
import re
import sys
from py65.devices.mpu6502 import MPU

ROM = open(sys.argv[1], "rb").read()
LAYOUT = dict(
    (m.group(1), int(m.group(2), 0))
    for m in re.finditer(r"#define (DD_\w+)\s+(0x[0-9a-fA-F]+|\d+)", open(sys.argv[2]).read())
)
assert len(ROM) == 32768, "CDFJ ROM must be 32KB"

KERNEL_LINES, SPRITE_HEIGHT = 192, 16
HOTSPOT_BANK = {0xFF4: 6, 0xFF5: 0, 0xFF6: 1, 0xFF7: 2, 0xFF8: 3, 0xFF9: 4, 0xFFA: 5, 0xFFB: 6}


class Cart:
    def __init__(self):
        self.bank = 6                    # CDFJ powers up in bank 6
        self.ram = bytearray(4096)       # display data
        self.ptr = [0] * 36              # datastream pointers (0x20 = DSCOMM)
        self.inc = [0] * 36              # increments: random at power-up (0 here)
        self.mode = 0xFF                 # fast fetch off
        self.fetches = {}
        self.bank_history = [6]
        self.calls = []
        self.arm_y = 0
        self.frame = 0

    def rom(self, off):
        return ROM[0x1000 * (self.bank + 1) + off]

    def fetch(self, stream):
        v = self.ram[self.ptr[stream] & 0xFFF]
        self.ptr[stream] += self.inc[stream]
        self.fetches[stream] = self.fetches.get(stream, 0) + 1
        return v

    def switch(self, off):
        if off in HOTSPOT_BANK:
            self.bank = HOTSPOT_BANK[off]
            self.bank_history.append(self.bank)

    def read(self, off, is_lda_operand):
        v = self.rom(off)
        if is_lda_operand and (self.mode & 0x0F) == 0 and v <= 0x23:
            return self.fetch(v)
        self.switch(off)
        return v

    def write(self, off, v):
        if off == 0xFF0:
            self.ram[self.ptr[0x20] & 0xFFF] = v
            self.ptr[0x20] += 1
        elif off == 0xFF1:
            self.ptr[0x20] = ((self.ptr[0x20] << 8) & 0xF00) | v
        elif off == 0xFF2:
            self.mode = v
        elif off == 0xFF3 and v in (0xFE, 0xFF):
            self.arm_main()
        self.switch(off)

    # Python stand-in for examples/cdfj/arm/main.c
    def arm_main(self):
        comm = LAYOUT["DD_comm"]
        fn, swcha, inpt4 = self.ram[comm], self.ram[comm + 1], self.ram[comm + 2]
        self.calls.append(fn)
        if fn == 0:
            self.inc = [1] * 35 + [0]   # setIncrement(i, 1, 0) for i in 0..34
            self.arm_y = (KERNEL_LINES - SPRITE_HEIGHT) // 2
        elif fn == 1:
            hm = 0
            if not swcha & 0x80:
                hm = 0xF0
            if not swcha & 0x40:
                hm = 0x10
            self.ram[comm + 4] = hm
            self.ram[comm + 5] = 0x00 if inpt4 & 0x80 else 0x42
        if fn in (0, 1):
            g, c = LAYOUT["DD_gfx"], LAYOUT["DD_colors"]
            self.ram[g:g + KERNEL_LINES] = bytes(KERNEL_LINES)
            self.ram[c:c + KERNEL_LINES] = bytes(KERNEL_LINES)
            for i in range(SPRITE_HEIGHT):
                self.ram[g + self.arm_y + i] = 0x80 + i      # recognizable values
                self.ram[c + self.arm_y + i] = 0x40 + i
            self.ptr[0], self.ptr[1] = g, c
        if fn == 2:
            self.frame += 1


class Bus:
    """6507 address space: 13 bit, TIA / RIOT / cartridge."""

    def __init__(self, cart):
        self.cart = cart
        self.riot_ram = bytearray(128)
        self.pc = 0
        self.tia_writes = []
        self.swcha = 0xFF
        self.inpt4 = 0x80

    def __len__(self):
        return 0x10000

    def __getitem__(self, addr):
        a = addr & 0x1FFF
        if a & 0x1000:
            is_operand = addr == ((self.pc + 1) & 0xFFFF) and self.cart.rom(self.pc & 0xFFF) == 0xA9
            return self.cart.read(a & 0xFFF, is_operand)
        if (a & 0x0280) == 0x0080:
            return self.riot_ram[a & 0x7F]
        if (a & 0x0280) == 0x0280:
            return {0x280: self.swcha, 0x282: 0xFF}.get(a & 0x2FF, 0)   # INTIM = 0
        return {0x0C: self.inpt4}.get(a & 0x0F, 0)

    def __setitem__(self, addr, v):
        a = addr & 0x1FFF
        if a & 0x1000:
            self.cart.write(a & 0xFFF, v)
        elif (a & 0x0280) == 0x0080:
            self.riot_ram[a & 0x7F] = v
        elif (a & 0x0280) == 0:
            self.tia_writes.append((a & 0x3F, v))


def run(frames, swcha=0xFF, inpt4=0x80):
    cart = Cart()
    bus = Bus(cart)
    bus.swcha, bus.inpt4 = swcha, inpt4
    mpu = MPU(memory=bus)
    mpu.pc = bus[0xFFFC] | (bus[0xFFFD] << 8)
    steps = 0
    while cart.frame < frames and steps < 2_000_000:
        bus.pc = mpu.pc
        mpu.step()
        steps += 1
    return cart, bus


def check(name, cond):
    print(("OK   " if cond else "FAIL ") + name)
    return cond


ok = True
cart, bus = run(3)
ok &= check("reaches 3 frames (ARM overscan calls)", cart.frame == 3)
ok &= check("ARM call sequence INIT, (VBLANK, OVERSCAN) x3",
            cart.calls == [0, 1, 2, 1, 2, 1, 2])
ok &= check("bank switch to cc2600 bank1 (CDFJ bank 5) and back to bank 6",
            5 in cart.bank_history and cart.bank == 6)
ok &= check("RESP0 strobed by the banked function", any(r == 0x10 for r, _ in bus.tia_writes))
ok &= check("fast fetch DS0 read 192 times per frame", cart.fetches.get(0) == 3 * 192)
ok &= check("fast fetch DS1 read 192 times per frame", cart.fetches.get(1) == 3 * 192)
ok &= check("fast fetch DSCOMM read twice per frame", cart.fetches.get(0x20) == 3 * 2)
ok &= check("no other datastream fetched (no hijacked LDA #)",
            set(cart.fetches) == {0, 1, 0x20})
grp0 = [v for r, v in bus.tia_writes if r == 0x1B]
frame_grp0 = grp0[-192:]
y = (KERNEL_LINES - SPRITE_HEIGHT) // 2
ok &= check("GRP0 receives the sprite drawn by the ARM at the right lines",
            frame_grp0[y:y + 16] == [0x80 + i for i in range(16)] and frame_grp0[0] == 0)
colup0 = [v for r, v in bus.tia_writes if r == 0x06][-192:]
ok &= check("COLUP0 receives the colors datastream", colup0[y:y + 16] == [0x40 + i for i in range(16)])

cart, bus = run(2, swcha=0x7F, inpt4=0x00)   # joystick right + fire
hmp0 = [v for r, v in bus.tia_writes if r == 0x20 and v]
colubk = [v for r, v in bus.tia_writes if r == 0x09]
ok &= check("joystick right -> HMP0 = $F0 from the ARM (DSCOMM fetch)", 0xF0 in hmp0)
ok &= check("fire -> COLUBK = $42 from the ARM (DSCOMM fetch)", 0x42 in colubk)

sys.exit(0 if ok else 1)
