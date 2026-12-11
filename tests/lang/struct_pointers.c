// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Pointers to structures: &, ->, *p, pointer arithmetic, arrays of pointers,
// pointers to const structures (ROM), pointer fields (linked list)
#include "vcs.h"
unsigned char X, Y;

typedef struct { unsigned char x, y; short speed; } obj_t;
struct node { unsigned char value; struct node *next; };

obj_t enemies[4];
obj_t player;
const obj_t presets[2] = { {7, 8, 500}, {9, 10, 600} };
struct node list[3];
obj_t *p, *q;
obj_t *slots[2];
const obj_t *rp;
unsigned char a, b, c, d, e, f, g, h, k, n, sum, eq;

void main()
{
    enemies[0].x = 0; enemies[1].x = 10; enemies[2].x = 20; enemies[3].x = 30;
    p = &player;
    p->x = 42;
    p->speed = 1000;
    a = player.x;                    // 42
    b = player.speed >> 8;           // 3
    p = &enemies[1];
    c = p->x;                        // 10
    p++;
    d = p->x;                        // 20
    q = enemies;                     // first element
    e = q[3].x;                      // 30
    slots[0] = &enemies[3];
    slots[1] = &player;
    f = slots[1]->x + slots[0]->x;   // 42 + 30
    *p = player;                     // enemies[2] = player
    g = enemies[2].x;                // 42
    rp = &presets[1];
    h = rp->y;                       // 10
    k = rp->speed >> 8;              // 600 >> 8 = 2
    eq = (p == &enemies[2]);         // 1
    // linked list: 2 -> 0 -> 1
    list[0].value = 5; list[1].value = 6; list[2].value = 4;
    list[2].next = &list[0];
    list[0].next = &list[1];
    list[1].next = &list[1];
    n = list[2].next->next->value;   // 6
    sum = 0;
    struct node *it;
    it = &list[2];
    for (Y = 0; Y < 3; Y++) { sum += it->value; it = it->next; }   // 4 + 5 + 6
    while (1);
}
// EXPECT a = 42
// EXPECT b = 3
// EXPECT c = 10
// EXPECT d = 20
// EXPECT e = 30
// EXPECT f = 72
// EXPECT g = 42
// EXPECT h = 10
// EXPECT k = 2
// EXPECT eq = 1
// EXPECT n = 6
// EXPECT sum = 15
