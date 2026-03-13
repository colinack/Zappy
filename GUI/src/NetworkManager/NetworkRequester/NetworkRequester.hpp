/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** NetworkRequester
*/

#ifndef NETWORKREQUESTER_HPP_
#define NETWORKREQUESTER_HPP_

#include <iostream>
#include <sstream>
#include <sys/socket.h>

class NetworkRequester {
    public:

        static void askForMapSize(int sock);
        static void askForMapState(int sock);
        static void askForTileState(int sock, int x, int y);
        static void askForTeamsName(int sock);        

        static void askForPlayerLevel(int sock, std::string id);
        static void askForPlayerPosition(int sock, std::string id);
        static void askForPlayerInventory(int sock, std::string id);

        static void askForTimeUnit(int sock);

    protected:
    private:
        static void sendMessage(int sock, std::string message);
};

#endif /* !NETWORKREQUESTER_HPP_ */
