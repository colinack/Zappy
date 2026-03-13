/*
** EPITECH PROJECT, 2025
** Server/src/Game_loop/game_loop.c
** File description:
** Process the client input
*/

#include "../Include/game_loop.h"
#include "../Include/gui_commands.h"

void place_ressource2(game_t *game, map_t *map,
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
        handle_bct(game, get_gui_fd(game), x, y);
    }
}

void fill_ressources_on_map2(game_t *game, map_t *map)
{
    place_ressource2(game, map, get_food);
    place_ressource2(game, map, get_deraumere);
    place_ressource2(game, map, get_linemate);
    place_ressource2(game, map, get_mendiane);
    place_ressource2(game, map, get_phiras);
    place_ressource2(game, map, get_sibur);
    place_ressource2(game, map, get_thystame);
}

// TODO: Broadcast "seg" to GRAPHIC clients
void game_loop_tick(game_t *game)
{
    for (int i = 0; i < MAX_CLIENTS; ++i) {
        if (game->socket.clients[i].identified) {
            process_client_input(game, i);
        }
    }
    handle_starvation(game);
    update_entity_ticks(game);
    update_tick_queues(game);
    execute_ready_commands(game);
    game->system.tick_count++;
    game->system.refill_count++;
    if (game->system.refill_count >= 20) {
        fill_ressources_on_map2(game, &game->map);
        game->system.refill_count = 0;
    }
    if (check_victory(game))
        exit(0);
}
