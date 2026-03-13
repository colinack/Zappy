/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Utils/get_entity_by_fd.c
** File description:
** id fd
*/

#include "../Include/my.h"

ssize_t xread(int fd, void *buf, size_t count)
{
    ssize_t r;

    do {
        r = read(fd, buf, count);
    } while (r == -1 && errno == EINTR);
    if (r == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    return r;
}

void *xmalloc(size_t size)
{
    void *p = malloc(size);

    if (!p) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}
