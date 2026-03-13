/*
** EPITECH PROJECT, 2025
** Server/src/server.c
** File description:
** Server basic implementation with poll()
*/

#include "Include/command.h"
#include "Include/game_loop.h"

/**
 * fonction pour gérer le polling
 *
 *  | if (game->socket._fds[i].revents & POLLIN)
 *  |
 *  |--> check si le fd à index i est prêt à lire
 *       (un client qui send de la data
 *        ou qui veut se connecter)
 *
 *  | if (game->socket._fds[i].fd == game->socket.socketfd)
 *  |
 *  |--> check si le socket est le socket serveur
 *       (si c'est le cas c'est qu'un client essaie
 *        de se connecter au serveur)
 *
 *  | else
 *  |
 *  |--> si c'est pas le cas c'est que le client
 *       envoie juste un input
 */
static void handle_poll_event(game_t *game, size_t i)
{
    if (game->socket._fds[i].revents & POLLIN) {
        if (game->socket._fds[i].fd == game->socket.socketfd) {
            accept_new_client(game);
        } else {
            handle_client_input(game, i);
            process_client_input(game, i);
        }
    }
}

/**
 * simple fonction pour enregistrer
 * un nouveau client dans pollfd[]
 */
static void register_new_client_fd(socket_t *socket, int client_fd, int index)
{
    socket->_fds[index].fd = client_fd;
    socket->clients[index].fd = client_fd;
    socket->_fds[index].events = POLLIN;
    if ((size_t)(index + 1) > socket->client_nb)
        socket->client_nb = index + 1;
}

/**
 * fonction pour démarrer le serveur
 *
 * checks basique d'erreurs au démarrage
 *
 *  | for (clients = 0; clients < MAX_CLIENTS; clients++)
 *  |
 *  |--> poll() les clients tant qu'on atteint pas la limite
 *       définie dans "Server/src/Include/macros.h"
 *       initialise tout les fd à -1 (inactifs)
 *
 * le socket serveur est placé dans le premier slot
 * de pollfd[]
 */
int start_server(game_t *game, bool *running)
{
    int clients;

    if (socket_create(&game->socket) == 84 || socket_bind(&game->socket,
        game->socket.port) == 84 || socket_listen(&game->socket) == 84)
        return 84;
    for (clients = 0; clients < MAX_CLIENTS; clients++) {
        game->socket._fds[clients].fd = -1;
        game->socket._fds[clients].events = POLLIN;
        game->socket.clients[clients].fd = -1;
        game->socket.clients[clients].read_buffer = NULL;
        game->socket.clients[clients].buffer_len = 0;
        game->socket.clients[clients].buffer_size = 0;
        game->socket.clients[clients].is_graphic = false;
        game->socket.clients[clients].team_name = NULL;
    }
    game->socket._fds[0].fd = game->socket.socketfd;
    game->socket._fds[0].events = POLLIN;
    game->socket.client_nb = 1;
    server_loop(game, running);
    return 0;
}

/**
 * itération de fd_index dans pollfd()
 *
 * handle_poll_event traite les
 * évènements disponibles
 */
void server_loop(game_t *game, bool *running)
{
    size_t fd_index;
    long last_tick = current_time_in_ms();
    long tick_ms = tick_duration_ms(game->system.freq);
    long now;

    while (*running) {
        if (poll(game->socket._fds, game->socket.client_nb, 10) < 0) {
            perror("Poll");
            break;
        }
        now = current_time_in_ms();
        if (now - last_tick >= tick_ms) {
            game_loop_tick(game);
            last_tick = now;
        }
        for (fd_index = 0; fd_index < game->socket.client_nb; fd_index++)
            handle_poll_event(game, fd_index);
    }
}

/**
 * fonction pour accepter un nouveau client
 *
 *  | for (clients = 1; clients < MAX_CLIENTS; clients++)
 *  |
 *  |--> ce processus se fait en vérifiant si
 *       il reste des places dans pollfd[]
 *       (dépendant de la macro MAX_CLIENTS)
 *
 * envoie "WELCOME\n" si il y a un slot de disponible
 */
void accept_new_client(game_t *game)
{
    int clients;
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    int client_fd = accept(game->socket.socketfd,
        (struct sockaddr*)&client_addr, &addr_len);

    if (client_fd < 0) {
        perror("Accept");
        return;
    }
    for (clients = 1; clients < MAX_CLIENTS; clients++) {
        if (game->socket._fds[clients].fd == -1) {
            register_new_client_fd(&game->socket, client_fd, clients);
            dprintf(client_fd, "WELCOME\n");
            return;
        }
    }
    send_ko(client_fd);
    close(client_fd);
}
