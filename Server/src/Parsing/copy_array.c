/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** copy_array
*/

#include "../Include/my.h"

char **copy_char_array(char **src)
{
    size_t len = 0;
    char **array = NULL;

    for (len = 0; src[len] != NULL; len++);
    array = xmalloc(sizeof(char *) * (len + 1));
    for (size_t i = 0; i < len; i++)
        array[i] = strdup(src[i]);
    array[len] = NULL;
    return array;
}
