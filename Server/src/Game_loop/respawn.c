/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Game_loop/respawn.c
** File description:
** handle egg hatching (respawn)
*/

#include "../Include/my.h"

/**
 * TODO: this will be linked to the Fork command
 * for now it assumes dead_entities are already eggs waiting
 * to be laid and hatch
 */
static client_t *get_waiting_client_for_team(game_t *game, const char *team)
{
    size_t i;
    client_t *c;

    for (i = 0; i < game->socket.client_nb; i++) {
        c = &game->socket.clients[i];
        if (c->identified && !get_entity_by_fd(game, c->fd)
            && c->team_name && strcmp(c->team_name, team) == 0)
            return c;
    }
    return NULL;
}

static void hatch_egg(game_t *game, entity_t *egg, client_t *client,
    entity_t *prev)
{
    printf("[RESPAWN] Hatching egg for team %s\n", egg->team_name);
    egg->client_fd = client->fd;
    game->players.alive_players_nb++;
    game->players.dead_players_nb--;
    client->identified = true;
    if (prev)
        prev->next = egg->next;
    else
        game->players.dead_entities = egg->next;
    egg->next = game->players.entities;
    game->players.entities = egg;
}

static bool try_hatch_egg(game_t *game, entity_t *egg, entity_t *prev,
    size_t tick)
{
    client_t *client;

    if (egg->incantation_level == 0 && egg->last_tick_time <= (long)tick) {
        client = get_waiting_client_for_team(game, egg->team_name);
        if (client) {
            hatch_egg(game, egg, client, prev);
            return true;
        }
    }
    return false;
}

void handle_respawn(game_t *game, size_t tick)
{
    entity_t *prev = NULL;
    entity_t *egg = game->players.dead_entities;

    while (egg) {
        if (try_hatch_egg(game, egg, prev, tick))
            return;
        prev = egg;
        egg = egg->next;
    }
}
