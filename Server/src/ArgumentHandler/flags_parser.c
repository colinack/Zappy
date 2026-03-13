/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/ArgumentHandler/flags_parser.c
** File description:
** flagsParser
*/

#include "../Include/my.h"

flags_t init_flags(void)
{
    flags_t flags = {0};

    flags.clientNb = -1;
    flags.freq = -1;
    flags.height = -1;
    flags.port = -1;
    flags.width = -1;
    flags.team_names = NULL;
    return flags;
}

void check_help(int ac, char **av)
{
    for (int i = 1; i < ac; i++) {
        if (strcmp(av[i], "-help") == 0) {
            exit_with_help_message(0);
        }
    }
}

bool are_arguments_all_filled(flags_t *flags)
{
    if (flags->clientNb == -1 || flags->port == -1
    || flags->width == -1 || flags->height == -1
    || flags->team_names == NULL || flags->freq == -1)
        return false;
    return true;
}

bool is_map_enough_big(flags_t *flags)
{
    int team_nb = 0;
    int entity_nb = 0;
    int tile_nb = 0;

    for (int i = 0; flags->team_names[i] != NULL; i++)
        team_nb++;
    entity_nb = team_nb * flags->clientNb;
    tile_nb = flags->width * flags->height;
    if (entity_nb > tile_nb)
        return false;
    return true;
}
