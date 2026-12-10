// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// 16 bits array element assigned with a variable subscript
#include "vcs.h"
unsigned char X, Y;
short sp[4];
unsigned char hi, lo, i;
void main()
{
    for (i = 0; i < 3; i++) sp[i] = 300;
    hi = sp[1] >> 8;
    lo = sp[1];
    while (1);
}
// EXPECT hi = 1
// EXPECT lo = 44
