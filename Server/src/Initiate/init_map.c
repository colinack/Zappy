/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Initiate/init_map.c
** File description:
** init_map
*/

#include "../Include/my.h"

static void fill_players_on_map(map_t *map, entity_t *entity)
{
    entity_t *ent;

    for (ent = entity; ent != NULL; ent = ent->next) {
        ++map->tiles[ent->position.y][ent->position.x].eggs_on;
    }
}

map_t init_map(flags_t flags, entity_t *entity)
{
    map_t map = {0};

    map.height = flags.height;
    map.width = flags.width;
    map.total_tiles_nb = map.height * map.width;
    map.rate = basic_rate();
    map.actual_ressources = empty_ressources();
    map.total_ressources = init_total_ressources(map.rate, map.total_tiles_nb);
    map.tiles = generate_tiles(map.width, map.height);
    fill_ressources_on_map(&map);
    fill_players_on_map(&map, entity);
    return map;
}
