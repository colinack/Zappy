/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Menu
*/

#ifndef MENU_HPP_
#define MENU_HPP_

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "../Utils/Parser/Parser.hpp"

class Menu {
    public:
        Menu(sf::RenderWindow& _window);
        ~Menu();

        void handleEvent(sf::Event& event);
        void draw();

        bool isPlayClicked() const;
        std::string getIp() const;
        std::string getPort() const;
        bool checkPort(const std::string& port);
        bool checkHostname(const std::string& hostname);
        void checkInputs();

        void enterIP(char entered);
        void enterPort(char entered);

    private:
        sf::RenderWindow& _window;

        sf::Font _font;
        sf::Text _title;

        sf::RectangleShape _ipBox;
        sf::Text _ipText;
        std::string _ip;
        bool _ipActive = false;

        sf::RectangleShape _portBox;
        sf::Text _portText;
        std::string _port;
        bool _portActive = false;

        sf::RectangleShape _playButton;
        sf::Text _playText;

        sf::Text _errorText;
        std::string _errorMessage;

        bool _playClicked = false;
};

#endif /* !MENU_HPP_ */
