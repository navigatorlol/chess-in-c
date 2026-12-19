#ifndef GAME_H
#define GAME_H

#include <stdbool.h>


typedef struct game_var {
    char *pattern;
} VARS;

VARS define_game_vars(bool start);

typedef struct pl{
    char plane[8][8];
} PLANE;

PLANE pl(char *s);

#endif
