// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// game.c - 6507 side of a minimal CDFJ example, compiled with cc2600.
//
// The 6507 only runs the display kernel. The game logic runs on the ARM
// (arm/main.c), called during vertical blank and overscan.

#include "vcs.h"
#include "cdfj.h"
#include "shared.h"

// Files included in the cartridge by dasm
#define CDFJ_DRIVER  "cdfj_driver.bin"
#define CDFJ_ARM_BIN "build/arm.bin"

// Display data (4KB RAM shared with the ARM). The declaration order sets the
// offsets, exported to build/game_cdfj_layout.h for the ARM code.
display unsigned char comm[8];
display unsigned char gfx[KERNEL_LINES];
display unsigned char colors[KERNEL_LINES];

unsigned char X, Y;
unsigned char fn;

#define BLANK    40
#define OVERSCAN 30

// Sends the inputs to the ARM and runs the requested ARM function
void call_arm()
{
    CDFJ_SET_POINTER(COMM_OFFSET);
    *DSWRITE = fn;
    *DSWRITE = *SWCHA;
    *DSWRITE = *INPT4;
    *DSWRITE = *SWCHB;
    CDFJ_CALL_ARM();
    // The DSCOMM pointer now points to comm[COMM_HMP0]
}

// Rough horizontal positioning of player 0 (in bank1 to exercise CDFJ bank switching)
bank1 void init_position()
{
    strobe(WSYNC);
    X = 6;
    do { X--; } while (X >= 0);
    strobe(RESP0);
    strobe(WSYNC);
}

void main()
{
    CDFJ_FASTFETCH_ON();
    fn = FN_INIT;
    call_arm();
    init_position();

    while (1) {
        // Vertical sync
        *VBLANK = 2;
        *VSYNC = 2;
        strobe(WSYNC);
        strobe(WSYNC);
        strobe(WSYNC);
        *VSYNC = 0;

        // Vertical blank: game logic on the ARM
        *TIM64T = ((BLANK - 3) * 76 + 13) / 64;
        fn = FN_VBLANK;
        call_arm();
        *HMP0 = DSCOMM;     // fast fetch of comm[COMM_HMP0]
        *COLUBK = DSCOMM;   // fast fetch of comm[COMM_BGCOLOR]
        strobe(WSYNC);
        strobe(HMOVE);
        csleep(10);
        *HMP0 = 0;
        while (*INTIM);
        strobe(WSYNC);
        *VBLANK = 0;

        // Kernel: one datastream byte per register and per line
        for (Y = KERNEL_LINES; Y != 0; Y--) {
            strobe(WSYNC);
            *GRP0 = DS0DATA;    // DS_GFX
            *COLUP0 = DS1DATA;  // DS_COLORS
        }

        // Overscan
        *VBLANK = 2;
        *TIM64T = (OVERSCAN * 76 + 13) / 64;
        fn = FN_OVERSCAN;
        call_arm();
        while (*INTIM);
    }
}
