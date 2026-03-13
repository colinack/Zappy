/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** ElementFactory
*/

#ifndef ELEMENTFACTORY_HPP_
#define ELEMENTFACTORY_HPP_

#include "../Food/Food.hpp"
#include "../Deraumere/Deraumere.hpp"
#include "../Linemate/Linemate.hpp"
#include "../Mendiane/Mendiane.hpp"
#include "../Phiras/Phiras.hpp"
#include "../Sibur/Sibur.hpp"
#include "../Thystame/Thystame.hpp"

class ElementFactory {
    public:
        ElementFactory();
        ~ElementFactory();
        std::shared_ptr<AElement> createElement(std::string type);

    private:
};

#endif /* !ELEMENTFACTORY_HPP_ */
