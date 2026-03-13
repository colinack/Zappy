/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/ArgumentHandler/dimension_handler.c
** File description:
** dimensionHandler
*/

#include "../Include/my.h"

bool is_positive(char *str)
{
    if (atoi(str) > 0)
        return true;
    return false;
}

void width_handler(flags_t *flags, int *i, char **av, int ac)
{
    if (ac <= (*i))
        (*i) = ac - 1;
    if (strcmp(av[(*i)], "-x") == 0 && flags->width == -1) {
        if ((*i) + 1 < ac && is_positive(av[(*i) + 1])) {
            flags->width = atoi(av[(*i) + 1]);
        }
        (*i) += 2;
        if ((*i) > ac - 1)
            (*i) = ac - 1;
    }
}

void height_handler(flags_t *flags, int *i, char **av, int ac)
{
    if (ac <= (*i))
        (*i) = ac - 1;
    if (strcmp(av[(*i)], "-y") == 0 && flags->height == -1) {
        if ((*i) + 1 < ac && is_positive(av[(*i) + 1])) {
            flags->height = atoi(av[(*i) + 1]);
        }
        (*i) += 2;
        if ((*i) > ac - 1)
            (*i) = ac - 1;
    }
}
