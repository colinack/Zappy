/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** NetworkManager
*/

#ifndef NETWORKMANAGER_HPP_
#define NETWORKMANAGER_HPP_

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <thread>
#include <chrono>
#include <mutex>
#include <poll.h>
#include <sstream>
#include <memory>
#include <atomic>

#include "INetworkManager.hpp"
#include "NetworkBuffer/NetworkBuffer.hpp"
#include "../Utils/Queue/CommandQueue.hpp"

class NetworkManager : INetworkManager {
    public:
        NetworkManager(std::shared_ptr<CommandQueue<std::string>> commandQueue, std::atomic<bool>& running);
        NetworkManager(std::string hostname, int port, std::shared_ptr<CommandQueue<std::string>> commandQueue, std::atomic<bool>& running);
        ~NetworkManager();

        void startClient() override;

    protected:
    private:
        // bool _debug;

        NetworkBuffer _buffer;
        std::shared_ptr<CommandQueue<std::string>> _commandQueue;

        std::string _ip;
        int _port;
        int _sock;

        std::atomic<bool>& _running;

        void connectToServer() override;

        void getInfoLoop();

        std::string receiveMessage() override;
        void sendMessage(std::string message) override;

        // void askForMapSize();
        // void askForMapState();
        // void askForTileState(int x, int y);
        // void askForTeamsName();        

        // void askForPlayerLevel(int id);
        // void askForPlayerPosition(int id);
        // void askForPlayerInventory(int id);

        // void askForTimeUnit();
};

#endif /* !NETWORKMANAGER_HPP_ */
