/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Free/free_flags.c
** File description:
** freeFlags
*/

#include "../Include/my.h"

void free_flags(flags_t *flags)
{
    int i;

    if (!flags->team_names)
        return;
    for (i = 0; flags->team_names[i] != NULL; i++)
        free(flags->team_names[i]);
    free(flags->team_names);
    flags->team_names = NULL;
}
