/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/forward.c
** File description:
** move forward
*/

#include "../Include/gui_commands.h"

static void check_pos_overflow(game_t *game, entity_t *entity)
{
    if (entity->position.y <= -1) {
        entity->position.y = game->map.height;
    }
    if (entity->position.y >= (int) game->map.height) {
        entity->position.y = 0;
    }
    if (entity->position.x <= -1) {
        entity->position.x = game->map.width - 1;
    }
    if (entity->position.x >= (int) game->map.width) {
        entity->position.x = 0;
    }
}

/**
 * move the sender's entity forward
 */
static void move_entity(game_t *game, entity_t *entity)
{
    switch (entity->orientation) {
        case UP:
            entity->position.y--;
            break;
        case RIGHT:
            entity->position.x++;
            break;
        case LEFT:
            entity->position.x--;
            break;
        case DOWN:
            entity->position.y++;
            break;
    }
    check_pos_overflow(game, entity);
}

void command_forward(game_t *game, entity_t *entity, command_t *cmd,
    map_t *map)
{
    if (!args_command_checker(*cmd))
        return;
    if (!modify_elem_from_tile(
        &map->tiles[entity->position.y][entity->position.x], PLAYER, -1)) {
        return send_ko(entity->client_fd);
    }
    move_entity(game, entity);
    modify_elem_from_tile(&map->tiles[entity->position.y][entity->position.x],
        PLAYER, 1);
    handle_ppo(game, get_gui_fd(game), entity->entity_id);
    dprintf(entity->client_fd, "ok\n");
}
