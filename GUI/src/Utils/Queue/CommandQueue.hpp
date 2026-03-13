/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** CommandQueue
*/

#ifndef COMMANDQUEUE_HPP_
#define COMMANDQUEUE_HPP_

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>

template<typename T>
class CommandQueue {
    public:
        CommandQueue() = default;

        void push(const T& item)  {
            std::lock_guard<std::mutex> lock(_mutex);
        
            _queue.push(item);
            _cond.notify_one();
        }

        std::optional<T> pop() {
            std::lock_guard<std::mutex> lock(_mutex);
        
            if (_queue.empty())
                return std::nullopt;
        
            T item = _queue.front();
            _queue.pop();
            return item;
        }
    
        T waitAndPop() {
            std::unique_lock<std::mutex> lock(_mutex);
        
            _cond.wait(lock, [this]{ return !_queue.empty(); });
            T item = _queue.front();
            _queue.pop();
            return item;
        }

        bool empty() const  {
            std::lock_guard<std::mutex> lock(_mutex);
        
            return _queue.empty();
        }

    protected:
    private:
        std::queue<T> _queue;
        mutable std::mutex _mutex;
        std::condition_variable _cond;
};

#endif /* !COMMANDQUEUE_HPP_ */
