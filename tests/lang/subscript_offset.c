// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Constant offset with X or Y: a[X + 1], a[2 + Y] (indexed addressing a+K,X)
#include "vcs.h"
unsigned char X, Y;
unsigned char a[6];
short s[4];
const unsigned char t[5] = {10, 11, 12, 13, 14};
unsigned char r1, r2, r3, r4, r5;
void main()
{
    for (X = 0; X < 5; X++) a[X + 1] = t[X];     // a[1..5] = 10..14
    Y = 1;
    r1 = a[2 + Y];                              // a[3] = 12
    s[Y + 2] = 1000;                            // s[3]
    r2 = s[3] >> 8;                             // 3
    r3 = s[3];                                  // 232
    X = 2;
    r4 = t[X + 2] + a[Y + 1];                   // 14 + 11
    r5 = Y + X;                                 // registers unchanged: 3
    while (1);
}
// EXPECT a[1] = 10
// EXPECT a[5] = 14
// EXPECT r1 = 12
// EXPECT r2 = 3
// EXPECT r3 = 232
// EXPECT r4 = 25
// EXPECT r5 = 3
