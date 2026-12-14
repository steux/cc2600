// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef OBJECTS_H
#define OBJECTS_H
typedef struct { unsigned char x, y; } pos_t;
extern pos_t hero;
void move_hero(unsigned char dx);
#endif
