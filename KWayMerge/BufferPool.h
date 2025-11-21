//
// Created by MSI16 on 25-11-11.
//

#ifndef BUFFERPOOL_H
#define BUFFERPOOL_H

#include <queue>
#include <vector>
#include <mutex>
#include <memory>
#include<unordered_set>
#include <condition_variable>


class BufferPool {
private:
    std::queue<std::shared_ptr<std::vector<int>>> available;
    std::unordered_set<std::shared_ptr<std::vector<int>>> processed;
    int bufferSize, poolSize;
    std::mutex mtx;
    std::condition_variable hasBuffer;
public:
    BufferPool(int _bufferSize, int _poolSize);
    std::shared_ptr<std::vector<int>> getBuffer();
    void release(std::shared_ptr<std::vector<int>> buffer);
};

#endif //BUFFERPOOL_H
