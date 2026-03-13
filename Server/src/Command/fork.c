/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/fork.c
** File description:
** fork cmd handling
*/

#include "../Include/gui_commands.h"

void fork_command(game_t *game, entity_t *entity, command_t *cmd)
{
    entity_t *new_entity = init_entity(game->players.total_players_nb,
        entity->team_name, entity->position);

    if (!args_command_checker(*cmd)) {
        free(new_entity->team_name);
        free(new_entity);
        return send_ko(entity->client_fd);
    }
    ++game->players.total_players_nb;
    add_entity_w_node(&game->players.eggs, new_entity);
    modify_elem_from_tile(
    &game->map.tiles[entity->position.y][entity->position.x], EGG, 1);
    handle_bct(game, get_gui_fd(game), entity->position.x, entity->position.y);
    handle_enw(game, get_gui_fd(game), new_entity);
    dprintf(entity->client_fd, "ok\n");
}
