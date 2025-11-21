//
// Created by MSI16 on 25-11-11.
//

#include "KWayMerge.h"
#include "TournamentTree.h"

#include <queue>
#include <vector>
#include <memory>
#include <utility>
#include <fstream>
#include <iostream>


KWayMerge::KWayMerge(std::string _inputPath, std::string _outputPath, int _bufferSize, int _k)
    :bufferSize(_bufferSize), reader(_inputPath, 8, _bufferSize), mode(std::ios_base::trunc | std::ios_base::binary), k(_k), writer(std::string(), bufferSize){
    this -> inputPath = std::move(_inputPath);
    this -> outputPath = std::move(_outputPath);
}

std::vector<std::pair<std::string, int>> KWayMerge::orderedString() {
    std::vector<std::pair<std::string, int>> orderedStrings;
    std::vector<int> buffer, output;
    output.reserve(bufferSize);
    std::string path;
    std::ofstream outputFile;
    int threadID, runCnt = 0, runBack = -1;
    TournamentTree<Node> lt(bufferSize);
    auto readFile = [this](std::vector<int>& _buffer, int& id) -> bool {
        int size;
        return reader.getData(id, _buffer, size);
    };
    readFile(buffer, threadID);
    for (int x : buffer) {
        lt.addLeaf(Node(x));
    }
    lt.init();
    auto writeFile = [&](bool close) -> int {
        int sum = 0;
        path = outputPath + "/Ordered_String_" + std::to_string(runCnt) + ".dat";
        if (!outputFile.is_open()) {
            outputFile.open(path, mode);
        }
        for (auto& num : output) {
            outputFile.write(reinterpret_cast<char*>(&num), sizeof(int));
        }
        output.clear();
        if (close && outputFile.is_open()) {
            sum = outputFile.tellp() / sizeof(int);
            outputFile.close();
        }
        return sum;
    };
    while (readFile(buffer, threadID)) {
        for (auto& num : buffer) {
            auto [minNum, minCnt] = lt.getWinner();
            if (minCnt > runCnt) {
                int sum = writeFile(true);
                orderedStrings.emplace_back(path, sum);
                runCnt = minCnt;
            }
            output.push_back(minNum);
            runBack = minNum;
            int newRun = (num < runBack) ? runCnt + 1 : runCnt;
            lt.resetMin(Node(num, newRun));
            if (output.size() == bufferSize) {
                writeFile(false);
            }
        }
        reader.processFinish(threadID);
    }
    while (true) {
        auto [minNum, minCnt] = lt.getWinner();
        if (minNum == INT_MAX) {
            break;
        }
        if (minCnt > runCnt) {
            int num = writeFile(true);
            orderedStrings.emplace_back(path, num);
            runCnt = minCnt;
        }
        output.push_back(minNum);
        lt.resetMin(Node(INT_MAX, INT_MAX));
        if (output.size() == bufferSize) {
            writeFile(false);
        }
    }
    int num = writeFile(true);
    orderedStrings.emplace_back(path, num);
    return orderedStrings;
}

void KWayMerge::run() {
    reader.start();
    merge();
}

