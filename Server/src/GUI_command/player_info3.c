/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/GUI_commands/player_info.c
** File description:
** handles GUI players info command
*/

#include "../Include/my.h"

void handle_pdi(game_t *game, int fd, size_t id)
{
    (void)game;
    dprintf(fd, "pdi #%ld\n", id);
}
