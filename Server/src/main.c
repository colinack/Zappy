/*
** EPITECH PROJECT, 2025
** Server/src/main.c
** File description:
** main
*/

#include "Include/my.h"
#include <signal.h>

static bool running;

/**
 * gestion du controle + c
 * pour éviter les reachable leaks
 */
void handle_sigint(int sig)
{
    (void)sig;
    running = false;
}

int main(int ac, char **av)
{
    flags_t flags = argument_handler(ac, av);
    game_t game = init_game(flags);

    running = true;
    signal(SIGINT, handle_sigint);
    if (start_server(&game, &running) == 84) {
        free_game(&game);
        free_flags(&flags);
        return 84;
    }
    free_flags(&flags);
    free_game(&game);
    return 0;
}
