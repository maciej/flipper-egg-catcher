#include "game.h"
#include <assert.h>
#include <stdio.h>

static void settings(void) {
    Game g;
    game_init(&g, 42, false);
    game_input(&g, Ok, true, 0);
    game_tick(&g, 150);
    assert(!g.eggs[0].age);
    game_input(&g, Ok, false, 199);
    assert(!g.menu && !g.holding);
    game_input(&g, Ok, true, 300);
    game_tick(&g, 500);
    game_input(&g, Ok, false, 510);
    assert(g.menu && !g.draft);
    game_input(&g, Down, true, 600);
    assert(g.draft && !g.manual);
    game_input(&g, Ok, true, 700);
    assert(!g.menu && g.manual);
    game_input(&g, Up, true, 800);
    game_input(&g, Right, true, 900);
    assert(g.right && g.high);
    game_input(&g, Down, true, 1000);
    assert(g.right && !g.high);
    game_input(&g, Back, true, 1100);
    assert(g.quit);
}

static void priority(void) {
    Game g = {.eggs = {{true, true, Travel - 1}, {true, false, 30}}, .count = 2,
              .countdown = 10};
    game_input(&g, Right, true, 0);
    game_input(&g, Down, true, 0);
    assert(g.high && game_tick(&g, 40) == Catch);
    assert(!g.high && g.score == 1 && g.streak == 1);
    g.manual = true;
    game_input(&g, Up, true, 80);
    g.eggs[0].age = Travel - 1;
    assert(game_tick(&g, 120) == Hatch);
    assert(!g.streak && g.score == 1);
}

static void play(bool manual) {
    Game g;
    game_init(&g, 1, manual);
    for(unsigned t = 0; t < 100000; t++) {
        assert(g.count && g.count <= Capacity);
        Egg e = g.eggs[0];
        game_input(&g, e.right ? Right : Left, true, t * TickMs);
        if(manual) game_input(&g, e.high ? Up : Down, true, t * TickMs);
        assert(game_tick(&g, t * TickMs) != Hatch);
    }
    assert(g.streak > 4000);
}

int main(void) {
    settings();
    priority();
    play(false);
    play(true);
    puts("All checks passed");
}
