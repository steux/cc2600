// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
#include "vcs.h"
#include "objects.h"
unsigned char X, Y;
pos_t hero;
unsigned char hx, hy;
void main()
{
    hero.x = 10;
    hero.y = 20;
    move_hero(5);
    hx = hero.x;
    hy = hero.y;
    while (1);
}
// EXPECT hx = 15
// EXPECT hy = 21
