/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Menu
*/

#include "Menu.hpp"

Menu::Menu(sf::RenderWindow& window) : _window(window)
{
    _font.loadFromFile("./GUI/Assets/Fonts/MicrosoftWin1.ttf");

    _title.setFont(_font);
    _title.setString("Zappy");
    _title.setCharacterSize(50);
    _title.setFillColor(sf::Color::White);
    _title.setPosition(100, 50);

    // champ IP
    _ipBox.setSize({200, 40});
    _ipBox.setPosition(100, 150);
    _ipBox.setFillColor(sf::Color(100, 100, 100));

    _ipText.setFont(_font);
    _ipText.setString("Enter IP...");
    _ipText.setCharacterSize(20);
    _ipText.setFillColor(sf::Color::White);
    _ipText.setPosition(110, 155);

    // champ Port
    _portBox.setSize({200, 40});
    _portBox.setPosition(100, 210);
    _portBox.setFillColor(sf::Color(100, 100, 100));

    _portText.setFont(_font);
    _portText.setString("Enter Port...");
    _portText.setCharacterSize(20);
    _portText.setFillColor(sf::Color::White);
    _portText.setPosition(110, 215);

    // bouton Play
    _playButton.setSize({100, 40});
    _playButton.setPosition(100, 270);
    _playButton.setFillColor(sf::Color::Green);

    _playText.setFont(_font);
    _playText.setString("Play");
    _playText.setCharacterSize(24);
    _playText.setFillColor(sf::Color::Black);
    _playText.setPosition(125, 275);

    // error message
    _errorText.setFont(_font);
    _errorText.setString("");
    _errorText.setCharacterSize(18);
    _errorText.setFillColor(sf::Color::Red);
    _errorText.setPosition(100, 330);

}

Menu::~Menu()
{
}

bool Menu::isPlayClicked() const { return _playClicked; }
std::string Menu::getIp() const { return _ip; }
std::string Menu::getPort() const { return _port; }

void Menu::checkInputs()
{
    if (!checkHostname(_ip)) {
        _errorMessage = "Adresse IP invalide !";
        _errorText.setString(_errorMessage);
        _playClicked = false;
    } else if (!checkPort(_port)) {
        _errorMessage = "Port invalide (1024-65535) !";
        _errorText.setString(_errorMessage);
        _playClicked = false;
    } else {
        _errorMessage = "";
        _errorText.setString("");
        _playClicked = true;
    }
}

void Menu::enterIP(char entered)
{
    if (entered == 8 && !_ip.empty()) {
        _ip.pop_back();
    } else if (std::isprint(entered)) {
        sf::Text tempText(_ip + entered, _font, _ipText.getCharacterSize());
        if (tempText.getLocalBounds().width < _ipBox.getSize().x - 10) {
            _ip += entered;
        }
    }
    _ipText.setString(_ip);
}

void Menu::enterPort(char entered)
{
    if (entered == 8 && !_port.empty()) {
        _port.pop_back();
    } else if (std::isdigit(entered)) {
        sf::Text tempText(_port + entered, _font, _portText.getCharacterSize());
        if (tempText.getLocalBounds().width < _portBox.getSize().x - 10) {
            _port += entered;
        }
    }
    _portText.setString(_port);
}

void Menu::handleEvent(sf::Event& event)
{
    if (event.type == sf::Event::MouseButtonPressed) {
        auto mousePos = sf::Mouse::getPosition(_window);
        if (_ipBox.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
            _ipActive = true;
            _portActive = false;
            if (_ip.empty()) _ipText.setString("");
        } else if (_portBox.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
            _portActive = true;
            _ipActive = false;
            if (_port.empty()) _portText.setString("");
        } else if (_playButton.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
            checkInputs();
        } else {
            _ipActive = false;
            _portActive = false;
        }
    }
    if (event.type == sf::Event::TextEntered) {
        if (event.text.unicode < 128) {
            char entered = static_cast<char>(event.text.unicode);
            if (_ipActive)
                enterIP(entered);
            else if (_portActive)
                enterPort(entered);
        }
    }
}

void Menu::draw()
{
    _window.draw(_title);

    _window.draw(_ipBox);
    _window.draw(_ipText);

    _window.draw(_portBox);
    _window.draw(_portText);

    _window.draw(_playButton);
    _window.draw(_playText);

    if (!_errorMessage.empty())
        _window.draw(_errorText);
}

bool Menu::checkPort(const std::string& port)
{
    try {
        int value = std::stoi(port);
        return value >= MIN_PORT && value <= MAX_PORT;
    } catch (...) {
        return false;
    }
}

bool Menu::checkHostname(const std::string& hostname)
{
    std::regex pattern("^[a-zA-Z0-9.]+$");
    return std::regex_match(hostname, pattern);
}
