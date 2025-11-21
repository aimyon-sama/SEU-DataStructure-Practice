//
// Created by MSI16 on 25-11-4.
//

#ifndef READER_H
#define READER_H

#include <mutex>
#include <vector>
#include <string>
#include <thread>
#include <memory>
#include <condition_variable>

class Reader {
private:
    struct threadData {
        std::vector<int> buffer;
        std::streampos start;
        std::streampos end;
        std::streampos cur;
        int threadID;
        bool dataConsumed, dataReady, taskFinished;
        threadData(int bufferSize, std::streampos start, std::streampos end, int id)
            : buffer(bufferSize), start(start), end(end), cur(start), threadID(id), dataConsumed(true), dataReady(false), taskFinished(false)
        {}
    };
    std::vector<std::thread> readerThreads;
    std::vector<std::shared_ptr<threadData>> data;
    std::string fileName;
    int bufferSize;
    int threadsNum;
    std::mutex dataMutex;
    std::condition_variable canProcess;
    std::condition_variable canRead;
    void readerThread(std::shared_ptr<threadData> cur);
public:
    Reader(const std::string& fileName, int _threadsNum, int _bufferSize);
    ~Reader();
    void start();
    bool getData(int& threadID, std::vector<int>& buffer, int& realSize);
    void processFinish(int threadID);
};


#endif //READER_H
