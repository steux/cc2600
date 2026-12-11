// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Two general subscripts in one expression (the second one uses X)
#include "vcs.h"
unsigned char X, Y;
unsigned char a[8], b[8];
const unsigned char t[4] = {10, 20, 30, 40};
unsigned char i, j, k, sum, cnt;

void main()
{
    for (X = 0; X < 8; X++) { a[X] = 0; b[X] = X * 2; }
    i = 1; j = 3;
    a[i] = b[j];            // a[1] = 6
    a[i + 1] = t[j];        // a[2] = 40
    sum = b[i] + t[j - 1];  // 2 + 30
    k = a[b[i]];            // a[2] = 40 (nested)
    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (b[i] == t[0] - 4) cnt++;   // b[3] == 6
    }
    X = 77; Y = 55;
    a[5] = 0;
    i = 4; j = 5;
    a[i] = b[j];            // X and Y must survive
    while (1);
}
// EXPECT a[1] = 6
// EXPECT a[2] = 40
// EXPECT a[4] = 10
// EXPECT sum = 32
// EXPECT k = 40
// EXPECT cnt = 1
