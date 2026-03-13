/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Socket/socket_create.c
** File description:
** socketCreate
*/

#include "../Include/my.h"

int socket_create(socket_t *sock)
{
    sock->socketfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock->socketfd < 0) {
        perror("Socket");
        return 84;
    }
    return 0;
}

int socket_bind(socket_t *sock, int port)
{
    struct sockaddr_in address;

    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;
    sock->binding = bind(sock->socketfd,
    (struct sockaddr*)&address, sizeof(struct sockaddr));
    if (sock->binding < 0) {
        perror("Binding");
        return 84;
    }
    return 0;
}

int socket_listen(socket_t *sock)
{
    sock->listening = listen(sock->socketfd, QUEUE_LENGTH);
    if (sock->listening < 0) {
        perror("Listen");
        return 84;
    }
    return 0;
}

int socket_polling(socket_t *sock)
{
    sock->polling = poll(sock->_fds, sock->client_nb, -1);
    if (sock->polling < 0) {
        perror("Poll");
        return 84;
    }
    return 0;
}
