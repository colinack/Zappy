/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Initiate/init_position_list.c
** File description:
** init_player
*/

#include "../Include/my.h"

pos_t *init_positions_list(int height, int width)
{
    int tiles_nb = height * width;
    pos_t *positions = xmalloc(sizeof(pos_t) * tiles_nb);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            positions[x + (y * width)] = (pos_t){y, x};
        }
    }
    return positions;
}

void shuffle_positions_list(pos_t *positions, int tiles_nb)
{
    int random_index = 0;
    pos_t tmp = {0};

    for (int last_index = tiles_nb - 1; last_index > 0; last_index--) {
        random_index = rand() % (last_index + 1);
        tmp = positions[last_index];
        positions[last_index] = positions[random_index];
        positions[random_index] = tmp;
    }
}
