/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Include/command.h
** File description:
** struct for command
*/

#ifndef COMMAND_H_
    #define COMMAND_H_

    #include "my.h"

// typedef void (*CommandFunc)(game_t *game);
typedef struct entity_s entity_t;
typedef struct game_s game_t;

typedef struct command_s {
    const char *name;
    int ticks;
    uint8_t nb_args;
    char **params;


    // CommandFunc func;
    // add pointer to function when all commands are done and i can match all
    // params for now do
    // switch case just to be able to test and see if programm works for now
}command_t;

typedef struct incantation_condition_s {
    size_t level;
    double players;
    double linemate;
    double deraumere;
    double sibur;
    double mendiane;
    double phiras;
    double thystame;
}incantation_condition_t;

typedef struct scheduled_command_s {
    command_t *cmd_info;
    size_t remaining_ticks;
    struct scheduled_command_s *next;
} scheduled_command_t;

long tick_duration_ms(int freq);
void update_entity_ticks(game_t *game);
void enqueue_command(game_t *game, entity_t *entity,
    command_t *command_infos, size_t ticks);
void append_to_start_of_command_queue(entity_t *entity,
    scheduled_command_t *new_cmd);
void update_tick_queues(game_t *game);
void execute_ready_commands(game_t *game);
size_t ticks_from_delay(float seconds, int freq);
long current_time_in_ms(void);
void free_cmd_infos(command_t *cmd);
scheduled_command_t *allocate_new_command(void);
void pop_and_add_incantation(entity_t *entity, game_t *game);

void append_to_string(char **dest, const char *src);
void quote_params_counter(char *command, size_t *res, int i,
    bool *in_quote);
size_t params_counter(char *command);
char **parse_command_arguments(char *command);

bool check_incantations_conditions(const game_t *game,
    const entity_t *entity);

// List of all commands so far
extern const command_t commands[NUMBER_OF_COMMANDS];

// List of all incatation conditions
extern const incantation_condition_t inc_stats[NB_OF_INCANTATION];

/* -------------------------------- Command ------------------------------- */
// check_client_command.c
void fill_command_struct(int command_index, char *command,
    command_t *command_infos);
int command_exist(const char *command);
bool check_for_a_command(game_t *game, client_t *client, char *command);
bool try_gui_command(game_t *game, client_t *client, char *command);

// all commands methods
void command_forward(game_t *game, entity_t *entity, command_t *cmd,
    map_t *map);
void command_left(game_t *game, entity_t *entity, command_t *cmd);
void command_right(game_t *game, entity_t *entity, command_t *cmd);
void command_inventory(entity_t *entity, command_t *cmd);
void broadcast_command(game_t *game, entity_t *entity, command_t *cmd);
void connect_nbr_command(game_t *game, entity_t *entity, command_t *cmd);
void fork_command(game_t *game, entity_t *entity, command_t *cmd);
void look_around_command(entity_t *entity, map_t *map, command_t *cmd);
void take_command(game_t *game, entity_t *entity, command_t *cmd);
void set_command(game_t *game, entity_t *entity, command_t *cmd);
void incantation_command(game_t *game, entity_t *entity, command_t *cmd);
void fake_incantation_command(game_t *game, entity_t *entity, command_t *cmd);

#endif /* !COMMAND_H_ */
