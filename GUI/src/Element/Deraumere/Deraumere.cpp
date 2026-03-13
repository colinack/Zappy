/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Deraumere
*/

#include "Deraumere.hpp"

Deraumere::Deraumere()
{
    _texture = &TextureFactory::getInstance().getTexture("deraumere");
    _type = ElementType::DERAUMERE;
}

Deraumere::~Deraumere()
{
}
