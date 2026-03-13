/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/take.c
** File description:
** take cmd
*/

#include "../Include/gui_commands.h"

static void change_elem_pos(game_t *game, entity_t *entity, int elem)
{
    bool modifier = modify_elem_from_tile(
        &game->map.tiles[entity->position.y][entity->position.x], elem, -1);

    if (!modifier) {
        printf("modifier error\n");
        return send_ko(entity->client_fd);
    }
    if (modify_elem_from_inv(entity, elem, 1)) {
        handle_bct(game, get_gui_fd(game),
            entity->position.x, entity->position.y);
        handle_pin(game, get_gui_fd(game), entity->entity_id);
        handle_pgt(game, get_gui_fd(game), entity->entity_id, elem - 1);
        dprintf(entity->client_fd, "ok\n");
        return;
    }
    send_ko(entity->client_fd);
}

void take_command(game_t *game, entity_t *entity, command_t *cmd)
{
    int elem;

    if (!args_command_checker(*cmd))
        return;
    elem = get_element_from_string(cmd->params[0]);
    if (elem <= (int) PLAYER) {
        printf("elem too samll\n");
        return send_ko(entity->client_fd);
    }
    change_elem_pos(game, entity, elem);
}
