// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
#include "vcs.h"
#include "objects.h"
void move_hero(unsigned char dx)
{
    hero.x = hero.x + dx;
    hero.y++;
}
