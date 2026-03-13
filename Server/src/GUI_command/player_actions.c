/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/GUI_commands/player_actions.c
** File description:
** handles GUI players actions command
*/

#include "../Include/my.h"

void handle_pfk(game_t *game, int fd, size_t id)
{
    (void)game;
    dprintf(fd, "pfk #%ld\n", id);
}

void handle_pgt(game_t *game, int fd, size_t id, int resource)
{
    (void)game;
    dprintf(fd, "pgt #%ld %d\n", id, resource);
}
