/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** CommandLog
*/

#include "CommandLog.hpp"

CommandLog::CommandLog(size_t maxSize)
    : _maxSize(maxSize) {

    if (!_font.loadFromFile("./GUI/Assets/Fonts/MicrosoftWin1.ttf")) {
        throw std::runtime_error("Erreur chargement font");
    }
}

void CommandLog::addCommand(const std::string& command) {
    if (_commands.size() >= _maxSize)
        _commands.pop_front();

    _commands.push_back(command);
}

std::deque<std::string> &CommandLog::getCommands() {
    return _commands;
}

const sf::Font &CommandLog::getFont() const {
    return _font;
}