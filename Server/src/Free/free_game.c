/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Free/free_game.c
** File description:
** freeFlags
*/

#include "../Include/my.h"

/**
 * free chaque ligne de la map de tiles
 * et l'array de tiles
 */
void free_map(map_t *map)
{
    if (!map || !map->tiles)
        return;
    for (size_t y = 0; y < map->height; y++) {
        if (map->tiles[y]) {
            free(map->tiles[y]);
        }
    }
    free(map->tiles);
    map->tiles = NULL;
}

/**
 * free de toutes les entitées et de leurs team names
 * et free l'array de team names
 */
void free_players(players_t *players)
{
    entity_t *next = NULL;
    size_t i;

    for (entity_t *tmp = players->entities; tmp != NULL; tmp = next) {
        next = tmp->next;
        free(tmp->team_name);
        free(tmp);
    }
    if (players->team_names) {
        for (i = 0; players->team_names[i] != NULL; i++) {
            free(players->team_names[i]);
        }
        free(players->team_names);
        players->team_names = NULL;
    }
}

/**
 * free toute la mémoire dynamiquement
 * allouée dans la structure game_t
 * en incluant la map et les joueurs
 */
void free_game(game_t *game)
{
    free_map(&game->map);
    free_players(&game->players);
}
