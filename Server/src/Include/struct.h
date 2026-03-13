/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Include/struct.h
** File description:
** struct
*/

#ifndef STRUCT_H_
    #define STRUCT_H_

    #include "macros.h"
    #include "my.h"
    #include "stddef.h"
    #include "poll.h"

typedef struct command_s command_t;
struct scheduled_command_s;
typedef struct scheduled_command_s scheduled_command_t;


/* -------------------------- tiles struct ----------------------- */
// enum struct and list of all elements used to modify the tiles of a map
typedef enum element_s {
    PLAYER = 0,
    FOOD,
    LINEMATE,
    DERAUMERE,
    SIBUR,
    MENDIANE,
    PHIRAS,
    THYSTAME,
    EGG
}element_t;

typedef struct elements_s {
    char *name;
    element_t id;
}elements_t;

// List of all elements so far
extern const elements_t elements[NUMBER_OF_ELEMENTS];

/* ----------------------------- entities -------------------------- */
// entity data
typedef enum direction_s {
    UP = 0,
    RIGHT = 1,
    DOWN = 2,
    LEFT = 3
}direction_t;

typedef struct pos_s {
    int y;
    int x;
}pos_t;

typedef struct flags_s {
    int port;           // game.socket.port
    int width;          // game.map.width
    int height;         // game.map.height
    char **team_names;  // game.players.team_names
    int clientNb;       // game.players.client_nb
    int freq;           // game.system.freq
}flags_t;

typedef struct client_s {
    int fd;
    char *read_buffer;
    size_t buffer_len;
    size_t buffer_size;
    bool is_graphic;
    char *team_name;
    bool identified;
}client_t;

typedef struct socket_s {
    int port;
    size_t client_nb;
    struct pollfd _fds[MAX_CLIENTS];
    int socketfd;
    int binding;
    int listening;
    int polling;
    int reading;
    client_t clients[MAX_CLIENTS];
} socket_t;

typedef struct stones_s {
    double linemate;
    double deraumere;
    double sibur;
    double mendiane;
    double phiras;
    double thystame;
}stones_t;

typedef struct ressources_s {
    stones_t stones;
    double food;
} ressources_t;

typedef struct dimensions_s {
    size_t width;
    size_t height;
}dimensions_t;

typedef struct entity_s {
    size_t entity_id;
    int client_fd;
    char *team_name;
    stones_t stones;
    direction_t orientation;
    size_t incantation_level;
    int vision_distance;
    size_t time_units;
    pos_t position;

    struct entity_s *next;

    scheduled_command_t *command_queue;
    long last_tick_time;
}entity_t;

typedef struct players_s {
    size_t team_nb;
    char **team_names;
    int client_nb;
    size_t total_players_nb;
    size_t egg_available;
    size_t alive_players_nb;
    size_t dead_players_nb;
    entity_t *eggs;
    entity_t *entities;
    entity_t *dead_entities;
}players_t;

typedef struct tile_s {
    ressources_t ressources;
    double players_on;
    double eggs_on;
}tile_t;

typedef struct map_s {
    ressources_t rate;
    ressources_t actual_ressources;
    ressources_t total_ressources;
    size_t width;
    size_t height;
    size_t total_tiles_nb;
    tile_t **tiles;
}map_t;

typedef struct system_s {
    int freq;
    size_t tick_count;
    size_t refill_count;
}system_t;

typedef struct game_s {
    players_t players;
    map_t map;
    system_t system;
    // TODO
    // Ajouter le serveur
    socket_t socket;
}game_t;

#endif /* !STRUCT_H_ */
