#ifndef OBJECTS_H
#define OBJECTS_H
typedef struct { unsigned char x, y; } pos_t;
extern pos_t hero;
void move_hero(unsigned char dx);
#endif
