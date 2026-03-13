/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Game_loop/starve.c
** File description:
** handle starvation logic for all player entities
*/

#include "../Include/my.h"

void handle_starvation(game_t *game)
{
    entity_t *ent;

    for (ent = game->players.entities; ent != NULL; ent = ent->next) {
        if (ent->time_units == 0) {
            printf("[STARVE] Entity #%zu has starved.\n", ent->entity_id);
            kill_entity(ent->entity_id, game);
        }
    }
}
