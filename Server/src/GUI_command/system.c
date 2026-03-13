/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/GUI_commands/system.c
** File description:
** handles GUI system commands
*/

#include "../Include/my.h"

void handle_seg(game_t *game, int fd, const char *team)
{
    (void)game;
    dprintf(fd, "seg %s\n", team);
}

void handle_smg(game_t *game, int fd, const char *msg)
{
    (void)game;
    if (!msg)
        return;
    dprintf(fd, "smg %s\n", msg);
}

void handle_suc(game_t *game, int fd)
{
    (void)game;
    dprintf(fd, "suc\n");
}

void handle_sbp(game_t *game, int fd)
{
    (void)game;
    dprintf(fd, "sbp\n");
}
