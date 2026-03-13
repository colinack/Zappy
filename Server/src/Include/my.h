/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Include/my.h
** File description:
** my
*/

#ifndef MY_H_
    #define MY_H_

    #include <signal.h>
    #include <unistd.h>
    #include <time.h>
    #include <sys/time.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <poll.h>
    #include <stddef.h>
    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
    #include <stdbool.h>
    #include <errno.h>
    #include <math.h>

    #include "macros.h"
    #include "struct.h"

/* ----------------------------- ArgumentHandler --------------------------- */
// argument_handler.c
void exit_with_help_message(int returnValue);
flags_t argument_handler(int ac, char **av);
bool arguments_last_check(flags_t *flags);

// port_handler.c
bool is_port_valid(char *str);
void check_port(flags_t *flags, int *i, char **av, int ac);

// dimension_handler.c
bool is_positive(char *str);
void width_handler(flags_t *flags, int *i, char **av, int ac);
void height_handler(flags_t *flags, int *i, char **av, int ac);

// team_name_handler.c
bool is_alpha_num(char *str);
void team_name_fill(flags_t *flags, int nb, char **av, int i);
void team_name_handler(flags_t *flags, int *i, char **av, int ac);

// client_nb_handler.c
void client_nb_handler(flags_t *flags, int *i, char **av, int ac);

// freq_handler.c
void freq_handler(flags_t *flags, int *i, char **av, int ac);

// flags_parser.c
flags_t init_flags(void);
void check_help(int ac, char **av);
bool are_arguments_all_filled(flags_t *flags);
bool is_map_enough_big(flags_t *flags);

/* --------------------------------- Writter ------------------------------- */
// writter.c
void help_display(void);
void too_many_args_print(command_t cmd);
void send_ko(int client_fd);

/* ---------------------------------- Free --------------------------------- */
// free_flags.c
void free_flags(flags_t *flags);

// free_game.c
void free_map(map_t *map);
void free_players(players_t *players);
void free_game(game_t *game);

/* --------------------------------- Socket -------------------------------- */
// socket_create.c
int socket_create(socket_t *sock);
int socket_bind(socket_t *sock, int port);
int socket_listen(socket_t *sock);
int socket_polling(socket_t *sock);

/* -------------------------------- Initiate ------------------------------- */
//init_ressources.c
ressources_t basic_rate(void);
stones_t empty_stones(void);
ressources_t init_total_ressources(ressources_t rate, int total_tiles);

//init_tiles.c
ressources_t empty_ressources(void);
tile_t **generate_tiles(size_t width, size_t height);

//init_map.c
map_t init_map(flags_t flags, entity_t *entity);

//map_fill.c
void fill_ressources_on_map(map_t *map);
void place_ressource(map_t *map, double *(*ressource_getter)(ressources_t *));

//init_position_list.c
pos_t *init_positions_list(int height, int width);
void shuffle_positions_list(pos_t *positions, int tiles_nb);

// init_player.c
size_t get_team_nb(char **str);
players_t init_players(flags_t flags);

//init_entity.c
entity_t *init_entity(int id, char *team_name, pos_t position);
void add_entity(entity_t **entities, int id, char *team_name, pos_t position);
void add_entity_w_node(entity_t **entities, entity_t *entity);
entity_t *push_all_entities(flags_t flags);
entity_t *get_entity_by_team_and_slots(players_t *players,
    const char *team_name);

// init_game.c
game_t init_game(flags_t flags);

//init_system.c
system_t init_system(flags_t flags);

/* --------------------------- Ressources_getters -------------------------- */
//ressources_getters_commun.c
double *get_food(ressources_t *ressources);
double *get_deraumere(ressources_t *ressources);
double *get_linemate(ressources_t *ressources);

//ressources_getters_rare.c
double *get_mendiane(ressources_t *ressources);
double *get_phiras(ressources_t *ressources);
double *get_sibur(ressources_t *ressources);
double *get_thystame(ressources_t *ressources);

/* --------------------------------- Actions ------------------------------- */
//rotate.c
void turn_right(entity_t *entity);
void turn_left(entity_t *entity);

//move.c
void forward(entity_t *entity);

//disp_entity.c
void disp_entitys_stone(stones_t stone);
void disp_entity(entity_t **entity);

//kill.c
void kill_entity(size_t id, game_t *game);

// go from egg to player
void remove_egg_to_entity(game_t *game, size_t egg_id);

/* --------------------------------- Parser -------------------------------- */
// copy_array.c
char **copy_char_array(char **src);
/* --------------------------------- Server -------------------------------- */
// server.c
int start_server(game_t *game, bool *running);
void server_loop(game_t *game, bool *running);
void accept_new_client(game_t *game);

/* --------------------------------- Client -------------------------------- */
// handle_client_input.c
bool handle_client_input(game_t *game, int index);
void disconnect_client(game_t *game, int index);
void shift_client_buffer(client_t *client, char *newline);

// client_identification_protocol.c
void identify_client(game_t *game, int index);

// process_client_input.c
void process_client_input(game_t *game, int index);

// get_entity_by_fd.c
entity_t *get_entity_by_fd(game_t *game, int fd);

// client_identification_protocol.c
int sp_l_t(char *team_name, game_t *game);

/* --------------------------------- Utils -------------------------------- */

bool args_command_checker(command_t cmd);

bool modify_elem_from_inv(entity_t *entity, element_t id, int quantity);
// tiles_modifiers.c
bool modify_elem_from_tile(tile_t *tile, element_t id, int adder);
int get_element_from_string(char *elem);
// returns len of an array
size_t arrlen(char **arr);

// safe_syscall.c
ssize_t xread(int fd, void *buf, size_t count);
void *xmalloc(size_t size);

#endif /* !MY_H_ */
