/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** NetworkParser
*/

#include "NetworkParser.hpp"
#include <iostream>
#include <sstream>

NetworkParser::NetworkParser(GameData &gameData)
    : _gameData(gameData) {
    initParsers();
}

void NetworkParser::initParsers() {
    parsers["sgt"] = [this](const std::string &msg) { parseSGT(msg); };
    parsers["msz"] = [this](const std::string &msg) { parseMSZ(msg); };
    parsers["pnw"] = [this](const std::string &msg) { parsePNW(msg); };
    parsers["bct"] = [this](const std::string &msg) { parseBCT(msg); };
    parsers["tna"] = [this](const std::string &msg) { parseTNA(msg); };
    parsers["ppo"] = [this](const std::string &msg) { parsePPO(msg); };
    parsers["plv"] = [this](const std::string &msg) { parsePLV(msg); };
    parsers["pin"] = [this](const std::string &msg) { parsePIN(msg); };
    parsers["pex"] = [this](const std::string &msg) { parsePEX(msg); };
    parsers["pbc"] = [this](const std::string &msg) { parsePBC(msg); };
    parsers["pic"] = [this](const std::string &msg) { parsePIC(msg); };
    parsers["pie"] = [this](const std::string &msg) { parsePIE(msg); };
    parsers["pfk"] = [this](const std::string &msg) { parsePFK(msg); };
    parsers["pdr"] = [this](const std::string &msg) { parsePDR(msg); };
    parsers["pgt"] = [this](const std::string &msg) { parsePGT(msg); };
    parsers["pdi"] = [this](const std::string &msg) { parsePDI(msg); };
    parsers["enw"] = [this](const std::string &msg) { parseENW(msg); };
    parsers["ebo"] = [this](const std::string &msg) { parseEBO(msg); };
    parsers["edi"] = [this](const std::string &msg) { parseEDI(msg); };
    parsers["sst"] = [this](const std::string &msg) { parseSST(msg); };
    parsers["seg"] = [this](const std::string &msg) { parseSEG(msg); };
    parsers["smg"] = [this](const std::string &msg) { parseSMG(msg); };
    parsers["suc"] = [this](const std::string &msg) { parseSUC(msg); };
    parsers["sbp"] = [this](const std::string &msg) { parseSBP(msg); };
}

void NetworkParser::parse(const std::string &message) {
    std::istringstream iss(message);
    std::string command;
    iss >> command;

    auto it = parsers.find(command);
    if (it != parsers.end()) {
        it->second(message);
    } else {
        std::cerr << "Unknown command: " << command << std::endl;
    }
}

