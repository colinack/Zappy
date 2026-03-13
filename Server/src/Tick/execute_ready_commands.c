/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Tick/execute_ready_commands.c
** File description:
** tick handling
*/

#include "../Include/command.h"

static void execute_command3(entity_t *entity, int command_index,
    game_t *game, command_t *cmd)
{
    switch (command_index) {
    case 10:
        set_command(game, entity, cmd);
        break;
    case 11:
        incantation_command(game, entity, cmd);
        break;
    case 12:
        fake_incantation_command(game, entity, cmd);
        break;
    default:
        printf("[DEBUG] Command Unknown, "
            "sending ko to client n°%d\n", entity->client_fd);
        send_ko(entity->client_fd);
        break;
    }
}

static void execute_command2(entity_t *entity, int command_index,
    game_t *game, command_t *cmd)
{
    switch (command_index) {
    case 4:
        command_inventory(entity, cmd);
        break;
    case 5:
        broadcast_command(game, entity, cmd);
        break;
    case 6:
        connect_nbr_command(game, entity, cmd);
        break;
    case 7:
        fork_command(game, entity, cmd);
        break;
    case 9:
        take_command(game, entity, cmd);
        break;
    default:
        execute_command3(entity, command_index, game, cmd);
        break;
    }
}

static void execute_command(entity_t *entity, command_t *cmd,
    game_t *game)
{
    int command_index = command_exist(cmd->name);

    printf("[DEBUG] Executing command for entity %zu: %s\n",
        entity->entity_id, cmd->name);
    switch (command_index) {
    case 0:
        command_forward(game, entity, cmd, &game->map);
        break;
    case 1:
        command_right(game, entity, cmd);
        break;
    case 2:
        command_left(game, entity, cmd);
        break;
    case 3:
        look_around_command(entity, &game->map, cmd);
        break;
    default:
        execute_command2(entity, command_index, game, cmd);
    }
}

void free_cmd_infos(command_t *cmd)
{
    for (int i = 0; cmd->params[i]; ++i) {
        free(cmd->params[i]);
    }
    free(cmd->params);
    free(cmd);
}

static void pop_and_execute_command(entity_t *entity, game_t *game)
{
    scheduled_command_t *cmd;

    if (!entity || !entity->command_queue)
        return;
    cmd = entity->command_queue;
    if (cmd->remaining_ticks > 0)
        return;
    execute_command(entity, cmd->cmd_info, game);
    entity->command_queue = cmd->next;
    free_cmd_infos(cmd->cmd_info);
    free(cmd);
}

void pop_and_add_incantation(entity_t *entity, game_t *game)
{
    scheduled_command_t *new_cmd;
    command_t *command_infos = xmalloc(sizeof(command_t) * 1);

    fill_command_struct(command_exist("Fake_incantation"),
        "Fake_incantation", command_infos);
    new_cmd = allocate_new_command();
    if (!new_cmd)
        return;
    new_cmd->cmd_info = command_infos;
    if (!new_cmd->cmd_info) {
        free(new_cmd);
        return;
    }
    new_cmd->remaining_ticks = ticks_from_delay(command_infos->ticks /
            game->system.freq, game->system.freq);
    new_cmd->next = NULL;
    append_to_start_of_command_queue(entity, new_cmd);
}

void execute_ready_commands(game_t *game)
{
    entity_t *ent;

    if (!game)
        return;
    for (ent = game->players.entities; ent != NULL; ent = ent->next) {
        pop_and_execute_command(ent, game);
    }
}
