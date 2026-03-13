/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** CommandQueue
*/

#include "CommandQueue.hpp"

template<typename T>
CommandQueue<T>::CommandQueue() {}

template<typename T>
void CommandQueue<T>::push(const T& item) {
    std::lock_guard<std::mutex> lock(_mutex);

    _queue.push(item);
    _cond.notify_one();
}

template<typename T>
std::optional<T> CommandQueue<T>::pop() {
    std::lock_guard<std::mutex> lock(_mutex);

    if (_queue.empty())
        return std::nullopt;

    T item = _queue.front();
    _queue.pop();
    return item;
}

template<typename T>
T CommandQueue<T>::waitAndPop() {
    std::unique_lock<std::mutex> lock(_mutex);

    _cond.wait(lock, [this]{ return !_queue.empty(); });
    T item = _queue.front();
    _queue.pop();
    return item;
}

template<typename T>
bool CommandQueue<T>::empty() const {
    std::lock_guard<std::mutex> lock(_mutex);

    return _queue.empty();
}