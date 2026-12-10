#include "vcs.h"
#include "objects.h"
void move_hero(unsigned char dx)
{
    hero.x = hero.x + dx;
    hero.y++;
}
