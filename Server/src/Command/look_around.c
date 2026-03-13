/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/look_around.c
** File description:
** look around cmd
*/

#include "../Include/command.h"

static void add_element_to_string(float times, const char *string, char **dest)
{
    for (int i = 0; i < times; ++i) {
        append_to_string(dest, " ");
        append_to_string(dest, string);
    }
}

static void look_one_tile(tile_t tile, char **dest)
{
    stones_t stones = tile.ressources.stones;

    add_element_to_string(tile.players_on, "player", dest);
    add_element_to_string(tile.ressources.food, "food", dest);
    add_element_to_string(stones.linemate, "linemate", dest);
    add_element_to_string(stones.deraumere, "deraumere", dest);
    add_element_to_string(stones.sibur, "sibur", dest);
    add_element_to_string(stones.mendiane, "mendiane", dest);
    add_element_to_string(stones.phiras, "phiras", dest);
    add_element_to_string(stones.thystame, "thystame", dest);
}

static int wrap(int coord, int size)
{
    return ((coord % size) + size) % size;
}

void look_around_left(entity_t *entity, tile_t **tiles, size_t mx, size_t my)
{
    char *dest = NULL;
    int curr_x = entity->position.x;
    int curr_y = entity->position.y;
    int y;
    int x;

    append_to_string(&dest, "[");
    for (x = 0; x >= (-entity->vision_distance); x--) {
        for (y = -x; y >= x; y--) {
            look_one_tile(tiles[wrap(curr_y + y, my)][wrap(curr_x + x, mx)],
                &dest);
            append_to_string(&dest, ",");
        }
    }
    dest[strlen(dest) - 1] = ' ';
    append_to_string(&dest, "]\n");
    dprintf(entity->client_fd, "%s", dest);
    free(dest);
}

void look_around_right(entity_t *entity, tile_t **tiles, size_t mx, size_t my)
{
    char *dest = NULL;
    int curr_x = entity->position.x;
    int curr_y = entity->position.y;
    int y;
    int x;

    append_to_string(&dest, "[");
    for (x = 0; x <= entity->vision_distance; x++) {
        for (y = -x; y <= x; y++) {
            look_one_tile(tiles[wrap(curr_y + y, my)][wrap(curr_x + x, mx)],
                &dest);
            append_to_string(&dest, ",");
        }
    }
    dest[strlen(dest) - 1] = ' ';
    append_to_string(&dest, "]\n");
    dprintf(entity->client_fd, "%s", dest);
    free(dest);
}

void look_around_up(entity_t *entity, tile_t **tiles, size_t mx, size_t my)
{
    char *dest = NULL;
    int curr_x = entity->position.x;
    int curr_y = entity->position.y;
    int y;
    int x;

    append_to_string(&dest, "[");
    for (y = 0; y >= (-entity->vision_distance); y--) {
        for (x = y; x <= (-y); x++) {
            look_one_tile(tiles[wrap(curr_y + y, my)][wrap(curr_x + x, mx)],
                &dest);
            append_to_string(&dest, ",");
        }
    }
    dest[strlen(dest) - 1] = ' ';
    append_to_string(&dest, "]\n");
    dprintf(entity->client_fd, "%s", dest);
    free(dest);
}

void look_around_down(entity_t *entity, tile_t **tiles, size_t mx, size_t my)
{
    char *dest = NULL;
    int curr_x = entity->position.x;
    int curr_y = entity->position.y;
    int y;
    int x;

    append_to_string(&dest, "[");
    for (y = 0; y <= entity->vision_distance; y++) {
        for (x = y; x >= (-y); x--) {
            look_one_tile(tiles[wrap(curr_y + y, my)][wrap(curr_x + x, mx)],
                    &dest);
            append_to_string(&dest, ",");
        }
    }
    dest[strlen(dest) - 1] = ' ';
    append_to_string(&dest, "]\n");
    dprintf(entity->client_fd, "%s", dest);
    free(dest);
}

void look_around_command(entity_t *entity, map_t *map, command_t *cmd)
{
    if (!args_command_checker(*cmd))
        return send_ko(entity->client_fd);
    switch (entity->orientation) {
    case UP:
        look_around_up(entity, map->tiles, map->width, map->height);
        break;
    case RIGHT:
        look_around_right(entity, map->tiles, map->width, map->height);
        break;
    case DOWN:
        look_around_down(entity, map->tiles, map->width, map->height);
        break;
    case LEFT:
        look_around_left(entity, map->tiles, map->width, map->height);
        break;
    }
}
