/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Initiate/init_game.c
** File description:
** init_game
*/

#include "../Include/my.h"

game_t init_game(flags_t flags)
{
    game_t game = {0};

    srand(time(NULL));
    game.system.freq = flags.freq;
    game.socket.port = flags.port;
    game.players.team_names = flags.team_names;
    game.players.client_nb = flags.clientNb;
    game.players = init_players(flags);
    game.map = init_map(flags, game.players.eggs);
    game.system = init_system(flags);
    game.socket.port = flags.port;
    return game;
}
