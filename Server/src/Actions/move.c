/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Actions/move.c
** File description:
** move
*/

#include "../Include/my.h"

void forward(entity_t *entity)
{
    switch (entity->orientation) {
        case UP:
            entity->position.y--;
            break;
        case RIGHT:
            entity->position.x++;
            break;
        case LEFT:
            entity->position.x--;
            break;
        case DOWN:
            entity->position.y++;
            break;
    }
}
