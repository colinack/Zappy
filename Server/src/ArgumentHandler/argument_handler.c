/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/ArgumentHandler/argument_handler.c
** File description:
** argumentHandler
*/

#include "../Include/my.h"

void exit_with_help_message(int returnValue)
{
    help_display();
    exit(returnValue);
}

bool arguments_last_check(flags_t *flags)
{
    if (are_arguments_all_filled(flags) && is_map_enough_big(flags))
        return true;
    return false;
}

flags_t argument_handler(int ac, char **av)
{
    flags_t flags = init_flags();

    if (ac < 11)
        exit_with_help_message(84);
    check_help(ac, av);
    for (int i = 1; i < ac; i++) {
        check_port(&flags, &i, av, ac);
        width_handler(&flags, &i, av, ac);
        height_handler(&flags, &i, av, ac);
        team_name_handler(&flags, &i, av, ac);
        client_nb_handler(&flags, &i, av, ac);
        freq_handler(&flags, &i, av, ac);
    }
    if (!arguments_last_check(&flags)) {
        free_flags(&flags);
        exit_with_help_message(84);
    }
    return flags;
}
