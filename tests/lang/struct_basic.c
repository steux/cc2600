// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Structures: variables, arrays of structures, nested structures, typedef,
// initializers in ROM, whole structure assignment, sizeof
#include "vcs.h"
unsigned char X, Y;

struct pos { unsigned char x, y; };
typedef struct {
    struct pos p;
    short speed;
    unsigned char flags;
} object_t;

object_t enemies[4];
struct pos cursor;
object_t player;
const struct pos starts[3] = { {10, 20}, {30, 40}, {50} };
struct pos path[2];
unsigned char i, j, sx, sy, s1, s2, s3, total, hi, nested;
const unsigned char order[3] = {2, 0, 1};

void main()
{
    for (i = 0; i < 3; i++) {
        enemies[i].p.x = starts[i].x;
        enemies[i].p.y = starts[i].y;
        enemies[i].speed = 300;
        enemies[i].flags = i;
    }
    cursor.x = 5;
    cursor.y = cursor.x + 1;
    player.p = cursor;                  // nested structure assignment
    enemies[3] = player;                // array element = variable
    path[0] = starts[1];                // ROM to RAM
    path[1] = path[0];
    sx = enemies[3].p.x;                // 5
    sy = enemies[2].p.y;                // 0 (missing initializer value)
    j = 1;
    total = enemies[j].p.x + enemies[j + 1].p.x;   // 30 + 50
    hi = enemies[1].speed >> 8;         // 300 >> 8 = 1
    nested = enemies[order[j]].p.x;     // enemies[0].p.x = 10
    s1 = sizeof(struct pos);            // 2
    s2 = sizeof(object_t);              // 2 + 2 + 1
    s3 = sizeof(enemies);               // 4 * 5
    while (1);
}
// EXPECT sx = 5
// EXPECT sy = 0
// EXPECT total = 80
// EXPECT hi = 1
// EXPECT nested = 10
// EXPECT s1 = 2
// EXPECT s2 = 5
// EXPECT s3 = 20
// EXPECT path__x[1] = 30
// EXPECT path__y[1] = 40
// EXPECT player__p__y = 6
// EXPECT enemies__p__y[3] = 6
