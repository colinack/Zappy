/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Utils/get_entity_by_fd.c
** File description:
** id fd
*/

#include "../Include/command.h"

bool args_command_checker(command_t cmd)
{
    if (cmd.nb_args != arrlen(cmd.params)){
        too_many_args_print(cmd);
        return false;
    }
    return true;
}

void append_to_string(char **dest, const char *src)
{
    size_t len_dest = *dest ? strlen(*dest) : 0;
    size_t len_src = strlen(src);
    char *tmp = realloc(*dest, len_dest + len_src + 1);

    if (!tmp) {
        perror("realloc");
        exit(84);
    }
    if (!*dest)
        tmp[0] = '\0';
    strcat(tmp, src);
    *dest = tmp;
}

void quote_params_counter(char *command, size_t *res, int i,
    bool *in_quote)
{
    if (command[i] == '"' && !*in_quote && command[i - 1] == ' ') {
        *in_quote = true;
        return;
    } else if (command[i] == '"' && !*in_quote && command[i - 1] != ' ') {
        *in_quote = true;
        ++*res;
        return;
    }
    if (command[i] == '"' && in_quote) {
        *in_quote = false;
        return;
    }
}

/**
 *
 * count number of args separated with spaces
 *
 */
size_t params_counter(char *command)
{
    size_t res = 0;
    bool space_hit = false;
    bool in_quote = false;

    for (int i = 0; command[i]; ++i) {
        quote_params_counter(command, &res, i, &in_quote);
        if (command[i] == ' ' && !in_quote) {
            space_hit = true;
            ++res;
            continue;
        }
        if (command[i] != ' ' && space_hit) {
            space_hit = false;
        }
    }
    return res;
}

static void do_just_that(char **str, int *it, bool *in_quote)
{
    if (str[*it][0] == '"' && !*in_quote) {
        *in_quote = true;
    }
    if (str[*it][strlen(str[*it]) - 1] == '"' && *in_quote) {
        *in_quote = false;
    }
    if (!*in_quote)
        *it += 1;
}

/**
 *
 * parse command line to retreive the arguments
 * and return the char ** of the arguments
 *
 */
char **parse_command_arguments(char *command)
{
    char **str = xmalloc(sizeof(char *) * params_counter(command) + 1);
    char *pch = strtok(command, " ");
    bool in_quote = false;
    int it = 0;

    pch = strtok(NULL, " ");
    while (pch != NULL) {
        if (!in_quote) {
            str[it] = xmalloc(strlen(pch) + 1);
            strcpy(str[it], pch);
        } else {
            append_to_string(&str[it], " ");
            append_to_string(&str[it], pch);
        }
        do_just_that(str, &it, &in_quote);
        pch = strtok(NULL, " ");
    }
    str[it] = NULL;
    return str;
}
