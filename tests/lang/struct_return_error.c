// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
#include "vcs.h"
unsigned char X, Y;
struct pos { unsigned char x, y; };
struct size { unsigned char w, h; };
struct size s;
struct pos make() { return s; }
void main() { while (1); }
// EXPECT_ERROR make must return a structure of type pos
