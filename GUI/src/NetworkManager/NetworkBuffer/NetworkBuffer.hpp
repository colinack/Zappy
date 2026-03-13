/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** NetworkBuffer
*/

#ifndef NETWORKBUFFER_HPP_
#define NETWORKBUFFER_HPP_

#include <algorithm>
#include <iostream>
#include <vector>

class NetworkBuffer {
    private:
        std::vector<char> buffer;
        static const size_t MAX_SIZE = 65536;

    public:
        NetworkBuffer();
        ~NetworkBuffer();

        void add_data(const char* data, size_t length);
        std::vector<std::string> extract_messages();
        bool has_data() const;
};

#endif /* !NETWORKBUFFER_HPP_ */
