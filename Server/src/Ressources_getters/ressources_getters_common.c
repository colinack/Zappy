/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Ressource_getters/ressources_getters_common.c
** File description:
** ressources_getter
*/

#include "../Include/my.h"

double *get_food(ressources_t *ressources)
{
    return &ressources->food;
}

double *get_deraumere(ressources_t *ressources)
{
    return &ressources->stones.deraumere;
}

double *get_linemate(ressources_t *ressources)
{
    return &ressources->stones.linemate;
}
