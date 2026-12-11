// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// EF + Superchip (EFSC, 64K): calls between banks 0-15, Superchip RAM
#include "vcs.h"
unsigned char X, Y;
unsigned char n, r;
superchip unsigned char trace[16];

void log(unsigned char v) { trace[n] = v; n++; }       // bank0
bank8 unsigned char twice(unsigned char v) { return v + v; }
bank15 void leaf() { log(15); }                         // bank15 -> bank0
bank9 void middle() { log(9); leaf(); log(10); }        // bank9 -> bank0, bank15
bank12 void top() { log(12); middle(); r = twice(21); log(13); }   // bank12 -> bank9, bank8
bank3 void low() { log(3); }

void main()
{
    n = 0;
    top();
    low();
    X = 11; Y = 22;
    leaf();
    trace[7] = Y;          // Y is preserved by bank switching (X is not)
    while (1);
}
// EXPECT trace[0] = 12
// EXPECT trace[1] = 9
// EXPECT trace[2] = 15
// EXPECT trace[3] = 10
// EXPECT trace[4] = 13
// EXPECT trace[5] = 3
// EXPECT trace[6] = 15
// EXPECT trace[7] = 22
// EXPECT r = 42
// EXPECT n = 7
