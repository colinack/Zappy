/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Initiate/init_ressources.c
** File description:
** init_tiles
*/

#include "../Include/my.h"

ressources_t basic_rate(void)
{
    ressources_t ressources = {0};

    ressources.food = 0.5;
    ressources.stones.linemate = 0.3;
    ressources.stones.deraumere = 0.15;
    ressources.stones.sibur = 0.1;
    ressources.stones.mendiane = 0.1;
    ressources.stones.phiras = 0.08;
    ressources.stones.thystame = 0.05;
    return ressources;
}

stones_t empty_stones(void)
{
    stones_t stones = {0};

    stones.linemate = 0;
    stones.deraumere = 0;
    stones.sibur = 0;
    stones.mendiane = 0;
    stones.phiras = 0;
    stones.thystame = 0;
    return stones;
}

ressources_t init_total_ressources(ressources_t rate, int total_tiles)
{
    ressources_t ressources = {0};

    ressources.food = rate.food * total_tiles;
    ressources.stones.linemate = rate.stones.linemate * total_tiles;
    ressources.stones.deraumere = rate.stones.deraumere * total_tiles;
    ressources.stones.sibur = rate.stones.sibur * total_tiles;
    ressources.stones.mendiane = rate.stones.mendiane * total_tiles;
    ressources.stones.phiras = rate.stones.phiras * total_tiles;
    ressources.stones.thystame = rate.stones.thystame * total_tiles;
    return ressources;
}
