// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Structures returned by value
#include "vcs.h"
unsigned char X, Y;
struct pos { unsigned char x, y; };
typedef struct { struct pos p; short score; } entry_t;

entry_t table[3];
struct pos cur, other;
unsigned char a, b, c, d, e, f, g;

struct pos make(unsigned char x, unsigned char y)
{
    struct pos r;
    r.x = x;
    r.y = y;
    return r;
}

struct pos mirror(struct pos v)            // by value in, by value out
{
    struct pos r;
    r.x = v.y;
    r.y = v.x;
    return r;
}

entry_t best()
{
    if (table[1].score > table[0].score) return table[1];
    return table[0];
}

struct pos twice(unsigned char k) { return make(k + k, k); }   // returns another call

bank1 struct pos far_away() { return make(200, 100); }       // in another bank

unsigned char sum(struct pos v) { return v.x + v.y; }

void main()
{
    cur = make(3, 4);
    a = cur.x; b = cur.y;                   // 3 4
    other = mirror(cur);
    c = other.x;                            // 4
    table[0].score = 10; table[0].p.x = 1;
    table[1].score = 300; table[1].p.x = 2;
    table[2] = best();                      // table[1]
    d = table[2].p.x;                       // 2
    e = make(7, 8).y;                       // 8
    f = sum(twice(5));                      // 10 + 5
    cur = far_away();
    g = cur.x - cur.y;                      // 100
    while (1);
}
// EXPECT a = 3
// EXPECT b = 4
// EXPECT c = 4
// EXPECT d = 2
// EXPECT e = 8
// EXPECT f = 15
// EXPECT g = 100
