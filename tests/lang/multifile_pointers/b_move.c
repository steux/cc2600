// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
#include "vcs.h"
#include "objects.h"
static obj_t reserve;                   // private to this file, in the same pool
static unsigned char init;
void move(obj_t *o, unsigned char dx) { o->x += dx; }
obj_t *spare()
{
    if (!init) { reserve.x = 20; init = 1; }
    return &reserve;
}
