// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef OBJECTS_H
#define OBJECTS_H
typedef struct { unsigned char x, y; } obj_t;
extern obj_t hero;
void move(obj_t *o, unsigned char dx);
obj_t *spare();
#endif
