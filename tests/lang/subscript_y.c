// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Y and X used together with a subscript that needs Y or X
#include "vcs.h"
unsigned char X, Y;
unsigned char a[8], b[8];
unsigned char i, j, k, m;

void main()
{
    for (X = 0; X < 8; X++) { a[X] = 0; b[X] = X + 100; }
    i = 2;
    Y = 33;
    a[i] = Y;               // a[2] = 33 (not i)
    k = a[i] + Y;           // 66
    Y = a[i];               // Y = 33
    m = Y;
    j = 6;
    X = 3;
    a[i] = b[j] - X;        // 106 - 3
    while (1);
}
// EXPECT a[2] = 103
// EXPECT k = 66
// EXPECT m = 33
