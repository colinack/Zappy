/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Enums
*/

#ifndef ENUMS_HPP_
#define ENUMS_HPP_

#define MIN_PORT 1024
#define MAX_PORT 65535

#define ICON_PATH "GUI/Assets/Images/icon.png"
#define ICON_WIDTH 2047
#define ICON_HEIGHT 2047
#define BITS_PER_PIX 32

#define DEFAULT_WIDTH_RESOLUTION 1920
#define DEFAULT_HEIGHT_RESOLUTION 1080

namespace Utils {
    enum ErrorType {
        UNKNOWN,
        INVALID_PORT,
        INVALID_MACHINE,
        INVALID_ARGUMENTS,
        PARSING_ERROR,
    };
}

enum class Direction {
    UP = 1,
    RIGHT = 2,
    DOWN = 3,
    LEFT = 4,
};

enum class GameState {
    MENU,
    GAME,
};

enum class TileType {
    GRASS_FULL,
    GRASS_FULL_ROCKS,
    GRASS_HALF,
    GRASS_HALF_ROCKS,
};

enum class PlayerState {
    ALIVE,
    DEAD,
    INCANTING,
    COLLECTING,
    DROPPING,
    EXPULSED,
};

enum class EggState {
    ALIVE,
    DEAD,
    HATCHED,
};

enum class EntityState{
    ALIVE,
    DEAD,
    HATCHED,
    INCANTING,
    COLLECTING,
    DROPPING,
    EXPULSED
};

enum class PlayerTexture {
    IDLE_FRONT_LEFT,
    IDLE_FRONT_RIGHT,
    IDLE_BACK_LEFT,
    IDLE_BACK_RIGHT,
    INCANTING_LEFT,
    INCANTING_RIGHT
};

enum class ElementType {
    FOOD,
    DERAUMERE,
    LINEMATE,
    MENDIANE,
    PHIRAS,
    SIBUR,
    THYSTAME
};

inline std::string toString(ElementType type) {
    switch (type) {
        case ElementType::FOOD: return "FOOD";
        case ElementType::DERAUMERE: return "DERAUMERE";
        case ElementType::LINEMATE: return "LINEMATE";
        case ElementType::MENDIANE: return "MENDIANE";
        case ElementType::PHIRAS: return "PHIRAS";
        case ElementType::SIBUR: return "SIBUR";
        case ElementType::THYSTAME: return "THYSTAME";
        default: return "UNKNOWN";
    }
}

inline std::string playerStateToString(EntityState state) {
    switch (state) {
        case EntityState::ALIVE: return "ALIVE";
        case EntityState::DEAD: return "DEAD";
        case EntityState::INCANTING: return "INCANTING";
        case EntityState::COLLECTING: return "COLLECTING";
        case EntityState::DROPPING: return "DROPPING";
        case EntityState::EXPULSED: return "EXPULSED";
        case EntityState::HATCHED: return "HATCHED";
        default: return "UNKNNOWN";
    }
}

inline std::string toString(EntityState type) {
    switch (type) {
        case EntityState::ALIVE: return "ALIVE";
        case EntityState::DEAD: return "DEAD";
        case EntityState::HATCHED: return "HATCHED";
        case EntityState::INCANTING: return "INCANTING";
        case EntityState::EXPULSED: return "EXPULSED";
        case EntityState::DROPPING: return "DROPPING";
        case EntityState::COLLECTING: return "COLLECTING";
        default: return "UNKNOWN";
    }
}

#endif /* !ENUMS_HPP_ */
