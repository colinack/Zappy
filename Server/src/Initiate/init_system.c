/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Initiate/init_system.c
** File description:
** init_system
*/

#include "../Include/my.h"

system_t init_system(flags_t flags)
{
    system_t system = {
        .freq = flags.freq,
        .tick_count = 0,
        .refill_count = 0
    };

    return system;
}
