/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Game_loop/incantations.c
** File description:
** handle ongoing incantations
*/

#include "../Include/my.h"

/**
 * TODO: verify if tile still has required players and resources
 * this will be triggered by the incantation command
 * it currently acts as a placeholder that immediately completes
 * any incantation after 300 ticks
 */
static bool can_incantation_complete(entity_t *entity, map_t *map)
{
    (void)entity;
    (void)map;
    return true;
}

static void complete_incantation(entity_t *entity)
{
    printf("[INCANTATION] Entity %ld leveled up to %ld\n",
        entity->entity_id,
        entity->incantation_level + 1);
    entity->incantation_level++;
}

static void resolve_incantation(entity_t *entity, map_t *map)
{
    if (can_incantation_complete(entity, map)) {
        complete_incantation(entity);
    } else {
        printf("[INCANTATION] Failed for entity %ld\n",
            entity->entity_id);
    }
    entity->incantation_level = 0;
}

void handle_incantations(game_t *game, size_t tick)
{
    entity_t *entity = game->players.entities;
    bool ready;

    while (entity) {
        ready = entity->incantation_level > 0 &&
            entity->last_tick_time + 300 <= (long)tick;
        if (ready)
            resolve_incantation(entity, &game->map);
        entity = entity->next;
    }
}
