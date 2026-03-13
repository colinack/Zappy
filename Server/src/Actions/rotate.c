/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Actions/rotate.c
** File description:
** move
*/

#include "../Include/my.h"

void turn_right(entity_t *entity)
{
    entity->orientation++;
    entity->orientation %= 4;
}

void turn_left(entity_t *entity)
{
    entity->orientation--;
    if (entity->orientation < 0)
        entity->orientation += 4;
}
