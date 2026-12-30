#ifndef DATASTRUCTS_H
#define DATASTRUCTS_H

#include <stdbool.h>

typedef struct game_var {
    char pattern[8][8];
    int in_hand_x;
    int in_hand_y;
    bool turn;
    bool col_in_hand;
} VARS;

VARS define_game_vars(bool start);

typedef struct legal_mv_patt{
    bool pattern[8][8];
} LEGAL_PATTERN;

LEGAL_PATTERN define_legal_pattern(void);

#endif
