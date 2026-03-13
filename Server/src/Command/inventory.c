/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Command/inventory.c
** File description:
** check/manage inventory
*/

#include "../Include/command.h"

/**
 * move the sender's entity forward
 */
void command_inventory(entity_t *entity, command_t *cmd)
{
    stones_t stn = entity->stones;
    char *result;
    int len = snprintf(NULL, 0,
        "[food %zu, linemate %.0f, deraumere %.0f, sibur %.0f, "
        "mendiane %.0f, phiras %.0f, thystame %.0f]\n",
        entity->time_units / 126, stn.linemate, stn.deraumere, stn.sibur,
        stn.mendiane, stn.phiras, stn.thystame);

    if (!args_command_checker(*cmd))
        return send_ko(entity->client_fd);
    result = xmalloc(len + 1);
    if (!result)
        return;
    snprintf(result, len + 1,
        "[food %zu, linemate %.0f, deraumere %.0f, sibur %.0f, "
        "mendiane %.0f, phiras %.0f, thystame %.0f]\n",
        entity->time_units / 126, stn.linemate, stn.deraumere, stn.sibur,
        stn.mendiane, stn.phiras, stn.thystame);
    dprintf(entity->client_fd, "%s", result);
    free(result);
}
