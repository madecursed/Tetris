#include "tetris.h"
#include "field.h"
#include "piece.h"

void field_init(game_t *g){
    for (int i=0; i < FIELD_HEIGHT; i++) {
        for (int j=0; j < FIELD_WIDTH; j++) {
            g->cells[i][j] = 0;
        }
    }
}
int field_check_collision(game_t *g, piece_t *p){
    for (int i=0; i < PIECE_SIZE; i++) {
        for (int j=0; j < PIECE_SIZE; j++) {
            if (!piece_get_cell(p->type, p->rotation, i, j)){
                continue;
            }
            int x = p->x + i;
            int y = p->y + j;
            if (x < 0 || x >= FIELD_WIDTH || y >= FIELD_HEIGHT){
                return 1;
            }
            if (y >= 0 && g->cells[y][x] != 0){
                return 1;
            }

        }
    }
    return 0;
}
void field_lock_piece(game_t *g) {
    piece_t *p = &g->current;
    for (int i=0; i < PIECE_SIZE; i++) {
        for (int j=0; j < PIECE_SIZE; j++) {
            if (!piece_get_cell(p->type, p->rotation, i, j)){
                continue;
            }

            int x = p->x + i;
            int y = p->y + j;
            if (x >= 0 && x < FIELD_WIDTH && y >= 0 && y < FIELD_HEIGHT) {
                g->cells[y][x] = p->type + 1;
            }
        }
    }
}

static int row_is_full(game_t *g, int row){
    for (int i=0; i < FIELD_WIDTH; i++) {
        if (g->cells[row][i] == 0) {
            return 0;
        }
    }
    return 1;
}

static void remove_row(game_t *g, int row){

    // Внешний цикл снизу вверх
    for (int i=row; i>0; i--) {
        for (int j=0; j < FIELD_WIDTH; j++) {
            g->cells[i][j] = g->cells[i-1][j];
        }
    }
    for (int i=0; i < FIELD_WIDTH; i++) {
        g->cells[0][i] = 0;
    }
}
int field_clear_lines(game_t *g){
    int count = 0;
    int row = FIELD_HEIGHT - 1;

    while (row >= 0){
        if (row_is_full(g, row)) {
            remove_row(g, row);
            count++;
        }
        else {
            row--;
        }
    }

    return count;
}