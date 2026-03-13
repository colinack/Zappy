/*
** EPITECH PROJECT, 2025
** Server/src/Client/check_client_command.c
** File description:
** Process the client input
*/

#include "../Include/gui_commands.h"

const command_t gui_cmds[GUI_COMMANDS] = {
    {"msz", 0, 0, {}},
    {"bct", 0, 2, {}},
    {"mct", 0, 0, {}},
    {"tna", 0, 0, {}},
    {"ppo", 0, 1, {}},
    {"plv", 0, 1, {}},
    {"pin", 0, 1, {}},
    {"sgt", 0, 0, {}},
    {"sst", 0, 1, {}}
};

int get_gui_fd(game_t *game)
{
    for (int i = 0; i < MAX_CLIENTS; ++i) {
        if (game->socket.clients[i].is_graphic) {
            return game->socket.clients[i].fd;
        }
    }
    return -1;
}

static void look_for_command3(int cmd, game_t *game, client_t *client,
    command_t *cmdi)
{
    switch (cmd) {
    case PIN:
        if (!args_command_checker(*cmdi) || atoi(cmdi->params[0]) < 0)
            return handle_sbp(game, client->fd);
        handle_pin(game, client->fd, (size_t)atoi(cmdi->params[0]));
        break;
    case SGT:
        if (!args_command_checker(*cmdi))
            return handle_sbp(game, client->fd);
        handle_sgt(game, client->fd);
        break;
    case SST:
        if (!args_command_checker(*cmdi))
            return handle_sbp(game, client->fd);
        handle_sst(game, client->fd, atoi(cmdi->params[0]));
        break;
    default:
        printf("[DEBUG] Command unknown for GRAPHIC\n");
        handle_suc(game, client->fd);
    }
}

static void look_for_command2(int cmd, game_t *game, client_t *client,
    command_t *cmdi)
{
    switch (cmd) {
    case TNA:
        if (!args_command_checker(*cmdi))
            return handle_sbp(game, client->fd);
        handle_tna(game, client->fd);
        break;
    case PPO:
        if (!args_command_checker(*cmdi) || atoi(cmdi->params[0]) < 0)
            return handle_sbp(game, client->fd);
        handle_ppo(game, client->fd, (size_t)atoi(cmdi->params[0]));
        break;
    case PLV:
        if (!args_command_checker(*cmdi) || atoi(cmdi->params[0]) < 0)
            return handle_sbp(game, client->fd);
        handle_plv(game, client->fd, (size_t)atoi(cmdi->params[0]));
        break;
    default:
        look_for_command3(cmd, game, client, cmdi);
    }
}

void look_for_command(int cmd, game_t *game, client_t *client, command_t *cmdi)
{
    switch (cmd) {
    case MSZ:
        if (!args_command_checker(*cmdi))
            return handle_sbp(game, client->fd);
        handle_msz(game, client->fd);
        break;
    case BCT:
        if (!args_command_checker(*cmdi))
            return handle_sbp(game, client->fd);
        handle_bct(game, client->fd, atoi(cmdi->params[0]),
            atoi(cmdi->params[1]));
        break;
    case MCT:
        if (!args_command_checker(*cmdi))
            return handle_sbp(game, client->fd);
        handle_mct(game, client->fd);
        break;
    default:
        look_for_command2(cmd, game, client, cmdi);
    }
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
static int gui_command_exist(const char *cmd)
{
    int size = g_i_o_b(cmd);
    char true_cmd[size + 1];

    strncpy(true_cmd, cmd, size);
    true_cmd[size] = '\0';
    for (int i = 0; i < GUI_COMMANDS; ++i) {
        if (strcmp(true_cmd, gui_cmds[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

void fill_gui_struct(int command_index, char *command,
    command_t *command_infos)
{
    command_infos->name = gui_cmds[command_index].name;
    command_infos->ticks = gui_cmds[command_index].ticks;
    command_infos->nb_args = gui_cmds[command_index].nb_args;
    command_infos->params = parse_command_arguments(command);
}

bool try_gui_command(game_t *game, client_t *client, char *command)
{
    command_t *command_infos = xmalloc(sizeof(command_t) * 1);

    if (client->is_graphic) {
        fill_command_struct(gui_command_exist(command), command,
            command_infos);
        look_for_command(gui_command_exist(command), game, client,
            command_infos);
        free_cmd_infos(command_infos);
        return true;
    }
    return false;
}
