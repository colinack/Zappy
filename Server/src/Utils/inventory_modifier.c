/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Utils/get_entity_by_fd.c
** File description:
** id fd
*/

#include "../Include/my.h"

static bool check_inv_count2(entity_t *entity)
{
    if (entity->stones.mendiane < 0) {
        ++entity->stones.mendiane;
        return false;
    } else if (entity->stones.phiras < 0) {
        ++entity->stones.phiras;
        return false;
    }
    if (entity->stones.thystame < 0) {
        ++entity->stones.thystame;
        return false;
    } else if (entity->stones.sibur < 0) {
        ++entity->stones.sibur;
        return false;
    }
    return true;
}

static bool check_inv_count1(entity_t *entity)
{
    if (entity->time_units < 1) {
        entity->time_units += 126;
        return false;
    }
    if (entity->stones.linemate < 0) {
        ++entity->stones.linemate;
        return false;
    } else if (entity->stones.deraumere < 0) {
        ++entity->stones.deraumere;
        return false;
    }
    return true;
}

static bool modify_elem_from_inv2(entity_t *entity, element_t id, int quantity)
{
    switch ((int) id) {
    case SIBUR:
        entity->stones.sibur += quantity;
        break;
    case MENDIANE:
        entity->stones.mendiane += quantity;
        break;
    case PHIRAS:
        entity->stones.phiras += quantity;
        break;
    case THYSTAME:
        entity->stones.thystame += quantity;
        break;
    default:
        return false;
    }
    if (!check_inv_count2(entity))
        return false;
    return true;
}

/**
 * returns true if the adder has been applied to the tile false
 * if not, takes as parameter the tile to modify the element
 * to modify on this tiles as well as the added value to it
 */
bool modify_elem_from_inv(entity_t *entity, element_t id, int quantity)
{
    switch ((int) id) {
    case FOOD:
        if ((int) entity->time_units < 126 * abs(quantity))
            return false;
        entity->time_units += 126 * quantity;
        break;
    case LINEMATE:
        entity->stones.linemate += quantity;
        break;
    case DERAUMERE:
        entity->stones.deraumere += quantity;
        break;
    default:
        return modify_elem_from_inv2(entity, id, quantity);
    }
    if (!check_inv_count1(entity))
        return false;
    return true;
}
