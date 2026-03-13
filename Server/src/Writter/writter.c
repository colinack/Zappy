/*
** EPITECH PROJECT, 2025
** Zappy - Server/src/Writter/writter.c
** File description:
** writter
*/

#include "../Include/command.h"

void help_display(void)
{
    printf("%s\n", "Usage: ./zappy_server -p port -x width -y height -n "
    "name1 name2... -c clientsNb -f freq");
}

void too_many_args_print(command_t cmd)
{
    printf("[%s] : Invalid number of args, expected %d but got %zu.\n",
        cmd.name, cmd.nb_args, arrlen(cmd.params));
}

void send_ko(int client_fd)
{
    dprintf(client_fd, "ko\n");
}
