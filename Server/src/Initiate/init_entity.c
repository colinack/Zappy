/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Initiate/init_entity.c
** File description:
** init_entity
*/

#include "../Include/my.h"
#include "../Include/command.h"

entity_t *init_entity(int id, char *team_name, pos_t position)
{
    entity_t *entity = xmalloc(sizeof(entity_t));

    entity->entity_id = id;
    entity->team_name = strdup(team_name);
    entity->stones = empty_stones();
    entity->orientation = rand() % 4;
    entity->incantation_level = 1;
    entity->vision_distance = 1;
    entity->time_units = 126 * 10;
    entity->position = position;
    entity->client_fd = -1;
    entity->command_queue = NULL;
    entity->last_tick_time = current_time_in_ms();
    entity->next = NULL;
    return entity;
}

void add_entity(entity_t **entities, int id, char *team_name, pos_t position)
{
    entity_t *node = init_entity(id, team_name, position);

    if (!node)
        return;
    node->next = *entities;
    *entities = node;
}

void add_entity_w_node(entity_t **entities, entity_t *entity)
{
    entity->next = *entities;
    *entities = entity;
}

entity_t *push_all_entities(flags_t flags)
{
    pos_t *pos = init_positions_list(flags.height, flags.width);
    int id = 0;
    entity_t *eggs;

    eggs = NULL;
    shuffle_positions_list(pos, flags.height * flags.width);
    for (int i = 0; flags.team_names[i] != NULL; i++) {
        for (int j = 0; j < flags.clientNb; j++) {
            add_entity(&eggs, id, flags.team_names[i], pos[id]);
            id++;
        }
    }
    free(pos);
    return eggs;
}

entity_t *get_entity_by_team_and_slots(players_t *players,
    const char *team_name)
{
    entity_t *ent;

    for (ent = players->entities; ent != NULL; ent = ent->next) {
        if (ent->client_fd == -1 && strcmp(ent->team_name, team_name) == 0) {
            return ent;
        }
    }
    return NULL;
}
