/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** NetworkBuffer
*/

#include "NetworkBuffer.hpp"

NetworkBuffer::NetworkBuffer() {
}

NetworkBuffer::~NetworkBuffer() {
}

void NetworkBuffer::add_data(const char* data, size_t length) {

    if (buffer.size() + length > MAX_SIZE) {
        throw std::runtime_error("Buffer overflow");
    }
    buffer.insert(buffer.end(), data, data + length);
}

std::vector<std::string> NetworkBuffer::extract_messages() {
    std::vector<std::string> messages;
    auto it = std::find(buffer.begin(), buffer.end(), '\n');
    
    while (it != buffer.end()) {
        std::string msg(buffer.begin(), it);
        messages.push_back(msg);

        buffer.erase(buffer.begin(), it + 1);
        it = std::find(buffer.begin(), buffer.end(), '\n');
    }
    
    return messages;
}

bool NetworkBuffer::has_data() const {
    return !buffer.empty();
}