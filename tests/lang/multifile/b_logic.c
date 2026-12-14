// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// second file: same header, its own static symbols
#include "vcs.h"
#include "game.h"
const unsigned char table[4] = {10, 20, 30, 40};
static unsigned char counter;           // another variable with the same name
static void step() { counter += 2; }    // and another function

void add_points(unsigned char p)
{
    step();
    score = score + p;
}

bank1 unsigned char bonus()
{
    return score + score;
}
