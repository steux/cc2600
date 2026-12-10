// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
#include "vcs.h"
unsigned char X, Y;
struct pos { unsigned char x, y; };
struct pos *p;
void f()
{
    struct pos local;
    p = &local;
}
void main() { while (1); }
// EXPECT_ERROR Only the address of a global structure
