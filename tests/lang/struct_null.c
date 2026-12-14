// Copyright (C) 2026 JCV
// SPDX-License-Identifier: GPL-3.0-or-later
// NULL pointers to structures
#include "vcs.h"
unsigned char X, Y;
struct node { unsigned char value; struct node *next; };
struct node nodes[4];
const struct node rom_list[2] = { {7, &rom_list[1]}, {8, NULL} };
struct node *head, *it, *found;
const struct node *rit;
unsigned char sum, count, nf, isnull, rsum;

struct node *find(unsigned char v)
{
    struct node *n;
    for (n = head; n; n = n->next) {
        if (n->value == v) return n;
    }
    return NULL;
}

void main()
{
    // list: 3 -> 1 -> 2 -> NULL (nodes[0] unused)
    nodes[3].value = 30; nodes[3].next = &nodes[1];
    nodes[1].value = 10; nodes[1].next = &nodes[2];
    nodes[2].value = 20; nodes[2].next = NULL;
    head = &nodes[3];
    sum = 0; count = 0;
    for (it = head; it != NULL; it = it->next) { sum += it->value; count++; }
    found = find(20);
    nf = found->value;                       // 20
    isnull = (find(99) == NULL);             // 1
    if (!find(5)) isnull += 2;               // 3
    rsum = 0;
    rit = &rom_list[0];
    while (rit) { rsum += rit->value; rit = rit->next; }   // 7 + 8
    while (1);
}
// EXPECT sum = 60
// EXPECT count = 3
// EXPECT nf = 20
// EXPECT isnull = 3
// EXPECT rsum = 15
