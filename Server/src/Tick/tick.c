/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Tick/tick.c
** File description:
** tick handling
*/

#include "../Include/gui_commands.h"

/**
 * fonction static pour retrieve le temps IRL
 * le serveur se base sur la date de la machine sur
 * lequel le serveur est lancé
 */
long current_time_in_ms(void)
{
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000L + tv.tv_usec / 1000L;
}

/**
 * durée d'un tick en ms selon le paramètre
 */
long tick_duration_ms(int freq)
{
    return 1000 / freq;
}

static void check_for_new_inv(game_t *game, entity_t *entity)
{
    if ((entity->time_units + 1) % 126 == 0) {
        handle_pin(game, get_gui_fd(game), entity->entity_id);
    }
}

/**
 * tick updater
 * decremente le food timer de chaque entity
 */
void update_entity_ticks(game_t *game)
{
    long now = current_time_in_ms();
    long tick_ms = tick_duration_ms(game->system.freq);

    for (entity_t *ent = game->players.entities; ent != NULL;
        ent = ent->next) {
        if (ent->time_units > 0 && now - ent->last_tick_time >= tick_ms) {
            check_for_new_inv(game, ent);
            ent->time_units--;
            ent->last_tick_time = now;
        }
    }
}
