// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// Constant linked structures in ROM: pointer fields initialized with &name[k]
#include "vcs.h"
unsigned char X, Y;
struct step { unsigned char value; const struct step *next; };
const struct step chain[3] = { {1, &chain[2]}, {2, &chain[0]}, {4, &chain[1]} };
const struct step *it;
unsigned char sum, last;
void main()
{
    it = &chain[0];
    sum = 0;
    for (X = 0; X < 4; X++) { sum += it->value; it = it->next; }   // 1 + 4 + 2 + 1
    last = it->value;                                               // chain[2]
    while (1);
}
// EXPECT sum = 8
// EXPECT last = 4
