// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// shared.h - constants shared by the 6507 code (cc2600) and the ARM code (gcc)
// Only #define lines: both compilers include this file.

// ARM functions, selected by the 6507 before calling the ARM
#define FN_INIT         0
#define FN_VBLANK       1
#define FN_OVERSCAN     2

// Communication area (display variable "comm", must be the first display
// variable so that its offset is 0)
#define COMM_OFFSET     0
#define COMM_FN         0   // 6507 -> ARM : function to run
#define COMM_SWCHA      1   // 6507 -> ARM : joysticks
#define COMM_INPT4      2   // 6507 -> ARM : left fire button
#define COMM_SWCHB      3   // 6507 -> ARM : console switches
#define COMM_HMP0       4   // ARM -> 6507 : horizontal motion of player 0
#define COMM_BGCOLOR    5   // ARM -> 6507 : background color

// Datastreams used by the kernel
#define DS_GFX          0   // DS0DATA : GRP0 values
#define DS_COLORS       1   // DS1DATA : COLUP0 values

#define KERNEL_LINES    192
#define SPRITE_HEIGHT   16
