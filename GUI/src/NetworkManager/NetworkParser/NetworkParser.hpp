/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** NetworkParser
*/

#ifndef NETWORKPARSER_HPP_
#define NETWORKPARSER_HPP_

// #include <string>
// #include <vector>
// #include <sstream>

// #include <string>
// #include <vector>
// #include <sstream>
// #include <optional>
// #include <tuple>
// #include <regex>

#include <string>
#include <unordered_map>
#include <functional>
#include <optional>
#include <variant>

#include "../../Game/GameData/GameData.hpp"

class NetworkParser {
    public:    
        NetworkParser(GameData &gameData);
        ~NetworkParser() = default;
    
        void parse(const std::string &message);
    
    protected:
    private:
        using ParserFunction = std::function<void(const std::string &)>;
        std::unordered_map<std::string, ParserFunction> parsers;

        GameData &_gameData;
    
        void initParsers();
        
        void parseSGT(const std::string &msg);
        void parseMSZ(const std::string &msg);
        void parsePNW(const std::string &msg);
        void parseBCT(const std::string &msg);
        void parseTNA(const std::string &msg);
        void parsePPO(const std::string &msg);
        void parsePLV(const std::string &msg);
        void parsePIN(const std::string &msg);
        void parsePEX(const std::string &msg);
        void parsePBC(const std::string &msg);
        void parsePIC(const std::string &msg);
        void parsePIE(const std::string &msg);
        void parsePFK(const std::string &msg);
        void parsePDR(const std::string &msg);
        void parsePGT(const std::string &msg);
        void parsePDI(const std::string &msg);
        void parseENW(const std::string &msg);
        void parseEBO(const std::string &msg);
        void parseEDI(const std::string &msg);
        void parseSST(const std::string &msg);
        void parseSEG(const std::string &msg);
        void parseSMG(const std::string &msg);
        void parseSUC(const std::string &msg);
        void parseSBP(const std::string &msg);
};

#endif /* !NETWORKPARSER_HPP_ */
