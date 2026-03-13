/*
** EPITECH PROJECT, 2025
** Server/src/Client/handle_client_input.c
** File description:
** File exclusively made to handle clean client input dynamically.
** This file is a helper of Server/src/server.c
*/

#include "../Include/my.h"

/**
 * fonction static pour message
 * de déconnexion
 */
static void disconnect_ping(client_t *client)
{
    if (client->fd == -1)
        return;
    if (client->is_graphic) {
        printf("GRAPHIC Client '%d' has disconnected.\n", client->fd);
    } else if (client->team_name) {
        printf("Client [%d] from team \"%s\" disconnected.\n",
            client->fd, client->team_name);
    } else {
        printf("/!\\ Unidentified client ? %d ? has disconnected /!\\",
            client->fd);
    }
}

/**
 * fonction helper à handle_client_input
 * pour proprement déconnecter un client
 */
void disconnect_client(game_t *game, int index)
{
    client_t *client = &game->socket.clients[index];

    disconnect_ping(client);
    close(client->fd);
    game->socket._fds[index].fd = -1;
    client->fd = -1;
    free(client->read_buffer);
    free(client->team_name);
    client->read_buffer = NULL;
    client->team_name = NULL;
    client->buffer_len = 0;
    client->buffer_size = 0;
    client->identified = false;
    client->is_graphic = false;
}

/**
 * réalloc du buffer
 */
static bool append_to_client_buffer(client_t *client, const char *data,
    ssize_t bytes)
{
    size_t new_len = client->buffer_len + bytes;
    char *new_buf;

    if (new_len + 1 > client->buffer_size) {
        client->buffer_size = new_len + 1;
        new_buf = realloc(client->read_buffer, client->buffer_size);
        if (!new_buf)
            return false;
        client->read_buffer = new_buf;
    }
    memcpy(client->read_buffer + client->buffer_len, data, bytes);
    client->buffer_len = new_len;
    client->read_buffer[new_len] = '\0';
    return true;
}

/**
 * changement du buffer client
 * util à l'identification dans
 * Server/src/Client/process_client_input.c
 * seul Allah sait
 */
void shift_client_buffer(client_t *client, char *newline)
{
    size_t remaining = client->buffer_len -
    (newline - client->read_buffer + 1);

    printf("here read buffer is --%s--\n", client->read_buffer);
    memmove(client->read_buffer, newline + 1, remaining);
    printf("here read buffer is -%s-\n", client->read_buffer);
    client->buffer_len = remaining;
    client->read_buffer[remaining] = '\0';
}

/**
 * TODO:
 *
 * protocole d'identification des clients
 *
 * (différence entre le client unique GRAPHIC et les clients
 * Team1, Team2...)
 *
 * update TODO: (03/06 11h09)
 *
 * ça se fait dans Server/src/Client/client_identification_server.c
 * handle_client_input n'appelera pas le protocole elle même
 * shift_client_buffer sera un util appelé dans
 * client_identification_protocole.c
 *
 * à exécuter avant shift_client_buffer(client, newline);
 * voir TODO 2 du figma
 */
bool handle_client_input(game_t *game, int index)
{
    client_t *client = &game->socket.clients[index];
    char temp[512];
    ssize_t bytes = xread(client->fd, temp, sizeof(temp) - 1);

    if (bytes <= 0) {
        disconnect_client(game, index);
        return false;
    }
    temp[bytes] = '\0';
    if (!append_to_client_buffer(client, temp, bytes))
        return false;
    printf("Cli [%d] raw buffer: \"%s\"\n", client->fd, client->read_buffer);
    printf("new buffer is now --%s--\n", client->read_buffer);
    return (strchr(client->read_buffer, '\n') != NULL);
}
