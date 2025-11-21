//
// Created by MSI16 on 25-11-11.
//
#include "BufferPool.h"

#include <iostream>

BufferPool::BufferPool(int _bufferSize, int _poolSize)
    :bufferSize(_bufferSize),poolSize(_poolSize){
    for (int i = 0; i < poolSize; i++) {
        auto _buffer = std::make_shared<std::vector<int>>(bufferSize);
        available.push(_buffer);
    }
}

std::shared_ptr<std::vector<int>> BufferPool::getBuffer() {
    std::unique_lock<std::mutex> lock(mtx);
    hasBuffer.wait(lock, [this](){return !available.empty();});
    auto buffer = available.front();
    available.pop();
    processed.insert(buffer);
    return buffer;
}

void BufferPool::release(std::shared_ptr<std::vector<int>> buffer) {
    if (buffer == nullptr) {
        std::cerr << "Release Null Pointer" << std::endl;
    }
    std::unique_lock<std::mutex> lock(mtx);
    if (processed.find(buffer) != processed.end()) {
        processed.erase(buffer);
        available.push(buffer);
        hasBuffer.notify_one();
    } else {
        std::cerr << "Release Failed" << std::endl;
    }
}
