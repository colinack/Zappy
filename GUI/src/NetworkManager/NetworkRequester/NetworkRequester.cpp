/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** NetworkRequester
*/

#include "NetworkRequester.hpp"


void NetworkRequester::sendMessage(int sock, std::string message) {
    message += '\n';
    std::cout << "marche la ptn de ta mere" << std::endl;
    send(sock, message.c_str(), message.length(), 0);
}



// ========================== //
//       map data update      //
// ========================== //

void NetworkRequester::askForMapSize(int sock) {

    std::cout << "Request Server for Map Size" << std::endl;

    sendMessage(sock, "msz");
}

void NetworkRequester::askForMapState(int sock) {
    
    std::cout << "Request Server for Map State" << std::endl;

    sendMessage(sock, "mct");
}

void NetworkRequester::askForTileState(int sock, int x, int y) {

    std::cout << "Request Server for Tile State at position x = " << x << " y = " << y << std::endl;

    std::ostringstream oss;
    oss << "bct " << x << " " << y;

    std::string msg = oss.str();

    sendMessage(sock, msg);
}

void NetworkRequester::askForTeamsName(int sock) {

    std::cout << "Request Server for Teams Name" << std::endl;

    sendMessage(sock, "tna");
}




// =========================== //
//      player data update     //
// =========================== //

void NetworkRequester::askForPlayerLevel(int sock, std::string id) {
    std::cout << "Request Server for Player level, id = " << id << std::endl;

    std::ostringstream oss;
    oss << "plv " << id;

    std::string msg = oss.str();

    sendMessage(sock, msg);
}

void NetworkRequester::askForPlayerPosition(int sock, std::string id) {
    std::cout << "Request Server for Player inventory, id = " << id << std::endl;

    std::ostringstream oss;
    oss << "ppo " << id;

    std::string msg = oss.str();

    sendMessage(sock, msg);
}

void NetworkRequester::askForPlayerInventory(int sock, std::string id) {
    std::cout << "Request Server for Player inventory, id = " << id << std::endl;

    std::ostringstream oss;
    oss << "pin " << id;

    std::string msg = oss.str();

    sendMessage(sock, msg);
}




// =========================== //
//       time data update      //
// =========================== //


void NetworkRequester::askForTimeUnit(int sock) {
    std::cout << "Request Server for Time Unit" << std::endl;

    sendMessage(sock, "sgt");
}
