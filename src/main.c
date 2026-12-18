#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "terminal.h"
#include "game.h"
#include "render.h"

#define TICK_MS 16
#define DROP_MS 500

static long timespec_diff_ms(struct timespec *a, struct timespec *b){
    long sec_diff = a->tv_sec - b->tv_sec;
    long nsec_diff = a->tv_nsec - b->tv_nsec;

    return sec_diff * 1000 + nsec_diff / 1000000;
}
static void handle_key(game_t *g,int key) {
    if (key == 'a') {
        game_try_move(g, -1, 0, 0);
    }
    else if (key == 'd') {
        game_try_move(g, 1, 0, 0);
    }
    else if (key == 'w') {
        game_try_move(g, 0, 0, 1);
    }
    else if (key == 's') {
        game_try_move(g, 0, 1, 0);
    }
    else if (key == ' ') {
        game_hard_drop(g);
    }
    else if (key == 'c') {
        game_hold(g);
    }
}

int main(void)
{
    game_t g;
    struct timespec now, last_tick;
    int running = 1;

    srand((unsigned int)time(NULL));
    terminal_enable_raw_mode();
    game_init(&g);

    clock_gettime(CLOCK_MONOTONIC, &last_tick);

    printf("\x1b[?1049h");
    printf("\x1b[2J\x1b[H");
    while (running) {
        int key = terminal_read_key();

        if (key == 'q')
            running = 0;
        else if (key != -1 && !g.game_over)
            handle_key(&g, key);

        clock_gettime(CLOCK_MONOTONIC, &now);
        long drop_interval = DROP_MS - (g.score / 500) * 50;
        if (drop_interval < 100) {
            drop_interval = 100;
        }

        if (!g.game_over && timespec_diff_ms(&now, &last_tick) >= drop_interval) {
            game_tick(&g);
            last_tick = now;
        }

        render_draw(&g);

        struct timespec sleep_time = { 0, TICK_MS * 1000000L };
        nanosleep(&sleep_time, NULL);
    }
    printf("\x1b[?1049l");
    terminal_disable_raw_mode();
    save_record(&g);
    return 0;
}