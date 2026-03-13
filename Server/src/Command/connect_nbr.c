/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/connect_nbr.c
** File description:
** connect_nbr
*/

#include "../Include/command.h"

void connect_nbr_command(game_t *game, entity_t *entity, command_t *cmd)
{
    if (!args_command_checker(*cmd))
        return send_ko(entity->client_fd);
    dprintf(entity->client_fd, "%d\n", sp_l_t(entity->team_name, game));
}
