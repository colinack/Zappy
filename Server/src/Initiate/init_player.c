/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Initiate/init_player.c
** File description:
** init_player
*/

#include "../Include/my.h"

size_t get_team_nb(char **str)
{
    size_t len = 0;

    for (int i = 0; str[i] != NULL; i++)
        len++;
    return len;
}

players_t init_players(flags_t flags)
{
    players_t players = {0};

    players.team_nb = get_team_nb(flags.team_names);
    players.client_nb = flags.clientNb;
    players.total_players_nb = players.team_nb * flags.clientNb;
    players.egg_available = players.total_players_nb;
    players.alive_players_nb = 0;
    players.dead_players_nb = 0;
    players.team_names = copy_char_array(flags.team_names);
    players.eggs = push_all_entities(flags);
    players.entities = NULL;
    players.dead_entities = NULL;
    return players;
}
