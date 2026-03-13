/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Error
*/

#ifndef ERROR_HPP_
#define ERROR_HPP_
#include <iostream>
#include <exception>
#include <vector>
#include <map>
#include "../Enums.hpp"

namespace Utils {
    class Error : public std::exception {
        public:
            explicit Error (ErrorType type);
            ~Error();
            const char *what() const noexcept override;
        private:
            std::map<ErrorType, std::string> typeOfError;
            ErrorType _type;
        protected:
    };
}

#endif /* !ERROR_HPP_ */