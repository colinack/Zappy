/*
** EPITECH PROJECT, 2025
** Server/src/Client/check_client_command.c
** File description:
** Process the client input
*/

#include "../Include/command.h"

const command_t commands[NUMBER_OF_COMMANDS] = {
    {"Forward", 7, 0, {}},
    {"Right", 7, 0, {}},
    {"Left", 7, 0, {}},
    {"Look", 7, 0, {}},
    {"Inventory", 1, 0, {}},
    {"Broadcast", 7, 1, {}},
    {"Connect_nbr", 0, 0, {}},
    {"Fork", 42, 0, {}},
    {"Eject", 7, 0, {}},
    {"Take", 7, 1, {}},
    {"Set", 7, 1, {}},
    {"Incantation", 300, 0, {}},
    {"Fake_incantation", 300, 0, {}}
};

/**
 *
 * Takes a command index (for list commands) and fill the struct
 * accordingly to the command index
 *
 */
void fill_command_struct(int command_index, char *command,
    command_t *command_infos)
{
    command_infos->name = commands[command_index].name;
    command_infos->ticks = commands[command_index].ticks;
    command_infos->nb_args = commands[command_index].nb_args;
    command_infos->params = parse_command_arguments(command);
}

static int g_i_o_b(const char *cmd)
{
    int res = 0;

    for (; cmd[res]; ++res) {
        if (cmd[res] == '\n' || cmd[res] == ' ')
            break;
    }
    return res;
}

/**
 *
 * Checks if command in param exist and return its index in command list
 *
 */
int command_exist(const char *cmd)
{
    int size = g_i_o_b(cmd);
    char true_cmd[size + 1];

    strncpy(true_cmd, cmd, size);
    true_cmd[size] = '\0';
    for (int i = 0; i < NUMBER_OF_COMMANDS; ++i) {
        if (strcmp(true_cmd, commands[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

/**
 *
 * Checks for spaces left
 *
 */
bool efc(entity_t *entity)
{
    int i = 0;

    for (scheduled_command_t *cmd = entity->command_queue;
        cmd != NULL; cmd = cmd->next) {
        ++i;
    }
    if (i >= 10)
        return true;
    return false;
}

/**
 *
 * Checks for which command to call depending on message
 *
 */
bool check_for_a_command(game_t *game, client_t *client, char *command)
{
    entity_t *ent = get_entity_by_fd(game, client->fd);
    command_t *command_infos = xmalloc(sizeof(command_t) * 1);
    size_t delay;

    if (try_gui_command(game, client, command) || !ent || efc(ent)) {
        printf("[TEST-CMD] no entity for fd %d\n", client->fd);
        free(command_infos);
        return false;
    }
    if (command_exist(command) != -1) {
        fill_command_struct(command_exist(command), command, command_infos);
        delay = ticks_from_delay(command_infos->ticks /
            game->system.freq, game->system.freq);
        enqueue_command(game, ent, command_infos, delay);
        return true;
    } else {
        printf("[DEBUG] Unknown command %s\n", command);
        send_ko(client->fd);
    }
    return false;
}
