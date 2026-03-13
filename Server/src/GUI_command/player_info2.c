/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/GUI_commands/player_info.c
** File description:
** handles GUI players info command
*/

#include "../Include/my.h"

/**
 * TODO: pass real broadcast instead of hello world
 * so we need to complete broadcast.c
 */
void handle_pbc(game_t *game, int fd, size_t id, const char *msg)
{
    (void)game;
    dprintf(fd, "pbc #%ld %s\n", id, msg);
}

void handle_pic(game_t *game, int fd, size_t id)
{
    entity_t *e = game->players.entities;

    while (e) {
        if (e->entity_id == id) {
            dprintf(fd, "pic %d %d %ld #%ld\n",
                e->position.x,
                e->position.y,
                e->incantation_level,
                e->entity_id);
            return;
        }
        e = e->next;
    }
}

void handle_pie(game_t *game, int fd, pos_t pos, int result)
{
    (void)game;
    dprintf(fd, "pie %d %d %d\n", pos.x, pos.y, result);
}

void handle_pdr(game_t *game, int fd, int resource, size_t id)
{
    (void)game;
    dprintf(fd, "pdr #%ld %d\n", id, resource);
}
