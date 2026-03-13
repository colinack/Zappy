/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/right.c
** File description:
** go right cmd
*/

#include "../Include/gui_commands.h"

void command_right(game_t *game, entity_t *entity, command_t *cmd)
{
    if (!args_command_checker(*cmd))
        return send_ko(entity->client_fd);
    entity->orientation++;
    entity->orientation %= 4;
    handle_ppo(game, get_gui_fd(game), entity->entity_id);
    dprintf(entity->client_fd, "ok\n");
}
