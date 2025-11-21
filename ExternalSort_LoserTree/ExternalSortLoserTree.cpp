//
// Created by MSI16 on 25-11-2.
//

#include <queue>
#include <utility>
#include <fstream>
#include <iostream>
#include <filesystem>

#include "tools/tool.h"


#include "LoserTree.h"
#include "ExternalSortLoserTree.h"

ExternalSortLoserTree::ExternalSortLoserTree(std::string _inputPath, std::string _outputPath, int _bufferSize)
    :bufferSize(_bufferSize), reader(_inputPath, 2, _bufferSize), mode(std::ios_base::trunc | std::ios_base::binary) {
    this -> inputPath = std::move(_inputPath);
    this -> outputPath = std::move(_outputPath);
}

bool ExternalSortLoserTree::readFile(std::vector<int>& data, int& threadID) {
    int realSize;
    return reader.getData(threadID, data, realSize);
}

std::vector<std::pair<std::string, int>> ExternalSortLoserTree::orderedString() {
    std::vector<std::pair<std::string, int>> orderedStrings;
    std::vector<int> buffer, output;
    output.reserve(bufferSize);
    std::string path;
    std::ofstream outputFile;
    int threadID, runCnt = 0, runBack = -1;
    readFile(buffer, threadID);
    LoserTree lt(buffer);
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
            int minNum = lt.getWinner(), minCnt = lt.getWinnerRunCnt();
            if (minCnt > runCnt) {
                int sum = writeFile(true);
                orderedStrings.emplace_back(path, sum);
                runCnt = minCnt;
            }
            output.push_back(minNum);
            int newRun = (num < runBack) ? runCnt + 1 : runCnt;
            lt.resetMin(num, newRun);
            runBack = minNum;
            if (output.size() == bufferSize) {
                writeFile(false);
            }
        }
        reader.processFinish(threadID);
    }
    while (true) {
        int minNum = lt.getWinner(), minCnt = lt.getWinnerRunCnt();
        if (minNum == INT_MAX) {
            break;
        }
        if (minCnt > runCnt) {
            int sum = writeFile(true);
            orderedStrings.emplace_back(path, sum);
            runCnt = minCnt;
        }
        output.push_back(minNum);
        lt.resetMin(INT_MAX, INT_MAX);
        if (output.size() == bufferSize) {
            writeFile(false);
        }
    }
    int sum = writeFile(true);
    orderedStrings.emplace_back(path, sum);
    return orderedStrings;
}

std::string ExternalSortLoserTree::mergeString() {
    auto loadBuffer = [&](std::ifstream& in, std::vector<int>& buffer) -> bool {
        buffer.clear();
        int value;
        while (buffer.size() < bufferSize) {
            if (in.read(reinterpret_cast<char*>(&value), sizeof(int))) {
                buffer.push_back(value);
            } else {
                return !buffer.empty();
            }
        }
        return true;
    };
    auto mergeSort = [&](std::string& input1, std::string& input2, std::string& output) {
        std::vector<int> buffer1, buffer2;
        buffer1.reserve(bufferSize);
        buffer2.reserve(bufferSize);
        std::ifstream in1(input1, std::ios::binary);
        if (!in1.is_open()) {
            std::cerr << "Error opening file " << input1 << std::endl;
        }
        std::ifstream in2(input2, std::ios::binary);
        if (!in2.is_open()) {
            std::cerr << "Error opening file " << input2 << std::endl;
        }
        std::ofstream out(output, std::ios::binary);
        if (!out.is_open()) {
            std::cerr << "Error opening file " << output << std::endl;
        }
        int index1 = 0, index2 = 0;
        bool more1 = loadBuffer(in1, buffer1), more2 = loadBuffer(in2, buffer2);
        while (more1 && more2) {
            if (buffer1[index1] <= buffer2[index2]) {
                out.write(reinterpret_cast<char*>(&buffer1[index1]), sizeof(int));
                index1++;
            } else {
                out.write(reinterpret_cast<char*>(&buffer2[index2]), sizeof(int));
                index2++;
            }
            if (index1 == buffer1.size()) {
                more1 = loadBuffer(in1, buffer1);
                index1 = 0;
            }
            if (index2 == buffer2.size()) {
                more2 = loadBuffer(in2, buffer2);
                index2 = 0;
            }
        }
        while (more1) {
            out.write(reinterpret_cast<char*>(&buffer1[index1]), sizeof(int));
            index1++;
            if (index1 == buffer1.size()) {
                more1 = loadBuffer(in1, buffer1);
                index1 = 0;
            }
        }
        while (more2) {
            out.write(reinterpret_cast<char*>(&buffer2[index2]), sizeof(int));
            index2++;
            if (index2 == buffer2.size()) {
                more2 = loadBuffer(in2, buffer2);
                index2 = 0;
            }
        }
    };
    std::vector<std::pair<std::string, int>> orderedStrings = orderedString();
    if (orderedStrings.empty()) {
        return {};
    }
    std::priority_queue<stringSize, std::vector<stringSize>, std::greater<>> queue;
    for (auto& run : orderedStrings) {
        queue.emplace(run.first, run.second);
    }
    int cnt = 0;
    while (queue.size() >= 2) {
        auto [p1, t1] = queue.top(); queue.pop();
        auto [p2, t2] = queue.top(); queue.pop();
        std::string output = outputPath + "/Temp_String_" + std::to_string(cnt) + ".dat";
        mergeSort(p1, p2, output);
        cnt++;
        queue.emplace(output, t1 + t2);
    }
    std::filesystem::rename(queue.top().path, outputPath + "/output.dat");
    return outputPath + "/output.dat";
}

void ExternalSortLoserTree::run() {
    reader.start();
    mergeString();
}
