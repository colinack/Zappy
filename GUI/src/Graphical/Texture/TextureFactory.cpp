/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Texture
*/

#include "TextureFactory.hpp"

TextureFactory& TextureFactory::getInstance()
{
    static TextureFactory instance;
    return instance;
}

const sf::Texture& TextureFactory::getTexture(const std::string& name)
{
    return _textures.at(name);
}

const sf::SoundBuffer& TextureFactory::getSoundBuffer(const std::string &name){
    return _soundBuffer.at(name);
}

void TextureFactory::loadAll()
{
    // egg
    _textures["egg"].loadFromFile("./GUI/Assets/Images/single_egg.png");

    // player
    _textures["collecting_left"].loadFromFile("./GUI/Assets/Images/collecting_left.png");
    _textures["collecting_right"].loadFromFile("./GUI/Assets/Images/collecting_right.png");
    _textures["idle_left"].loadFromFile("./GUI/Assets/Images/idle_front_left.png");
    _textures["idle_right"].loadFromFile("./GUI/Assets/Images/idle_front_left.png");
    _textures["incanting_left"].loadFromFile("./GUI/Assets/Images/talkingFrog_left.png");
    _textures["incanting_right"].loadFromFile("./GUI/Assets/Images/talkingFrog_right.png");
    _textures["rip"].loadFromFile("./GUI/Assets/Images/rip.png");

    // elements
    _textures["apple"].loadFromFile("./GUI/Assets/Images/fruit_apple.png");
    _textures["banana"].loadFromFile("./GUI/Assets/Images/fruit_banana.png");
    _textures["watermelon"].loadFromFile("./GUI/Assets/Images/fruit_watermelon_slice.png");
    _textures["deraumere"].loadFromFile("./GUI/Assets/Images/deraumere.png");
    _textures["linemate"].loadFromFile("./GUI/Assets/Images/linemate.png");
    _textures["mendiane"].loadFromFile("./GUI/Assets/Images/mendiane.png");
    _textures["phiras"].loadFromFile("./GUI/Assets/Images/phiras.png");
    _textures["sibur"].loadFromFile("./GUI/Assets/Images/sibur.png");
    _textures["thystame"].loadFromFile("./GUI/Assets/Images/thystame.png");

    // sfx
    _soundBuffer["death"].loadFromFile("./GUI/Assets/Sounds/death.wav");
    _soundBuffer["voice"].loadFromFile("./GUI/Assets/Sounds/ACvoice.wav");
}
