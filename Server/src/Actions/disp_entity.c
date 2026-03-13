/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Actions/disp_entity.c
** File description:
** disp_entity
*/

#include "../Include/my.h"

void disp_entitys_stone(stones_t stone)
{
    printf("\033[1;34mStones:\033[0m\n");
    printf("\t\033[32mLinemate:\033[0m %f\n", stone.linemate);
    printf("\t\033[32mDeraumere:\033[0m %f\n", stone.deraumere);
    printf("\t\033[32mSibur:\033[0m %f\n", stone.sibur);
    printf("\t\033[32mMendiane:\033[0m %f\n", stone.mendiane);
    printf("\t\033[32mPhiras:\033[0m %f\n", stone.phiras);
    printf("\t\033[32mThystame:\033[0m %f\n", stone.thystame);
}

void disp_entity(entity_t **entity)
{
    for (entity_t *tmp = *entity; tmp != NULL; tmp = tmp->next) {
        printf("\033[1;33mId:\033[0m %ld\n", tmp->entity_id);
        printf("\033[1;36mTeam name:\033[0m %s\n", tmp->team_name);
        printf("\033[1;35mPosition:\033[0m x=%d, y=%d\n", tmp->position.x,
        tmp->position.y);
        printf("\033[1;31mOrientation:\033[0m %d\n", tmp->orientation);
        printf("\033[1;32mIncantation level:\033[0m %ld\n",
        tmp->incantation_level);
        printf("\033[1;34mVision distance:\033[0m %d\n",
        tmp->vision_distance);
        printf("\033[1;37mTime units:\033[0m %ld\n", tmp->time_units);
        disp_entitys_stone(tmp->stones);
        printf("\n");
    }
}
