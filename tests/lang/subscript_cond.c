// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Comparisons with a subscript, and Y preserved on every path
#include "vcs.h"
unsigned char X, Y;
unsigned char a[8];
unsigned char i, n, found, y1, y2, y3, z;

void main()
{
    for (X = 0; X < 8; X++) a[X] = 7 - X;   // 7 6 5 4 3 2 1 0
    Y = 99;
    found = 0;
    i = 0;
    while (a[i] != 3) i++;                   // i = 4
    if (a[i] == 3) found = 1;
    y1 = Y;
    i = 7;
    if (a[i]) n = 1; else n = 2;             // a[7] == 0 -> branch taken
    y2 = Y;
    if (a[2] > a[i]) z = 5;                  // constant + general subscript
    i = 1;
    if (a[i] < 6) z = 9;                     // false
    y3 = Y;
    while (1);
}
// EXPECT found = 1
// EXPECT n = 2
// EXPECT y1 = 99
// EXPECT y2 = 99
// EXPECT y3 = 99
// EXPECT z = 5
