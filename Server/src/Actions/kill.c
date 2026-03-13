/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Actions/kill.c
** File description:
** kill
*/

#include "../Include/gui_commands.h"

static void detach_and_move_to_dead(entity_t **head, entity_t *current,
    entity_t *previous, game_t *game)
{
    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }
    add_entity_w_node(&game->players.dead_entities, current);
}

void kill_entity(size_t id, game_t *game)
{
    entity_t *current = game->players.entities;
    entity_t *previous = NULL;

    for (; current != NULL; current = current->next) {
        if (current->entity_id == id) {
            detach_and_move_to_dead(&game->players.entities, current,
                previous, game);
            dprintf(current->client_fd, "dead\n");
            break;
        }
        previous = current;
    }
    if (current != NULL) {
        handle_pdi(game, get_gui_fd(game), id);
        game->players.alive_players_nb--;
        game->players.dead_players_nb++;
    }
}
