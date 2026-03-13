/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Error
*/

#include "Error.hpp"

Utils::Error::Error(ErrorType type) : _type(type)
{
    typeOfError[UNKNOWN] = "Unknown error";
    typeOfError[INVALID_ARGUMENTS] = "Invalid arguments";
    typeOfError[INVALID_PORT] = "Invalid port";
    typeOfError[INVALID_MACHINE] = "Invalid machine";
    typeOfError[PARSING_ERROR] = "Parsing error";
}

Utils::Error::~Error() {}

const char *Utils::Error::what() const noexcept {
    return typeOfError.at(_type).c_str();
}