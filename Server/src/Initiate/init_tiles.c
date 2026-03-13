/*
** EPITECH PROJECT, 2025
** Zappy - Server/src.INitiate/init_tiles.c
** File description:
** init_tiles
*/

#include "../Include/my.h"

ressources_t empty_ressources(void)
{
    ressources_t ressources = {0};

    ressources.food = 0;
    ressources.stones = empty_stones();
    return ressources;
}

tile_t **generate_tiles(size_t width, size_t height)
{
    tile_t **tiles = xmalloc(sizeof(tile_t *) * (height + 1));

    for (size_t i = 0; i < height; i++) {
        tiles[i] = xmalloc(sizeof(tile_t) * width);
        for (size_t j = 0; j < width; j++) {
            tiles[i][j].ressources = empty_ressources();
            tiles[i][j].players_on = 0;
            tiles[i][j].eggs_on = 0;
        }
    }
    tiles[height] = NULL;
    return tiles;
}
