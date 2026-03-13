/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Utils/get_entity_by_fd.c
** File description:
** id fd
*/

#include <stdio.h>

size_t arrlen(char **arr)
{
    size_t res = 0;

    for (; arr[res]; ++res);
    return res;
}
