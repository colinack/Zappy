/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Ressources_getters/ressources_getters_rare.c
** File description:
** ressources_getter
*/

#include "../Include/my.h"

double *get_mendiane(ressources_t *ressources)
{
    return &ressources->stones.mendiane;
}

double *get_phiras(ressources_t *ressources)
{
    return &ressources->stones.phiras;
}

double *get_sibur(ressources_t *ressources)
{
    return &ressources->stones.sibur;
}

double *get_thystame(ressources_t *ressources)
{
    return &ressources->stones.thystame;
}
