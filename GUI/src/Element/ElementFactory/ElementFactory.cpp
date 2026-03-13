/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** ElementFactory
*/

#include "ElementFactory.hpp"

ElementFactory::ElementFactory()
{
}

ElementFactory::~ElementFactory()
{
}

std::shared_ptr<AElement> ElementFactory::createElement(std::string type)
{
    if (type == "food")
        return std::make_shared<Food>();
    else if (type == "deraumere")
        return std::make_shared<Deraumere>();
    else if (type == "linemate")
        return std::make_shared<Linemate>();
    else if (type == "mendiane")
        return std::make_shared<Mendiane>();
    else if (type == "phiras")
        return std::make_shared<Phiras>();
    else if (type == "sibur")
        return std::make_shared<Sibur>();
    else if (type == "thystame")
        return std::make_shared<Thystame>();
    else
        return nullptr;
}
