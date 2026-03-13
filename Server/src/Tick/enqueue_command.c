/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Tick/enqueue_command.c
** File description:
** tick handling
*/

#include "../Include/gui_commands.h"

static bool is_valid_entity_and_command(game_t *game, entity_t *entity,
    command_t *command_infos)
{
    if (entity == NULL || command_infos == NULL)
        return false;
    if (!args_command_checker(*command_infos)) {
        send_ko(entity->client_fd);
        return false;
    }
    if (strcmp(command_infos->name, "Incantation") == 0) {
        if (!check_incantations_conditions(game, entity)) {
            send_ko(entity->client_fd);
            return false;
        }
        dprintf(entity->client_fd, "Elevation underway\n");
    }
    return true;
}

scheduled_command_t *allocate_new_command(void)
{
    return xmalloc(sizeof(scheduled_command_t) * 1);
}

static void start_incantation_on_tile(game_t *game, entity_t *entity)
{
    int x = entity->position.x;
    int y = entity->position.y;
    entity_t *ent = NULL;

    if (!game)
        return;
    for (ent = game->players.entities; ent != NULL; ent = ent->next) {
        if (ent == entity)
            continue;
        if (ent->position.x == x && ent->position.y == y)
            pop_and_add_incantation(ent, game);
    }
}

static void append_to_command_queue(game_t *game, entity_t *entity,
    scheduled_command_t *new_cmd)
{
    scheduled_command_t *tmp;

    if (strcmp(new_cmd->cmd_info->name, "Incantation") == 0) {
        start_incantation_on_tile(game, entity);
        handle_pic(game, get_gui_fd(game), entity->entity_id);
    } else if (strcmp(new_cmd->cmd_info->name, "Fork") == 0)
        handle_pfk(game, get_gui_fd(game), entity->entity_id);
    if (!entity->command_queue) {
        entity->command_queue = new_cmd;
    } else {
        tmp = entity->command_queue;
        while (tmp->next)
            tmp = tmp->next;
        tmp->next = new_cmd;
    }
}

void append_to_start_of_command_queue(entity_t *entity,
    scheduled_command_t *new_cmd)
{
    scheduled_command_t *tmp;

    if (!entity->command_queue) {
        entity->command_queue = new_cmd;
    } else {
        tmp = entity->command_queue;
        new_cmd->next = tmp->next;
        entity->command_queue = new_cmd;
        free_cmd_infos(tmp->cmd_info);
        free(tmp);
    }
    dprintf(entity->client_fd, "Elevation underway\n");
}

void enqueue_command(game_t *game, entity_t *entity,
    command_t *command_infos, size_t ticks)
{
    scheduled_command_t *new_cmd;
    long now;

    if (!is_valid_entity_and_command(game, entity, command_infos))
        return;
    new_cmd = allocate_new_command();
    if (!new_cmd)
        return;
    new_cmd->cmd_info = command_infos;
    if (!new_cmd->cmd_info) {
        free(new_cmd);
        return;
    }
    new_cmd->remaining_ticks = ticks;
    new_cmd->next = NULL;
    append_to_command_queue(game, entity, new_cmd);
    now = current_time_in_ms();
    printf("[DEBUG] %ldms: Entity %zu -> '%s' scheduled for %zu ticks\n",
        now, entity->entity_id, command_infos->name, ticks);
}
