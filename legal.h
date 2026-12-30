#ifndef LEGAL_H
#define LEGAL_H

#include "datastructs.h"

extern const int directionOffset[8];

void legal_bishop(VARS* g, LEGAL_PATTERN* p);
void legal_rook(VARS* g, LEGAL_PATTERN* p);
void reset_legal_pattern(LEGAL_PATTERN *p);
void legal_for_piece(VARS* g, LEGAL_PATTERN* p);

#endif
