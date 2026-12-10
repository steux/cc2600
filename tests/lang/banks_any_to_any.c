// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Calls between any pair of banks (F4, 32K)
#include "vcs.h"
unsigned char X, Y;
unsigned char trace[8];
unsigned char n, r;

void log(unsigned char v) { trace[n] = v; n++; }       // bank0
bank1 unsigned char twice(unsigned char v) { return v + v; }
bank3 void leaf() { log(3); }                           // bank3 -> bank0
bank2 void middle() { log(2); leaf(); log(4); }         // bank2 -> bank0, bank3
bank7 void top() { log(1); middle(); r = twice(21); log(5); }   // bank7 -> bank2, bank1
bank5 void same() { log(6); }
bank5 void caller5() { same(); log(7); }                // same bank call

void main()
{
    n = 0;
    top();
    caller5();
    X = 11; Y = 22;
    leaf();
    trace[7] = Y;          // Y is preserved by bank switching (X is not)
    while (1);
}
// EXPECT trace[0] = 1
// EXPECT trace[1] = 2
// EXPECT trace[2] = 3
// EXPECT trace[3] = 4
// EXPECT trace[4] = 5
// EXPECT trace[5] = 6
// EXPECT trace[6] = 7
// EXPECT r = 42
// EXPECT n = 8
// EXPECT trace[7] = 22
