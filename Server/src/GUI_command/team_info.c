/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/GUI_commands/team_info.c
** File description:
** handles GUI team infos command
*/

#include "../Include/my.h"

void handle_tna(game_t *game, int fd)
{
    size_t i;

    for (i = 0; i < arrlen(game->players.team_names); i++) {
        if (game->players.team_names[i])
            dprintf(fd, "tna %s\n", game->players.team_names[i]);
    }
}
