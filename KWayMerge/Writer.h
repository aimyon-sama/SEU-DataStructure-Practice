//
// Created by MSI16 on 25-11-11.
//

#ifndef WRITER_H
#define WRITER_H

#include<mutex>
#include<vector>
#include<thread>
#include<memory>
#include<fstream>
#include<condition_variable>


class Writer {
private:
    struct Buffer {
        std::vector<int> buffer;
        bool dataReady, canRead;
        explicit Buffer(int bufferSize) :dataReady(false), canRead(true) {
            buffer.reserve(bufferSize);
        }
    };
    std::vector<Buffer> buffers;
    int readID, writeID;
    std::mutex bufferMutex;
    std::condition_variable canRead;
    std::condition_variable canWrite;
    std::string path;
    std::thread writerThread;
    std::ofstream outputFile;
    std::ios_base::openmode openMode;
    std::atomic<bool> stop;
    int bufferSize;
    void writeBuffer();
public:
    Writer(std::string _path, int _bufferSize);
    ~Writer();
    void readBuffer(std::vector<int>& data);
    void exit();
    void run();
    void changePath(std::string _path);
    std::string getPath();
};

#endif //WRITER_H
