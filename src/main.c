#include "game.h"
#include <stdlib.h>

int main(void) {

    Game *g;
    int exit_status = EXIT_SUCCESS;
    if (!game_init(&g) || !game_run(g)) {
        exit_status = EXIT_FAILURE;
    }

    game_destroy(&g);
    return exit_status;
}
