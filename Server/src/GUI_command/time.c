/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/GUI_commands/time.c
** File description:
** handles time-related GUI commands
*/

#include "../Include/gui_commands.h"

void handle_sgt(game_t *game, int fd)
{
    dprintf(fd, "sgt %d\n", game->system.freq);
}

void handle_sst(game_t *game, int fd, int new_freq)
{
    if (new_freq <= 0)
        return handle_sbp(game, fd);
    game->system.freq = new_freq;
    dprintf(fd, "sgt %d\n", new_freq);
}
