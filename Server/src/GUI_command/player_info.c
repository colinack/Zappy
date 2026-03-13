/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/GUI_commands/player_info.c
** File description:
** handles GUI players info command
*/

#include "../Include/gui_commands.h"

static int convert_orientation(direction_t dir)
{
    return (int)dir + 1;
}

void handle_pnw(game_t *game, int fd, entity_t *entity)
{
    (void)game;
    if (!entity || !entity->team_name)
        return;
    dprintf(fd, "pnw #%ld %d %d %d %ld %s\n",
    entity->entity_id,
    entity->position.x,
    entity->position.y,
    convert_orientation(entity->orientation),
    entity->incantation_level,
    entity->team_name);
}

void handle_ppo(game_t *game, int fd, size_t id)
{
    entity_t *entity = game->players.entities;

    while (entity) {
        if (entity->entity_id == id) {
            dprintf(fd, "ppo #%ld %d %d %d\n",
                entity->entity_id,
                entity->position.x,
                entity->position.y,
                convert_orientation(entity->orientation));
            return;
        }
        entity = entity->next;
    }
    handle_sbp(game, fd);
}

void handle_plv(game_t *game, int fd, size_t id)
{
    entity_t *entity = game->players.entities;

    while (entity) {
        if (entity->entity_id == id) {
            dprintf(fd, "plv #%ld %ld\n",
                entity->entity_id,
                entity->incantation_level);
            return;
        }
        entity = entity->next;
    }
    handle_sbp(game, fd);
}

void handle_pin(game_t *game, int fd, size_t id)
{
    entity_t *entity = game->players.entities;

    while (entity) {
        if (entity->entity_id == id) {
            dprintf(fd,
                "pin #%ld %d %d %zu %d %d %d %d %d %d\n",
                entity->entity_id, entity->position.x,
                entity->position.y, entity->time_units / 126,
                (int)entity->stones.linemate, (int)entity->stones.deraumere,
                (int)entity->stones.sibur, (int)entity->stones.mendiane,
                (int)entity->stones.phiras, (int)entity->stones.thystame
            );
            return;
        }
        entity = entity->next;
    }
    handle_sbp(game, fd);
}

void handle_pex(game_t *game, int fd, size_t id)
{
    (void)game;
    dprintf(fd, "pex #%ld\n", id);
}
