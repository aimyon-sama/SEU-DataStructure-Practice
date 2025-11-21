//
// Created by MSI16 on 25-11-11.
//

#include "Writer.h"

#include <iostream>

Writer::Writer(std::string _path, int _bufferSize)
    :path(std::move(_path)), bufferSize(_bufferSize), openMode(std::ios::binary | std::ios::trunc), readID(0), writeID(0), stop(false),
     buffers{Buffer(_bufferSize), Buffer(_bufferSize)}{
}

Writer::~Writer() {
    if (writerThread.joinable()) {
        writerThread.join();
    }
}

void Writer::readBuffer(std::vector<int>& data) {
    std::unique_lock<std::mutex> lock(bufferMutex);
    canRead.wait(lock, [this]() {
        return buffers[readID].canRead || stop;
    });
    if (stop) {
        return;
    }
    buffers[readID].buffer.assign(data.begin(), data.end());
    buffers[readID].dataReady = true;
    buffers[readID].canRead = false;
    readID = 1 - readID;
    canWrite.notify_all();
}

void Writer::writeBuffer() {
    while (!stop) {
        std::unique_lock<std::mutex> lock(bufferMutex);
        canWrite.wait(lock, [this]() {
            return buffers[writeID].dataReady || stop;
        });
        if (stop) {
            return;
        }
        if (!outputFile.is_open()) {
            outputFile.open(path, openMode);
        }
        outputFile.write(reinterpret_cast<char*>(buffers[writeID].buffer.data()), buffers[writeID].buffer.size() * sizeof(int));
        outputFile.flush();
        buffers[writeID].dataReady = false;
        buffers[writeID].canRead = true;
        writeID = 1 - writeID;
        canRead.notify_all();
    }
}

void Writer::exit() {
    stop.store(true);
    canWrite.notify_all();
}

void Writer::run() {
    writerThread = std::thread(&Writer::writeBuffer, this);
}

void Writer::changePath(std::string _path) {
    std::unique_lock<std::mutex> lock(bufferMutex);
    if (outputFile.is_open()) {
        outputFile.close();
    }
    path = std::move(_path);
}

std::string Writer::getPath() {
    return path;
}
