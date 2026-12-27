#ifndef LEGAL_H
#define LEGAL_H

#include "game.h"

typedef struct legal_mv_patt{
    bool pattern[8][8];
} LEGAL_PATTERN;

LEGAL_PATTERN define_legal_pattern(void);

extern const int directionOffset[8];

void legal_bishop(VARS *g, LEGAL_PATTERN *p);
void reset_legal_pattern(LEGAL_PATTERN *p);

#endif
