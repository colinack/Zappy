/*
** EPITECH PROJECT, 2025
** Server/src/Client/client_identification_protocol.c
** File description:
** Identification of clients between GRAPHIC and Team
*/

#include "../Include/gui_commands.h"

static void send_all_graphic_infos(game_t *game, int fd)
{
    handle_msz(game, fd);
    handle_sgt(game, fd);
    handle_mct(game, fd);
    handle_tna(game, fd);
    for (entity_t *e = game->players.entities; e != NULL; e = e->next) {
        handle_pnw(game, fd, e);
        handle_pin(game, fd, e->entity_id);
        handle_plv(game, fd, e->entity_id);
    }
    for (entity_t *e = game->players.eggs; e != NULL; e = e->next) {
        handle_enw(game, fd, e);
    }
}

bool already_graphic_client(game_t *game)
{
    for (int i = 0; i < MAX_CLIENTS; ++i) {
        if (game->socket.clients[i].is_graphic) {
            return true;
        }
    }
    return false;
}

static bool try_identify_as_graphic(game_t *game, client_t *client)
{
    if (strcmp(client->read_buffer, "GRAPHIC") != 0)
        return false;
    if (already_graphic_client(game)) {
        send_ko(client->fd);
        return true;
    }
    client->is_graphic = true;
    client->identified = true;
    send_all_graphic_infos(game, client->fd);
    printf("Client %d identified as GRAPHIC\n", client->fd);
    return true;
}

// get_space_left_for_team
int sp_l_t(char *team_name, game_t *game)
{
    int total = 0;

    for (entity_t *ent = game->players.eggs; ent != NULL; ent = ent->next) {
        if (ent->client_fd == -1 && strcmp(ent->team_name, team_name) == 0) {
            ++total;
        }
    }
    return total;
}

static bool try_identify_as_team(game_t *game, int index)
{
    client_t *client = &game->socket.clients[index];
    char *cmd = client->read_buffer;

    if (!game->players.team_names)
        return false;
    for (int i = 0; game->players.team_names[i]; i++) {
        if (strcmp(cmd, game->players.team_names[i]) == 0 &&
            sp_l_t(game->players.team_names[i], game) > 0) {
            client->team_name = strdup(cmd);
            dprintf(client->fd, "%d\n%ld %ld\n",
                sp_l_t(game->players.team_names[i], game) - 1, game->map.width,
                game->map.height);
            printf("Client %d joined team \"%s\"\n", client->fd,
                client->team_name);
            return true;
        }
    }
    return false;
}

static entity_t *get_entity_by_team_and_slot(players_t *players,
    const char *team_name)
{
    for (entity_t *ent = players->eggs; ent != NULL; ent = ent->next) {
        if (ent->client_fd == -1 && strcmp(ent->team_name, team_name) == 0) {
            return ent;
        }
    }
    return NULL;
}

void send_server_client_connection(game_t *game, entity_t *egg)
{
    if (!already_graphic_client(game))
        return;
    handle_pnw(game, get_gui_fd(game), egg);
    handle_pin(game, get_gui_fd(game), egg->entity_id);
    handle_ebo(game, get_gui_fd(game), egg->entity_id);
}

static void update_tiles(game_t *game, entity_t *egg)
{
    modify_elem_from_tile(&game->map.tiles[egg->position.y][egg->position.x],
        EGG, -1);
    modify_elem_from_tile(&game->map.tiles[egg->position.y][egg->position.x],
        PLAYER, 1);
    send_server_client_connection(game, egg);
}

/**
 * printf("[IDENTIFY] Client %d linked to Entity #%zu (team: %s)\n",
 * client->fd, ent->entity_id, ent->team_name);
 */
void identify_client(game_t *game, int index)
{
    client_t *client = &game->socket.clients[index];
    entity_t *egg;

    if (try_identify_as_graphic(game, client))
        return;
    if (try_identify_as_team(game, index)) {
        egg = get_entity_by_team_and_slot(&game->players,
            client->team_name);
        if (egg != NULL) {
            egg->client_fd = client->fd;
            client->identified = true;
            remove_egg_to_entity(game, egg->entity_id);
            update_tiles(game, egg);
        } else {
            send_ko(client->fd);
        }
        return;
    }
    send_ko(client->fd);
}
