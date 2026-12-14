// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
#include "vcs.h"
#include "objects.h"
unsigned char X, Y;
obj_t hero;
obj_t enemies[2];
unsigned char hx, ex, sx;
void main()
{
    hero.x = 1; enemies[1].x = 10;
    move(&hero, 2);
    move(&enemies[1], 5);
    move(spare(), 7);
    hx = hero.x;
    ex = enemies[1].x;
    sx = spare()->x;
    while (1);
}
// EXPECT hx = 3
// EXPECT ex = 15
// EXPECT sx = 27
