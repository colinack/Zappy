/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Core
*/

#pragma once

#include <thread>
#include <iostream>
#include "../Graphical/Graphical.hpp"
#include "../NetworkManager/NetworkManager.hpp"
#include "../Utils/Queue/CommandQueue.hpp"

class Core {
    public:
        Core(int port, std::string hostName);
        Core();
        ~Core();

        int getPort() const;
        void setPort(int port);
        std::string getHostName() const;
        void setHostName(std::string hostName);
        Graphical& getGraphical();

        void run();
    protected:
    private:
        std::atomic<bool> _isRunning;
        int _port;
        std::string _hostname;
        std::unique_ptr<NetworkManager> _client;
        std::shared_ptr<CommandQueue<std::string>> _commandQueue;
        Graphical _graphic;

        void handleServerCommunication(void);
        void renderGraphics(void);
};
