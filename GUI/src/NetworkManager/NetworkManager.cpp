/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** NetworkManager
*/

#include "NetworkManager.hpp"

NetworkManager::NetworkManager(std::shared_ptr<CommandQueue<std::string>> commandQueue, std::atomic<bool>& running) 
    : _commandQueue(commandQueue), _running(running) {
}

NetworkManager::NetworkManager(std::string hostname, int port, std::shared_ptr<CommandQueue<std::string>> commandQueue, std::atomic<bool>& running) 
    : _commandQueue(commandQueue), _ip(hostname), _port(port),  _running(running) {
}

NetworkManager::~NetworkManager() {
}




void NetworkManager::sendMessage(std::string message) {
    message += '\n';
    send(_sock, message.c_str(), message.length(), 0);
}

std::string NetworkManager::receiveMessage() {
    char buffer[1024];
    int bytes_received = recv(_sock, buffer, sizeof(buffer), 0);

    if (bytes_received <= 0) {
        std::cerr << "recv failed or connection closed\n";
        return "";
    }

    buffer[bytes_received] = '\0';

    std::string raw_data(buffer);

    // if (debug) {
    if (true) {
        std::cout << "Message received from server\n"
                  << "-------------------\n" 
                  << raw_data 
                  << "-------------------\n" << std::endl;
    }

    return raw_data;
}




// // ========================== //
// //       map data update      //
// // ========================== //

// void NetworkManager::askForMapSize() {

//     std::cout << "Request Server for Map Size" << std::endl;

//     sendMessage("msz");
// }

// void NetworkManager::askForMapState() {
    
//     std::cout << "Request Server for Map State" << std::endl;

//     sendMessage("mct");
// }

// void NetworkManager::askForTileState(int x, int y) {

//     std::cout << "Request Server for Tile State at position x = " << x << " y = " << y << std::endl;

//     std::ostringstream oss;
//     oss << "bct " << x << " " << y;

//     std::string msg = oss.str();

//     sendMessage(msg);
// }

// void NetworkManager::askForTeamsName() {

//     std::cout << "Request Server for Teams Name" << std::endl;

//     sendMessage("tna");
// }




// // =========================== //
// //      player data update     //
// // =========================== //

// void NetworkManager::askForPlayerLevel(int id) {
//     std::cout << "Request Server for Player level, id = " << id << std::endl;

//     std::ostringstream oss;
//     oss << "plv " << id;

//     std::string msg = oss.str();

//     sendMessage(msg);
// }

// void NetworkManager::askForPlayerPosition(int id) {
//     std::cout << "Request Server for Player inventory, id = " << id << std::endl;

//     std::ostringstream oss;
//     oss << "ppo " << id;

//     std::string msg = oss.str();

//     sendMessage(msg);
// }

// void NetworkManager::askForPlayerInventory(int id) {
//     std::cout << "Request Server for Player inventory, id = " << id << std::endl;

//     std::ostringstream oss;
//     oss << "pin " << id;

//     std::string msg = oss.str();

//     sendMessage(msg);
// }




// // =========================== //
// //       time data update      //
// // =========================== //


// void NetworkManager::askForTimeUnit() {
//     std::cout << "Request Server for Time Unit" << std::endl;

//     sendMessage("sgt");
// }

void NetworkManager::getInfoLoop() {

    struct pollfd fds[1];
    fds[0].fd = _sock;
    fds[0].events = POLLIN;

    while (_running) {
        int ret = poll(fds, 1, 100);

        if (ret == -1) {
            throw std::runtime_error("poll failed");
        }

        if (fds[0].revents & POLLIN) {
            std::string chunk = receiveMessage();
            
            if (chunk.empty()) {
                std::cout << "Server closed connection" << std::endl;
                break;
            }

            _buffer.add_data(chunk.c_str(), chunk.size());

            std::vector<std::string> extractedMessages = _buffer.extract_messages();

            for (auto &extractedMessage : extractedMessages) {
                _commandQueue->push(extractedMessage);
            }
        }

        // askForMapState();
        
        // askForTimeUnit();
        
        // if (previousTimeUnit != GameData.timeUnit)
        //     modifyTimeUnit();
    }

    while (_running);
}

void NetworkManager::connectToServer() {
    std::cout << "Try to connect to [" << _ip << "] on port [" << _port << "]." << std::endl;

    _sock = socket(AF_INET, SOCK_STREAM, 0);
    if (_sock == -1)
        throw std::runtime_error("socket creation failed");

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(_port);
    server_addr.sin_addr.s_addr = inet_addr(_ip.c_str());

    if (connect(_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
        throw std::runtime_error("Error connection failed");

    std::cout << "Connection succesfull." << std::endl;


    std::string msg = receiveMessage(); // welcome

    if (msg != "WELCOME\n")
        throw std::runtime_error("Error server didn't send welcome");

    send(_sock, "GRAPHIC\n", 8, 0);
}

void NetworkManager::startClient() {

    try {
        connectToServer();
    } catch (const std::exception& e) {
        _running = false;
        std::cerr << e.what() << '\n';
        return;
    }

    try {
        getInfoLoop();
    } catch (const std::exception& e) {
        _running = false;
        std::cerr << e.what() << '\n';
        return;
    }

    std::cout << "GUI Client is closing" << std::endl;
}