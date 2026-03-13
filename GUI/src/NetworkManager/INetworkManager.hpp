/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** INetworkManager
*/

#ifndef INETWORKMANAGER_HPP_
#define INETWORKMANAGER_HPP_

#include <iostream>

class INetworkManager {
    public:
        virtual ~INetworkManager() = default;

        virtual void startClient() = 0;

        virtual void connectToServer() = 0;

        virtual std::string receiveMessage() = 0;
        virtual void sendMessage(std::string message) = 0;

    protected:
    private:
};

#endif /* !INETWORKMANAGER_HPP_ */
