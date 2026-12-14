// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Structures as function parameters (by value and by pointer), functions
// returning a pointer to a structure, structures in another bank
#include "vcs.h"
unsigned char X, Y;

struct pos { unsigned char x, y; };
typedef struct { struct pos p; unsigned char hp; } unit_t;

unit_t units[3];
unit_t boss;
unsigned char r1, r2, r3, r4, r5, r6;

unsigned char dist(struct pos a, struct pos b)   // by value
{
    return (a.x - b.x) + (a.y - b.y);
}

void hit(unit_t *u, unsigned char dmg)          // by pointer
{
    u->hp -= dmg;
}

unit_t *weakest()                                // returns a pointer
{
    unit_t *w;
    w = &units[0];
    for (Y = 1; Y < 3; Y++) {
        if (units[Y].hp < w->hp) w = &units[Y];
    }
    return w;
}

bank1 void heal(unit_t *u) { u->hp += 5; }       // pointer passed to another bank

void main()
{
    units[0].hp = 50; units[1].hp = 20; units[2].hp = 30;
    units[1].p.x = 9; units[1].p.y = 7;
    boss.p.x = 4; boss.p.y = 2; boss.hp = 99;
    r1 = dist(units[1].p, boss.p);               // 5 + 5
    hit(&units[2], 25);                          // 30 -> 5
    hit(&boss, 9);                               // 99 -> 90
    r2 = units[2].hp;
    r3 = boss.hp;
    r4 = weakest()->hp;                          // units[2]: 5
    unit_t *w;
    w = weakest();
    heal(w);
    r5 = units[2].hp;                            // 10
    r6 = sizeof(unit_t);                         // 3
    while (1);
}
// EXPECT r1 = 10
// EXPECT r2 = 5
// EXPECT r3 = 90
// EXPECT r4 = 5
// EXPECT r5 = 10
// EXPECT r6 = 3
