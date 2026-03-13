/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/incantation.c
** File description:
** level up cmd
*/

#include "../Include/gui_commands.h"

const incantation_condition_t inc_stats[NB_OF_INCANTATION] = {
    {1, 1, 1, 0, 0, 0, 0, 0},
    {2, 2, 1, 1, 1, 0, 0, 0},
    {3, 2, 2, 0, 1, 0, 2, 0},
    {4, 4, 1, 1, 2, 0, 1, 0},
    {5, 4, 1, 2, 1, 3, 0, 0},
    {6, 6, 1, 2, 3, 0, 1, 0},
    {7, 6, 2, 2, 2, 2, 2, 1}
};

static double get_nb_level_n_entity2(const game_t *game, size_t needed_level,
    pos_t position)
{
    double res = 0;
    entity_t *ent;

    if (!game)
        return -1;
    for (ent = game->players.entities; ent != NULL; ent = ent->next) {
        if (ent->incantation_level >= needed_level &&
            ent->position.x == position.x && ent->position.y == position.y) {
            ++res;
        }
    }
    return res;
}

static double get_nb_level_n_entity(const game_t *game, size_t needed_level,
    pos_t position)
{
    double res = 0;
    entity_t *ent;

    if (!game)
        return -1;
    for (ent = game->players.entities; ent != NULL; ent = ent->next) {
        if (ent->incantation_level == needed_level &&
            ent->position.x == position.x && ent->position.y == position.y) {
            ++res;
        }
    }
    return res;
}

bool check_incantations_conditions(const game_t *game,
    const entity_t *entity)
{
    tile_t tile = game->map.tiles[entity->position.y][entity->position.x];
    stones_t stn = tile.ressources.stones;
    incantation_condition_t stats = inc_stats[entity->incantation_level - 1];

    if (entity->incantation_level >= 8)
        return false;
    if (stn.linemate < stats.linemate || stn.deraumere < stats.deraumere ||
        stn.sibur < stats.sibur || stn.mendiane < stats.mendiane ||
        stn.phiras < stats.phiras || stn.thystame < stats.thystame) {
        printf("[DEBUG] Incatation missing stones\n");
        return false;
    }
    if (get_nb_level_n_entity(game,
        entity->incantation_level, entity->position) < stats.players) {
        printf("[DEBUG] Incatation missing level %zu players\n",
            entity->incantation_level);
        return false;
    }
    return true;
}

static bool check_incantations_conditions2(const game_t *game,
    const entity_t *entity)
{
    tile_t tile = game->map.tiles[entity->position.y][entity->position.x];
    stones_t stn = tile.ressources.stones;
    incantation_condition_t stats = inc_stats[entity->incantation_level - 1];

    if (entity->incantation_level >= 8)
        return false;
    if (stn.linemate < stats.linemate || stn.deraumere < stats.deraumere ||
        stn.sibur < stats.sibur || stn.mendiane < stats.mendiane ||
        stn.phiras < stats.phiras || stn.thystame < stats.thystame) {
        printf("[DEBUG] Incatation missing stones\n");
        return false;
    }
    if (get_nb_level_n_entity2(game,
        entity->incantation_level, entity->position) < stats.players) {
        printf("[DEBUG] Incatation missing level %zu players\n",
            entity->incantation_level);
        return false;
    }
    return true;
}

static double max_double(double x, double y)
{
    if (x > y)
        return x;
    return y;
}

static void remove_stones(tile_t *tile, size_t incantation_level)
{
    stones_t *stn = &tile->ressources.stones;
    incantation_condition_t stats = inc_stats[incantation_level - 1];

    stn->linemate = max_double(stn->linemate - stats.linemate, 0);
    stn->deraumere = max_double(stn->deraumere - stats.deraumere, 0);
    stn->sibur = max_double(stn->sibur - stats.sibur, 0);
    stn->mendiane = max_double(stn->mendiane - stats.mendiane, 0);
    stn->phiras = max_double(stn->phiras - stats.phiras, 0);
    stn->thystame = max_double(stn->thystame - stats.thystame, 0);
}

void fake_incantation_command(game_t *game, entity_t *entity, command_t *cmd)
{
    (void)game;
    if (!args_command_checker(*cmd))
        return send_ko(entity->client_fd);
    entity->incantation_level += 1;
    entity->vision_distance += 1;
    handle_plv(game, get_gui_fd(game), entity->entity_id);
    dprintf(entity->client_fd, "Current level: %zu\n",
        entity->incantation_level);
    return;
}

void incantation_command(game_t *game, entity_t *entity, command_t *cmd)
{
    if (!args_command_checker(*cmd))
        return send_ko(entity->client_fd);
    if (check_incantations_conditions2(game, entity)) {
        entity->incantation_level += 1;
        entity->vision_distance += 1;
        remove_stones(&game->map.tiles[entity->position.y][entity->position.x],
            entity->incantation_level - 1);
        handle_bct(game, get_gui_fd(game),
            entity->position.x, entity->position.y);
        handle_plv(game, get_gui_fd(game), entity->entity_id);
        handle_pie(game, get_gui_fd(game),
            (pos_t) {entity->position.y, entity->position.x}, 1);
        dprintf(entity->client_fd, "Current level: %zu\n",
            entity->incantation_level);
        return;
    }
    send_ko(entity->client_fd);
    return;
}
