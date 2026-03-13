/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Tick/ticks_from_delay.c
** File description:
** tick handling
*/

#include "../Include/command.h"

size_t ticks_from_delay(float seconds, int freq)
{
    return (size_t)(seconds * freq);
}
