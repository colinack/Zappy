/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Game_loop/game_loop.h
** File description:
** game loop header
*/

#ifndef GAME_LOOP_H_
    #define GAME_LOOP_H_

    #include "my.h"

/* alled once per tick after executing scheduled command */
void game_loop_tick(game_t *game);

/* individual game step inside the game loop */
void handle_starvation(game_t *game);
void handle_respawn(game_t *game, size_t tick);
void handle_eggs(game_t *game, size_t tick);
void handle_incantations(game_t *game, size_t tick);
bool check_victory(game_t *game);

#endif /* GAME_LOOP_H_ */
