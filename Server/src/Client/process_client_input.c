/*
** EPITECH PROJECT, 2025
** Server/src/Client/process_client_input.c
** File description:
** Process the client input
*/

#include "../Include/command.h"

void process_client_input(game_t *game, int index)
{
    client_t *client = &game->socket.clients[index];
    char *newline = NULL;
    char *command = NULL;

    if (client->fd == -1)
        return;
    newline = strchr(client->read_buffer, '\n');
    if (!newline)
        return;
    *newline = '\0';
    command = client->read_buffer;
    if (!client->identified) {
        identify_client(game, index);
        shift_client_buffer(client, newline);
        return;
    }
    printf("[DEBUG] Client [%d] issued command: '%s'\n", client->fd, command);
    check_for_a_command(game, client, command);
    shift_client_buffer(client, newline);
}
