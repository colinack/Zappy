/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Utils/get_entity_by_fd.c
** File description:
** id fd
*/

#include "../Include/my.h"

const elements_t elements[NUMBER_OF_ELEMENTS] = {
    {"player", 0},
    {"food", 1},
    {"linemate", 2},
    {"deraumere", 3},
    {"sibur", 4},
    {"mendiane", 5},
    {"phiras", 6},
    {"thystame", 7},
    {"egg", 8}
};

/**
 * look at the list of elements from the list above and
 * returns the id of the element found or -1 if given
 * element doesnt exist
 */
int get_element_from_string(char *elem)
{
    for (int i = 0; i < NUMBER_OF_ELEMENTS; ++i) {
        if (strcmp(elem, elements[i].name) == 0)
            return elements[i].id;
    }
    return -1;
}

/**
 * returns the pointer to the element of the tile
 */
static double *get_entity_pointer_from_id(tile_t *tile, element_t id)
{
    switch (id) {
    case PLAYER:
        return &tile->players_on;
    case EGG:
        return &tile->eggs_on;
    }
    return NULL;
}

/**
 * returns the pointer to the element of the tile
 */
static double *get_element_pointer_from_id(tile_t *tile, element_t id)
{
    switch (id) {
    case FOOD:
        return &tile->ressources.food;
    case LINEMATE:
        return &tile->ressources.stones.linemate;
    case DERAUMERE:
        return &tile->ressources.stones.deraumere;
    case SIBUR:
        return &tile->ressources.stones.sibur;
    case MENDIANE:
        return &tile->ressources.stones.mendiane;
    case PHIRAS:
        return &tile->ressources.stones.phiras;
    case THYSTAME:
        return &tile->ressources.stones.thystame;
    default:
        return get_entity_pointer_from_id(tile, id);
    }
    return NULL;
}

/**
 * returns true if the adder has been applied to the tile false
 * if not, takes as parameter the tile to modify the element
 * to modify on this tiles as well as the added value to it
 */
bool modify_elem_from_tile(tile_t *tile, element_t id, int adder)
{
    double *elem = get_element_pointer_from_id(tile, id);

    if (!elem)
        return false;
    *elem += adder;
    if (*elem < 0) {
        *elem = 0;
        return false;
    }
    return true;
}
