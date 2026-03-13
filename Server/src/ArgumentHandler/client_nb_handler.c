/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/ArgumentHandler/client_nb_handler.c
** File description:
** clientNbHandler
*/

#include "../Include/my.h"

void client_nb_handler(flags_t *flags, int *i, char **av, int ac)
{
    if (ac <= (*i))
        (*i) = ac - 1;
    if (strcmp(av[*i], "-c") == 0) {
        if ((*i) + 1 < ac && is_positive(av[(*i) + 1])) {
            flags->clientNb = atoi(av[(*i) + 1]);
        }
        (*i) += 2;
        if ((*i) > ac - 1)
            (*i) = ac - 1;
    }
}
