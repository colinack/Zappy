/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Core
*/

#include "Core.hpp"

Core::Core(int port, std::string hostName) 
    : _isRunning(true), _port(port), _hostname(hostName), _commandQueue(std::make_shared<CommandQueue<std::string>>()) {
    // _graphic.setup(DEFAULT_WIDTH_RESOLUTION, DEFAULT_HEIGHT_RESOLUTION);
    // _client = std::make_unique<NetworkManager>(_hostname, _port, _gameData, _isRunning);
}

Core::Core() 
    : _isRunning(true), _commandQueue(std::make_shared<CommandQueue<std::string>>()) {
    // _graphic.setup(DEFAULT_WIDTH_RESOLUTION, DEFAULT_HEIGHT_RESOLUTION);
    // _client = std::make_unique<NetworkManager>(_hostname, _port, _gameData);
}

Core::~Core() {}

int Core::getPort() const {return _port;}

void Core::setPort(int port) {_port = port;}

std::string Core::getHostName() const {return _hostname;}

void Core::setHostName(std::string hostName) {_hostname = hostName;}

Graphical& Core::getGraphical() {return _graphic;}

void Core::handleServerCommunication(void)
{

    _client = std::make_unique<NetworkManager>(_hostname, _port, _commandQueue, _isRunning);

    try {
        _client->startClient();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        _isRunning = false;
        return;
    }
}

void Core::renderGraphics(void)
{
    std::cout << "Launch graphics" << std::endl;
    _graphic.setup(DEFAULT_WIDTH_RESOLUTION, DEFAULT_HEIGHT_RESOLUTION, _commandQueue, _isRunning);
    _graphic.run();
    return;
}

void Core::run() {
 
    std::thread Thread(&Core::handleServerCommunication, this);

    renderGraphics();
    Thread.join();
}
