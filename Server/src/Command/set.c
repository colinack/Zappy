/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/set.c
** File description:
** set cmd
*/

#include "../Include/gui_commands.h"

static void change_elem_pos(game_t *game, entity_t *entity, int elem)
{
    if (!modify_elem_from_inv(entity, elem, -1)) {
        send_ko(entity->client_fd);
        return;
    }
    if (modify_elem_from_tile(
        &game->map.tiles[entity->position.y][entity->position.x], elem, 1)) {
        handle_bct(game, get_gui_fd(game),
            entity->position.x, entity->position.y);
        handle_pin(game, get_gui_fd(game), entity->entity_id);
        handle_pgt(game, get_gui_fd(game), entity->entity_id, elem - 1);
        dprintf(entity->client_fd, "ok\n");
        return;
    }
    send_ko(entity->client_fd);
}

void set_command(game_t *game, entity_t *entity, command_t *cmd)
{
    int elem;

    if (!args_command_checker(*cmd))
        return send_ko(entity->client_fd);
    elem = get_element_from_string(cmd->params[0]);
    if (elem <= (int) PLAYER) {
        return send_ko(entity->client_fd);
    }
    change_elem_pos(game, entity, elem);
}
