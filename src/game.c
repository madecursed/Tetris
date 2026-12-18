//
// Created by Богдан on 10.12.2026.
//

#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "field.h"
#include "piece.h"

static void spawn_random_piece(game_t *g){
    piece_spawn(&g->current, g->next_type);
    g->next_type = rand() % PIECE_TYPES;
}

static long load_record(void) {
    FILE *f = fopen("record.txt", "r");
    if (f == NULL) {
        return 0;
    }
    long record = 0;
    fscanf(f, "%ld", &record);
    fclose(f);
    return record;
}
void save_record(game_t *g) {
    FILE *f = fopen("record.txt", "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "%ld", g->record);
    fclose(f);
}
void game_init(game_t *g){
    g ->record = load_record();
    field_init(g);
    g -> score = 0;
    g-> game_over = 0;
    g->next_type = rand() % PIECE_TYPES;
    g->hold_type = -1;
    g->hold_used = 0;
    spawn_random_piece(g);
}
int game_try_move(game_t *g, int dx, int dy, int drotation){

    piece_t backup = g->current;

    g->current.x += dx;
    g->current.y += dy;

    g->current.rotation = (g->current.rotation + drotation + PIECE_ROTATIONS) % PIECE_ROTATIONS;


    if (field_check_collision(g, &g->current)){
        g->current = backup;
        return 0;
    }
    else {
        return 1;
    }
}

static void lock_and_spawn_next(game_t *g){
    field_lock_piece(g);
    int delete_lines = field_clear_lines(g);
    if (delete_lines > 0) {
        g -> score += delete_lines * 100;
    }
    if (g->score > g->record){
        g->record = g->score;
    }
    spawn_random_piece(g);
    if (field_check_collision(g, &g->current)) {
        g->game_over = 1;
    }
    g -> hold_used = 0;
}

void game_tick(game_t *g) {
    if (g->game_over == 1) {
        return;
    }
    if (!game_try_move(g, 0, 1, 0)) {
        lock_and_spawn_next(g);
    }
}

void game_hard_drop(game_t *g) {
    if (g->game_over == 1) {
        return;
    }
    while (game_try_move(g, 0, 1, 0)){

    }
    lock_and_spawn_next(g);
}

void game_hold(game_t *g) {
    if (g->game_over == 1 || g->hold_used == 1) {
        return;
    }
    int temp = g->current.type;
    if (g->hold_type == -1) {
        spawn_random_piece(g);
    }
    else {
        piece_spawn(&g->current, g->hold_type);
    }
    g->hold_type = temp;
    g->hold_used = 1;
    if (field_check_collision(g, &g->current)) {
        g->game_over = 1;
    }
}