/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Game_loop/victory.c
** File description:
** check for victory condition (6 players at level 8 in the same team)
*/

#include "../Include/gui_commands.h"

// TODO: Notify GRAPHIC clients with "seg TEAM_NAME\n"
static bool team_has_enough_level_8_players(game_t *game,
    const char *team_name)
{
    size_t count = 0;
    entity_t *entity = game->players.entities;

    for (; entity; entity = entity->next) {
        if (entity->team_name &&
            strcmp(entity->team_name, team_name) == 0 &&
            entity->incantation_level == 8) {
            count++;
        }
    }
    if (count >= 6) {
        printf("[VICTORY] Team \"%s\" has %lu level 8 players — Game Over!\n",
            team_name, count);
        return true;
    }
    return false;
}

bool check_victory(game_t *game)
{
    size_t i;
    const char *team;

    for (i = 0; i < game->players.team_nb; i++) {
        team = game->players.team_names[i];
        if (team_has_enough_level_8_players(game, team)) {
            handle_seg(game, get_gui_fd(game), team);
            return true;
        }
    }
    return false;
}
