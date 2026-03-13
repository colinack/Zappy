/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/broadcast.c
** File description:
** Command for AI comm
*/

#include "../Include/gui_commands.h"

static int toroidal_distance(int src, int dst, int size)
{
    int d1 = (dst - src + size) % size;
    int d2 = (src - dst + size) % size;

    return (d1 <= d2) ? d1 : -d2;
}

static int angle_to_direction(double angle_rad)
{
    double angle_deg = angle_rad * (180.0 / M_PI);
    int dir_map[8] = {1, 8, 7, 6, 5, 4, 3, 2};
    int index;

    if (angle_deg < 0)
        angle_deg += 360.0;
    index = (int) ((angle_deg + 22.5) / 45.0) % 8;
    return dir_map[index];
}

static int rotate_direction(int dir, int orientation)
{
    return ((dir + (2 * orientation)) + 2) % 8;
}

static int get_sound_direction(game_t *game, entity_t *receiver,
    entity_t *emitter)
{
    int dx;
    int dy;
    int base_dir;
    double angle;

    if (receiver->position.x == emitter->position.x &&
        receiver->position.y == emitter->position.y)
        return 0;
    dx = toroidal_distance(receiver->position.x, emitter->position.x,
        game->map.width);
    dy = toroidal_distance(receiver->position.y, emitter->position.y,
        game->map.height);
    dx = -dx;
    dy = -dy;
    angle = atan2((double)dy, (double)dx);
    base_dir = angle_to_direction(angle);
    if (rotate_direction(base_dir, receiver->orientation) == 0)
        return 8;
    return rotate_direction(base_dir, receiver->orientation);
}

void send_to_all_entity(game_t *game, entity_t *entity, command_t *cmd)
{
    for (entity_t *e = game->players.entities; e != NULL; e = e->next) {
        if (e != entity) {
            dprintf(e->client_fd, "message %d, %s\n",
                get_sound_direction(game, e, entity), cmd->params[0]);
        }
    }
}

void broadcast_command(game_t *game, entity_t *entity, command_t *cmd)
{
    if (!args_command_checker(*cmd))
        return send_ko(entity->client_fd);
    send_to_all_entity(game, entity, cmd);
    dprintf(entity->client_fd, "ok\n");
    handle_pbc(game, get_gui_fd(game), entity->entity_id, cmd->params[0]);
    return;
}
