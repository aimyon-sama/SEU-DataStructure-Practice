//
// Created by MSI16 on 25-11-4.
//

#include <fstream>
#include <iostream>

#include "Reader.h"

using std::ios;
using std::ifstream;

Reader::Reader(const std::string &fileName, int _threadsNum, int _bufferSize)
    :bufferSize(_bufferSize), fileName(fileName), threadsNum(_threadsNum){}

Reader::~Reader() {
    for (auto& rt : readerThreads) {
        if (rt.joinable()) {
            rt.join();
        }
    }
}

void Reader::start() {
    ifstream input(fileName, ios::binary | ios::ate);
    std::streampos size = input.tellg();
    input.close();
    std::streampos each = size / threadsNum;
    for (int i = 0; i < threadsNum; i++) {
        std::streampos begin = each * i, end = (i == threadsNum - 1) ? size : static_cast<std::streampos>(each * (i + 1));
        auto _data = std::make_shared<threadData>(bufferSize, begin, end, i);
        data.push_back(_data);
        readerThreads.emplace_back(&Reader::readerThread, this, _data);
    }
}

bool Reader::getData(int &threadID, std::vector<int> &buffer, int &realSize) {
    std::unique_lock<std::mutex> lock(dataMutex);
    canRead.wait(lock, [this]() {
        int cnt = 0;
        for (auto& d : data) {
            cnt += d -> taskFinished ? 1 : 0;
            if (d -> dataReady && !d -> dataConsumed) {
                return true;
            }
        }
        if (cnt == threadsNum) {
            return true;
        }
        return false;
    });
    int cnt = 0;
    for (auto& d : data) {
        cnt += d -> taskFinished ? 1 : 0;
    }
    if (cnt == threadsNum) {
        return false;
    }
    for (auto& d : data) {
        if (d -> dataReady && !d -> dataConsumed) {
            threadID = d -> threadID;
            buffer = d -> buffer;
            realSize = d ->buffer.size();
            d -> dataConsumed = true;
            d -> dataReady = false;
            canRead.notify_all();
            return true;
        }
    }
    return false;
}

void Reader::processFinish(int threadID) {
    std::unique_lock<std::mutex> lock(dataMutex);
    for (auto& d : data) {
        if (d ->threadID == threadID && d -> dataConsumed) {
            canProcess.notify_all();
            break;
        }
    }
}

void Reader::readerThread(std::shared_ptr<threadData> cur) {
    ifstream input(fileName, ios::binary);
    if (!input.is_open()) {
        std::cerr << "Thread " << cur->threadID << " failed to open file" << std::endl;
        return;
    }
    while (cur -> cur < cur -> end) {
        {
            std::unique_lock<std::mutex> lock(dataMutex);
            canProcess.wait(lock, [&cur, this](){return cur -> dataConsumed;});
        }
        std::streampos remain = cur -> end - cur -> cur;
        size_t readSize = std::min(static_cast<int>(remain / sizeof(int)), bufferSize);
        input.seekg(cur -> cur);
        input.read(reinterpret_cast<char*>(cur -> buffer.data()), readSize * sizeof(int));
        size_t actual = input.gcount();
        cur->cur += actual;
        size_t actualInt = actual / sizeof(int);
        if (actualInt < cur -> buffer.size()) {
            cur->buffer.resize(actualInt);
        }
        {
            std::unique_lock<std::mutex> lock(dataMutex);
            cur -> dataReady = true;
            cur -> dataConsumed = false;
        }
        canRead.notify_one();
    }
    input.close();
    {
        std::unique_lock<std::mutex> lock(dataMutex);
        cur -> taskFinished = true;
    }
    canRead.notify_all();
}
