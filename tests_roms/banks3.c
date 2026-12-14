// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
#include "vcs.h"
unsigned char c;
bank3 void f() { c++; }
void main() { while(1) {
f();
*COLUBK = c; } }