void KWayMerge::merge() {
    TournamentTree<int> tt(k);
    std::priority_queue<Run, std::vector<Run>, std::greater<>> huffman;
    std::vector<std::pair<std::string, int>> paths = orderedString();
    int cnt = 0;
    std::vector<std::ifstream> files;
    std::vector<std::shared_ptr<std::vector<int>>> buffers;
    std::vector<int> temp, bufferIndex;
    temp.reserve(bufferSize);
    files.reserve(k);
    buffers.reserve(k);
    bufferIndex.reserve(k);
    for (auto& run : paths) {
        huffman.emplace(run.first, run.second);
    }
    writer.run();
    while (huffman.size() >= k) {
        int tempStringSize = 0;
        temp.clear();
        files.clear();
        buffers.clear();
        bufferIndex.clear();
        for (int i = 0; i < k; i++) {
            std::string p = huffman.top().path; tempStringSize += huffman.top().length; huffman.pop();
            files.emplace_back(p, std::ios::binary);
            buffers.push_back(std::make_shared<std::vector<int>>(bufferSize));
            files[i].read(reinterpret_cast<char*>(buffers[i]->data()), buffers[i]->size() * sizeof(int));
            int realInt =  files[i].gcount() / sizeof(int);
            if(realInt) {
                if (realInt < bufferSize) {
                    buffers[i]->resize(realInt);
                }
                tt.addLeaf(buffers[i]->front());
                bufferIndex.push_back(0);
            } else {
                tt.resetMin(INT_MAX);
                files[i].close();
            }
        }
        std::string output =  outputPath + "/Temp_String_" +  std::to_string(cnt) + ".dat";
        tt.init();
        if (writer.getPath() != output) {
            writer.changePath(output);
        }
        while (true){
            int minNum = tt.getWinner(), minIndex = tt.getWinnerIndex();
            if (minNum == INT_MAX) {
                break;
            }
            temp.push_back(minNum);
            if (temp.size() == bufferSize) {
                writer.readBuffer(temp);
                temp.clear();
            }
            bufferIndex[minIndex]++;
            if (bufferIndex[minIndex] == buffers[minIndex]->size()) {
                files[minIndex].read(reinterpret_cast<char*>(buffers[minIndex]->data()), buffers[minIndex]->size() * sizeof(int));
                int realInt =  files[minIndex].gcount() / sizeof(int);
                if(realInt) {
                    if (realInt < bufferSize) {
                        buffers[minIndex]->resize(realInt);
                    }
                    bufferIndex[minIndex] = 0;
                } else {
                    tt.resetMin(INT_MAX);
                    files[minIndex].close();
                }
            } else {
                tt.resetMin((*buffers[minIndex])[bufferIndex[minIndex]]);
            }
        }
        huffman.emplace(output, tempStringSize);
        writer.readBuffer(temp);
        cnt++;
        tt.clear();
    }
    if (huffman.size() > 1) {
        int tempStringSize = 0;
        temp.clear();
        files.clear();
        buffers.clear();
        bufferIndex.clear();
        int size = huffman.size();
        for (int i = 0; i < size; i++) {
            std::string p = huffman.top().path; tempStringSize += huffman.top().length; huffman.pop();
            files.emplace_back(p, std::ios::binary);
            buffers.push_back(std::make_shared<std::vector<int>>(bufferSize));
            files[i].read(reinterpret_cast<char*>(buffers[i]->data()), buffers[i]->size() * sizeof(int));
            int realInt =  files[i].gcount() / sizeof(int);
            if(realInt) {
                if (realInt < bufferSize) {
                    buffers[i]->resize(realInt);
                }
                tt.addLeaf(buffers[i]->front());
                bufferIndex.push_back(0);
            } else {
                tt.resetMin(INT_MAX);
                files[i].close();
            }
        }
        for (int i = size; i < k; i++) {
            tt.addLeaf(INT_MAX);
        }
        std::string output =  outputPath + "/Temp_String_" +  std::to_string(cnt) + ".dat";
        tt.init();
        if (writer.getPath() != output) {
            writer.changePath(output);
        }
        while (true){
            int minNum = tt.getWinner(), minIndex = tt.getWinnerIndex();
            if (minNum == INT_MAX) {
                break;
            }
            temp.push_back(minNum);
            if (temp.size() == bufferSize) {
                writer.readBuffer(temp);
                temp.clear();
            }
            bufferIndex[minIndex]++;
            if (bufferIndex[minIndex] == buffers[minIndex]->size()) {
                files[minIndex].read(reinterpret_cast<char*>(buffers[minIndex]->data()), buffers[minIndex]->size() * sizeof(int));
                int realInt =  files[minIndex].gcount() / sizeof(int);
                if(realInt) {
                    if (realInt < bufferSize) {
                        buffers[minIndex]->resize(realInt);
                    }
                    bufferIndex[minIndex] = 0;
                } else {
                    tt.resetMin(INT_MAX);
                    files[minIndex].close();
                }
            } else {
                tt.resetMin((*buffers[minIndex])[bufferIndex[minIndex]]);
            }
        }
        huffman.emplace(output, tempStringSize);
        writer.readBuffer(temp);
    }
    writer.exit();
    // std::filesystem::rename(huffman.top().path, outputPath + "/output.dat");
}
