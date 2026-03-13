/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** CommandLog
*/

#ifndef COMMANDLOG_HPP_
#define COMMANDLOG_HPP_

#include <iostream>
#include <string>
#include <deque>
#include <SFML/Graphics.hpp>

class CommandLog {
    public:
        CommandLog(size_t maxSize = 45);
        ~CommandLog() = default;

        void addCommand(const std::string& command);
        std::deque<std::string>& getCommands();
        const sf::Font& getFont() const;

    protected:
    private:
        size_t _maxSize;
        std::deque<std::string> _commands;
        sf::Font _font;
        float _lineSpacing = 16.0f;
};

#endif /* !COMMANDLOG_HPP_ */
