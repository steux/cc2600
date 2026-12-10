// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// A subscript in X or Y used directly must not be overwritten by another subscript
#include "vcs.h"
unsigned char X, Y;
unsigned char a[4], b[4];
unsigned char i, cnt, k, m;
void main()
{
    a[0] = 1; a[1] = 5; a[2] = 2; a[3] = 7;
    b[0] = 3; b[1] = 3; b[2] = 3; b[3] = 3;
    i = 2;
    cnt = 0;
    for (Y = 0; Y < 4; Y++) {
        if (a[Y] < b[i]) cnt++;          // a[0], a[2]
    }
    X = 3;
    k = a[X] + b[i];                     // 7 + 3
    Y = 1;
    m = b[i] + a[Y];                     // 3 + 5
    while (1);
}
// EXPECT cnt = 2
// EXPECT k = 10
// EXPECT m = 8
