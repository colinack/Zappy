/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Tick/update_tick_queues.c
** File description:
** tick handling
*/

#include "../Include/command.h"

static void decrement_entity_command_ticks(entity_t *entity)
{
    scheduled_command_t *cmd = entity->command_queue;

    if (!cmd)
        return;
    if (cmd->remaining_ticks > 0) {
        cmd->remaining_ticks--;
        printf("[CMD TICK] Entity %zu: '%s' -> %zu ticks remaining\n",
            entity->entity_id, cmd->cmd_info->name, cmd->remaining_ticks);
    }
}

void update_tick_queues(game_t *game)
{
    entity_t *ent;

    if (!game)
        return;
    for (ent = game->players.entities; ent != NULL; ent = ent->next) {
        decrement_entity_command_ticks(ent);
    }
}
