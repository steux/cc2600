// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// main file
#include "vcs.h"
#include "game.h"
unsigned char X, Y;
unsigned char score;
unsigned char result, other, t2;
static unsigned char counter;           // private to this file
static void step() { counter++; }

void main()
{
    score = 0;
    counter = 10;
    step();
    add_points(5);
    add_points(table[2]);               // table defined in b_logic.c
    result = bonus();
    other = counter;                    // 11, not touched by b_logic.c
    t2 = LIVES;
    while (1);
}
// EXPECT score = 35
// EXPECT result = 70
// EXPECT other = 11
// EXPECT t2 = 3
