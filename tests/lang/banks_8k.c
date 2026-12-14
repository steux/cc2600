// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// F8 (8K): bank1 calls back into bank0
#include "vcs.h"
unsigned char X, Y;
unsigned char a, b;
void set_a() { a = 10; }
bank1 void work() { set_a(); b = a + 5; }
void main()
{
    work();
    while (1);
}
// EXPECT a = 10
// EXPECT b = 15
