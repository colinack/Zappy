/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/GUI_commands/map_info.c
** File description:
** handles GUI map info command
*/

#include "../Include/gui_commands.h"

void handle_msz(game_t *game, int fd)
{
    dprintf(fd, "msz %lu %lu\n", game->map.width, game->map.height);
}

void handle_bct(game_t *game, int fd, int x, int y)
{
    tile_t tile;

    if (x < 0 || x >= (int)game->map.width
    || y < 0 || y >= (int)game->map.height)
        return handle_sbp(game, fd);
    tile = game->map.tiles[x][y];
    dprintf(fd, "bct %d %d %d %.0f %.0f %.0f %.0f %.0f %.0f\n", x, y,
        (int)tile.ressources.food,
        tile.ressources.stones.linemate, tile.ressources.stones.deraumere,
        tile.ressources.stones.sibur, tile.ressources.stones.mendiane,
        tile.ressources.stones.phiras, tile.ressources.stones.thystame);
}

void handle_mct(game_t *game, int fd)
{
    size_t y;
    size_t x;

    for (y = 0; y < game->map.height; y++) {
        for (x = 0; x < game->map.width; x++) {
            handle_bct(game, fd, (int)x, (int)y);
        }
    }
}
