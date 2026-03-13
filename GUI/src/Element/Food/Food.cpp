/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Food
*/

#include "Food.hpp"

Food::Food()
{
    _scale = 1.5f;
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 3);
    int random = dist(rng);
    if (random == 1)
        _texture  = &TextureFactory::getInstance().getTexture("banana");
    else if (random == 2)
        _texture  = &TextureFactory::getInstance().getTexture("watermelon");
    else
        _texture  = &TextureFactory::getInstance().getTexture("apple");
    _type = ElementType::FOOD;
}

Food::~Food()
{
}
