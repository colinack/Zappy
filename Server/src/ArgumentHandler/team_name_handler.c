/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/ArgumentHandler/team_name_handler.c
** File description:
** teamNameHandler
*/

#include "../Include/my.h"

bool is_alpha_num(char *str)
{
    int len = 0;

    if (str == NULL)
        return false;
    len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (!(str[i] >= 'a' && str[i] <= 'z')
        && !(str[i] >= 'A' && str[i] <= 'Z')
        && !(str[i] >= '1' && str[i] <= '9'))
            return false;
    }
    return true;
}

void team_name_fill(flags_t *flags, int nb, char **av, int i)
{
    int len = 0;

    flags->team_names = xmalloc(sizeof(char *) * (nb + 1));
    for (int j = 1; j <= nb; j++) {
        if (!is_alpha_num(av[i + j])) {
            free_flags(flags);
            exit_with_help_message(84);
        }
        len = strlen(av[i + j]);
        flags->team_names[j - 1] = strdup(av[i + j]);
        flags->team_names[j - 1][len] = '\0';
    }
}

void team_name_handler(flags_t *flags, int *i, char **av, int ac)
{
    int nb = 0;

    if (ac <= (*i))
        (*i) = ac - 1;
    if (flags->team_names != NULL || (*i + 1) > ac)
        return;
    for (int j = (*i + 1); j <= ac && av[j][0] != '-'; j++)
        nb++;
    team_name_fill(flags, nb, av, *i);
    flags->team_names[nb] = NULL;
    (*i) += nb + 1;
}
