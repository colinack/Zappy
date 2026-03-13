/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/left.c
** File description:
** go left cmd
*/

#include "../Include/gui_commands.h"

void command_left(game_t *game, entity_t *entity, command_t *cmd)
{
    if (!args_command_checker(*cmd))
        return send_ko(entity->client_fd);
    entity->orientation--;
    if ((int) entity->orientation < 0) {
        entity->orientation += 4;
    }
    printf("looking at %d\n", entity->orientation);
    handle_ppo(game, get_gui_fd(game), entity->entity_id);
    dprintf(entity->client_fd, "ok\n");
}
