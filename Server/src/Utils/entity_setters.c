/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Utils/get_entity_by_fd.c
** File description:
** id fd
*/

#include "../Include/command.h"

static void detach_and_move_to_entity(entity_t **head, entity_t *current,
    entity_t *previous, game_t *game)
{
    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }
    add_entity_w_node(&game->players.entities, current);
}

void remove_egg_to_entity(game_t *game, size_t egg_id)
{
    entity_t *current = game->players.eggs;
    entity_t *previous = NULL;

    for (; current != NULL; current = current->next) {
        if (current->entity_id == egg_id) {
            detach_and_move_to_entity(&game->players.eggs, current,
                previous, game);
            break;
        }
        previous = current;
    }
    if (current != NULL) {
        --game->players.egg_available;
        ++game->players.alive_players_nb;
    }
}
