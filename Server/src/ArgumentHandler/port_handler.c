/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/ArgumentHandler/port_handler.c
** File description:
** portHandler
*/

#include "../Include/my.h"

bool is_port_valid(char *str)
{
    int port = atoi(str);

    if (port < MIN_PORT || port > MAX_PORT)
        return false;
    return true;
}

void check_port(flags_t *flags, int *i, char **av, int ac)
{
    if (ac <= (*i))
        (*i) = ac - 1;
    if (strcmp(av[(*i)], "-p") == 0 && flags->port == -1) {
        if ((*i) + 1 < ac && is_port_valid(av[(*i) + 1])) {
            flags->port = atoi(av[(*i) + 1]);
        }
        (*i) += 2;
        if ((*i) > ac - 1)
            (*i) = ac - 1;
    }
}
