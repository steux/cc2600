// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Structure with an array field and a pointer field, local structures
#include "vcs.h"
unsigned char X, Y;
const unsigned char gfx[4] = {0x11, 0x22, 0x33, 0x44};
struct sprite { unsigned char frames[3]; unsigned char *data; unsigned char h; };
struct sprite hero;
unsigned char a, b, c, d;

unsigned char local_test()
{
    struct sprite tmp;
    tmp.h = 7;
    tmp.frames[2] = 9;
    return tmp.h + tmp.frames[2];
}

void main()
{
    hero.frames[0] = 1;
    hero.frames[1] = 2;
    hero.data = gfx;
    hero.h = 4;
    Y = 2;
    a = hero.data[Y];       // 0x33
    b = hero.frames[1];
    c = local_test();       // 16
    d = sizeof(hero);       // 3 + 2 + 1
    while (1);
}
// EXPECT a = 0x33
// EXPECT b = 2
// EXPECT c = 16
// EXPECT d = 6
