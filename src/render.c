#include <stdio.h>
#include "render.h"
#include "piece.h"
#include "field.h"

void render_draw(game_t *g) {
    int grid[FIELD_HEIGHT][FIELD_WIDTH];
    for (int i=0; i < FIELD_HEIGHT; i++) {
        for (int j=0; j < FIELD_WIDTH; j++) {
            grid[i][j] = g->cells[i][j];
        }
    }
    piece_t ghost = g->current;
    while (!field_check_collision(g, &ghost)){
        ghost.y++;
    }
    ghost.y--;
    for (int px = 0; px < PIECE_SIZE; px++) {
        for (int py = 0; py < PIECE_SIZE; py++) {
            if (piece_get_cell(ghost.type, ghost.rotation, px, py)) {
                int x = ghost.x + px;
                int y = ghost.y + py;

                if (x >= 0 && x < FIELD_WIDTH && y >= 0 && y < FIELD_HEIGHT){
                    grid[y][x] = -1;
                }
            }
        }
    }
    for (int px = 0; px < PIECE_SIZE; px++) {
        for (int py = 0; py < PIECE_SIZE; py++) {
            if (piece_get_cell(g->current.type, g->current.rotation, px, py)) {
                int x = g->current.x + px;
                int y = g->current.y + py;

                if (x >= 0 && x < FIELD_WIDTH && y >= 0 && y < FIELD_HEIGHT){
                    grid[y][x] = g->current.type + 1;
                }
            }
        }
    }
    printf("\x1b[H");
    printf("\x1b[H\x1b[J");
    printf("Score: %ld\r\n", g->score);
    printf("Record: %ld\r\n", g->record);
    printf("Next:       Hold:\r\n");
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            if (piece_get_cell(g->next_type, 0, j, i)) {
                printf("[]");
            }
            else {
                printf("  ");
            }
        }
        for (int j = 0; j < PIECE_SIZE; j++) {
            if (g->hold_type != -1 && piece_get_cell(g->hold_type, 0, j, i)) {
                printf("[]");
            }
            else {
                printf("  ");
            }
        }


        printf("\r\n");
    }
    printf("+");
    for (int i = 0; i < FIELD_WIDTH; i++){
        printf("--");
    }
    printf("+\r\n");

    for (int i = 0; i < FIELD_HEIGHT; i++){
        printf("|");

        for (int j = 0; j < FIELD_WIDTH; j++){
            if (grid[i][j] == 0){
                printf("  ");
            }
            else if (grid[i][j] == -1) {
                printf("..");
            }
            else{
                printf("[]");
            }
        }

        printf("|\r\n");
    }

    printf("+");
    for (int i = 0; i < FIELD_WIDTH; i++){
        printf("--");
    }
    printf("+\r\n");
    if (g->game_over)
        printf("GAME OVER\r\n");

    printf("a/d - move, w - rotate, s - soft drop, space - hard drop, q - quit\r\n");

    fflush(stdout);
}
