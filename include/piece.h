#ifndef PIECE_H
#define PIECE_H

#include "tetris.h"

void piece_spawn(piece_t *p, int type);
int piece_get_cell(int type, int rotation, int px, int py);
#endif