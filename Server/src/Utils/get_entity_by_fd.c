/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Utils/get_entity_by_fd.c
** File description:
** id fd
*/

#include "../Include/my.h"

entity_t *get_entity_by_fd(game_t *game, int fd)
{
    entity_t *ent;

    for (ent = game->players.entities; ent != NULL; ent = ent->next) {
        if (ent->client_fd == fd)
            return ent;
    }
    return NULL;
}
