/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Initiate/map_fill.c
** File description:
** map_fill
*/

#include "../Include/my.h"

void fill_ressources_on_map(map_t *map)
{
    place_ressource(map, get_food);
    place_ressource(map, get_deraumere);
    place_ressource(map, get_linemate);
    place_ressource(map, get_mendiane);
    place_ressource(map, get_phiras);
    place_ressource(map, get_sibur);
    place_ressource(map, get_thystame);
}

void place_ressource(map_t *map,
    double *(*get_ressource)(ressources_t *))
{
    int y = 0;
    int x = 0;
    double *ressources = NULL;
    double *total = get_ressource(&map->total_ressources);

    for (double *actual = get_ressource(&map->actual_ressources);
        (*actual) < (*total); (*actual)++) {
        y = rand() % map->height;
        x = rand() % map->width;
        ressources = get_ressource(&map->tiles[y][x].ressources);
        (*ressources)++;
    }
}
