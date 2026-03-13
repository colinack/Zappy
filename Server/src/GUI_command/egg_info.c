/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/GUI_commands/egg_info.c
** File description:
** handles egg related GUI commands
*/

#include "../Include/my.h"

void handle_enw(game_t *game, int fd, entity_t *egg)
{
    (void)game;
    if (!egg)
        return;
    dprintf(fd, "enw #%ld #%d %d %d\n",
        egg->entity_id,
        egg->client_fd,
        egg->position.x,
        egg->position.y
    );
}

void handle_ebo(game_t *game, int fd, size_t egg_id)
{
    (void)game;
    dprintf(fd, "ebo #%ld\n", egg_id);
}

void handle_edi(game_t *game, int fd, size_t egg_id)
{
    (void)game;
    dprintf(fd, "edi #%ld\n", egg_id);
}