void NetworkParser::parseSGT(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    int timeUnit;

    if (iss >> cmd >> timeUnit && cmd == "sgt" && iss.eof()) {
        // std::cout << "[SGT] Time unit = " << timeUnit << std::endl;
        _gameData.setTimeUnit(timeUnit);
    } else {
        std::cerr << "[SGT] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseMSZ(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    int x, y;
    if (iss >> cmd >> x >> y && cmd == "msz" && iss.eof()) {
        // std::cout << "[MSZ] Map size = (" << x << ", " << y << ")" << std::endl;
        _gameData.setMapSize(x, y);
    } else {
        std::cerr << "[MSZ] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePNW(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    int x, y, orientation, level;
    std::string id;
    std::string teamName;

    if (iss >> cmd >> id >> x >> y >> orientation >> level >> teamName && cmd == "pnw" && iss.eof()) {
        // std::cout << "[PNW] Player " << id << " at (" << x << "," << y << ") "
        //           << "orientation: " << orientation << ", level: " << level << ", teamName: " << teamName << std::endl;
        _gameData.createNewPlayer(id, x, y, orientation, level, teamName);
    } else {
        std::cerr << "[PNW] Invalid format: " << msg << std::endl;
    }
}


void NetworkParser::parseBCT(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    int x, y, q0, q1, q2, q3, q4, q5, q6;
    
    if (iss >> cmd >> x >> y >> q0 >> q1 >> q2 >> q3 >> q4 >> q5 >> q6 && cmd == "bct" && iss.eof()) {
        // std::cout << "[BCT] Tile (" << x << "," << y << ") resources: ["
        //           << q0 << "," << q1 << "," << q2 << "," << q3 << "," << q4 << "," << q5 << "," << q6 << "]" << std::endl;
        _gameData.setTileContent(x, y, q0, q1, q2, q3, q4, q5, q6);
    } else {
        std::cerr << "[BCT] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseTNA(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string teamName;
    
    if (iss >> cmd >> teamName && cmd == "tna" && iss.eof()) {
        // std::cout << "[TNA] Team name: " << teamName << std::endl;
        _gameData.addTeam(teamName);
    } else {
        std::cerr << "[TNA] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePPO(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string playerId;
    int x, y, orientation;
    
    if (iss >> cmd >> playerId >> x >> y >> orientation && cmd == "ppo" && iss.eof()) {
        // std::cout << "[PPO] Player " << playerId << " position: (" << x << "," << y << ") orientation: " << orientation << std::endl;
        _gameData.updatePlayerPosition(playerId, x, y, orientation);
    } else {
        std::cerr << "[PPO] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePLV(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string playerId;
    int level;
    
    if (iss >> cmd >> playerId >> level && cmd == "plv" && iss.eof()) {
        // std::cout << "[PLV] Player " << playerId << " level: " << level << std::endl;
        _gameData.updatePlayerLevel(playerId, level);
    } else {
        std::cerr << "[PLV] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePIN(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string playerId;
    int x, y, q0, q1, q2, q3, q4, q5, q6;
    
    if (iss >> cmd >> playerId >> x >> y >> q0 >> q1 >> q2 >> q3 >> q4 >> q5 >> q6 && cmd == "pin" && iss.eof()) {
        // std::cout << "[PIN] Player " << playerId << " inventory at (" << x << "," << y << "): ["
        //           << q0 << "," << q1 << "," << q2 << "," << q3 << "," << q4 << "," << q5 << "," << q6 << "]" << std::endl;
        _gameData.updatePlayerInventory(playerId, x, y, q0, q1, q2, q3, q4, q5, q6);
    } else {
        std::cerr << "[PIN] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePEX(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string playerId;
    
    if (iss >> cmd >> playerId && cmd == "pex" && iss.eof()) {
        // std::cout << "[PEX] Player " << playerId << " expelled" << std::endl;
        _gameData.playerExpulsed(playerId);
    } else {
        std::cerr << "[PEX] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePBC(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string playerId;
    std::string message;
    
    if (iss >> cmd >> playerId) {
        std::getline(iss, message);
        if (!message.empty() && message[0] == ' ') {
            message = message.substr(1);
        }
        
        if (cmd == "pbc") {
            // std::cout << "[PBC] Player " << playerId << " broadcast: " << message << std::endl;
            _gameData.playerBroadcast(playerId, message);
        } else {
            std::cerr << "[PBC] Invalid format: " << msg << std::endl;
        }
    } else {
        std::cerr << "[PBC] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePIC(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    int x, y, level;
    std::vector<std::string> playerIds;
    
    if (iss >> cmd >> x >> y >> level && cmd == "pic") {
        std::string playerId;
        while (iss >> playerId) {
            playerIds.push_back(playerId);
        }
        
        // std::cout << "[PIC] Incantation started at (" << x << "," << y << ") level " << level << " with players: ";
        // std::cout << std::endl;
        
        _gameData.startIncantation(x, y, level, playerIds);
    } else {
        std::cerr << "[PIC] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePIE(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    int x, y;
    int result;
    
    if (iss >> cmd >> x >> y >> result && cmd == "pie" && iss.eof()) {
        // std::cout << "[PIE] Incantation ended at (" << x << "," << y << ") result: " << result << std::endl;
        _gameData.endIncantation(x, y, result);
    } else {
        std::cerr << "[PIE] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePFK(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string playerId;
    
    if (iss >> cmd >> playerId && cmd == "pfk" && iss.eof()) {
        // std::cout << "[PFK] Player " << playerId << " laid an egg" << std::endl;
        // _gameData.playerLayEgg(playerId);
    } else {
        std::cerr << "[PFK] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePDR(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string playerId;
    int resourceNumber;
    
    if (iss >> cmd >> playerId >> resourceNumber && cmd == "pdr" && iss.eof()) {
        // std::cout << "[PDR] Player " << playerId << " dropped resource " << resourceNumber << std::endl;
        _gameData.playerDropResource(playerId, resourceNumber);
    } else {
        std::cerr << "[PDR] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePGT(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string playerId;
    int resourceNumber;
    
    if (iss >> cmd >> playerId >> resourceNumber && cmd == "pgt" && iss.eof()) {
        // std::cout << "[PGT] Player " << playerId << " collected resource " << resourceNumber << std::endl;
        _gameData.playerCollectResource(playerId, resourceNumber);
    } else {
        std::cerr << "[PGT] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parsePDI(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string playerId;
    
    if (iss >> cmd >> playerId && cmd == "pdi" && iss.eof()) {
        // std::cout << "[PDI] Player " << playerId << " died" << std::endl;
        _gameData.playerDeath(playerId);
    } else {
        std::cerr << "[PDI] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseENW(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string eggId;
    std::string playerId;
    int x, y;
    
    if (iss >> cmd >> eggId >> playerId >> x >> y && cmd == "enw" && iss.eof()) {
        // std::cout << "[ENW] Egg " << eggId << " laid by player " << playerId << " at (" << x << "," << y << ")" << std::endl;
        _gameData.createEgg(eggId, x, y, playerId);
    } else {
        std::cerr << "[ENW] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseEBO(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string eggId;
    
    if (iss >> cmd >> eggId && cmd == "ebo" && iss.eof()) {
        // std::cout << "[EBO] Player connected from egg " << eggId << std::endl;
        _gameData.eggHatched(eggId);
    } else {
        std::cerr << "[EBO] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseEDI(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string eggId;
    
    if (iss >> cmd >> eggId && cmd == "edi" && iss.eof()) {
        // std::cout << "[EDI] Egg " << eggId << " died" << std::endl;
        _gameData.eggDeath(eggId);
    } else {
        std::cerr << "[EDI] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseSST(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    int timeUnit;
    
    if (iss >> cmd >> timeUnit && cmd == "sst" && iss.eof()) {
        // std::cout << "[SST] Time unit modified to: " << timeUnit << std::endl;
        _gameData.setTimeUnit(timeUnit);
    } else {
        std::cerr << "[SST] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseSEG(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string teamName;
    
    if (iss >> cmd >> teamName && cmd == "seg" && iss.eof()) {
        // std::cout << "[SEG] End of game - Team " << teamName << " won!" << std::endl;
        _gameData.endGame(teamName);
    } else {
        std::cerr << "[SEG] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseSMG(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    std::string message;
    
    if (iss >> cmd) {
        std::getline(iss, message);
        if (!message.empty() && message[0] == ' ') {
            message = message.substr(1);
        }
        
        if (cmd == "smg") {
            // std::cout << "[SMG] Server message: " << message << std::endl;
            _gameData.serverMessage(message);
        } else {
            std::cerr << "[SMG] Invalid format: " << msg << std::endl;
        }
    } else {
        std::cerr << "[SMG] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseSUC(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    
    if (iss >> cmd && cmd == "suc" && iss.eof()) {
        // std::cout << "[SUC] Unknown command" << std::endl;
        // ?
    } else {
        std::cerr << "[SUC] Invalid format: " << msg << std::endl;
    }
}

void NetworkParser::parseSBP(const std::string &msg) {
    std::istringstream iss(msg);
    std::string cmd;
    
    if (iss >> cmd && cmd == "sbp" && iss.eof()) {
        // std::cout << "[SBP] Command parameter error" << std::endl;
        // ?
    } else {
        std::cerr << "[SBP] Invalid format: " << msg << std::endl;
    }
}