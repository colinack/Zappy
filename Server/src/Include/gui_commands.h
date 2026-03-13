/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Include/gui_commands.h
** File description:
** gui commands header
*/

#ifndef GUI_COMMANDS_H_
    #define GUI_COMMANDS_H_

    #include "command.h"

typedef enum gui_cmd_s {
    MSZ = 0,
    BCT,
    MCT,
    TNA,
    PPO,
    PLV,
    PIN,
    SGT,
    SST
}gui_cmd_t;

int get_gui_fd(game_t *game);
bool already_graphic_client(game_t *game);

// List of all commands so far
extern const command_t gui_cmds[GUI_COMMANDS];

// map_info.c
void handle_msz(game_t *game, int fd);
void handle_bct(game_t *game, int fd, int x, int y);
void handle_mct(game_t *game, int fd);

// team_info.c
void handle_tna(game_t *game, int fd);

// player_info.c
void handle_pnw(game_t *game, int fd, entity_t *entity);
void handle_ppo(game_t *game, int fd, size_t id);
void handle_plv(game_t *game, int fd, size_t id);
void handle_pin(game_t *game, int fd, size_t id);

// player_actions.c
void handle_pex(game_t *game, int fd, size_t id);
void handle_pbc(game_t *game, int fd, size_t id, const char *msg);
void handle_pic(game_t *game, int fd, size_t id);
void handle_pie(game_t *game, int fd, pos_t pos, int result);
void handle_pfk(game_t *game, int fd, size_t id);
void handle_pdr(game_t *game, int fd, size_t id, int resource);
void handle_pgt(game_t *game, int fd, size_t id, int resource);
void handle_pdi(game_t *game, int fd, size_t id);

// egg_info.c
void handle_enw(game_t *game, int fd, entity_t *egg);
void handle_ebo(game_t *game, int fd, size_t egg_id);
void handle_edi(game_t *game, int fd, size_t egg_id);

// time.c
void handle_sgt(game_t *game, int fd);
void handle_sst(game_t *game, int fd, int new_freq);

// system.c
void handle_seg(game_t *game, int fd, const char *team);
void handle_smg(game_t *game, int fd, const char *msg);
void handle_suc(game_t *game, int fd);
void handle_sbp(game_t *game, int fd);

#endif
