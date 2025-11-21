//
// Created by MSI16 on 25-10-23.
//

#include "ExternalSort.h"

#include <fstream>
#include <iostream>
#include <random>
#include <algorithm>
#include <utility>


ExternalSort::ExternalSort(std::string _inputPath, std::string _outputPath, int bufferSize):bufferSize(bufferSize) {
    this -> inputPath = std::move(_inputPath);
    this -> outputPath = std::move(_outputPath);
}

std::vector<std::string> ExternalSort::orderedString() {
    std::ifstream input (inputPath + "/input.dat", std::ios::binary);
    if (!input.is_open()) {
        std::cerr << "Error opening file " << inputPath << std::endl;
        return {};
    }
    std::vector<std::string> orderedStrings;
    std::vector<int> buffer;
    buffer.reserve(bufferSize);
    int value, runCnt = 0;
    auto writeFile = [&](std::string& path, std::vector<int>& v) -> void {
        std::ofstream output (path, std::ios::binary | std::ios::trunc);
        if (!output.is_open()) {
            std::cerr << "Error opening file " << path << std::endl;
            return;
        }
        for (auto x : v) {
            output.write(reinterpret_cast<char*>(&x), sizeof(int));
        }
    };
    while (input.read(reinterpret_cast<char*>(&value), sizeof(int))) {
        buffer.push_back(value);
        if (buffer.size() == bufferSize) {
            sort(buffer.begin(), buffer.end());
            std::string path = outputPath + "/Ordered_String_" + std::to_string(runCnt++) + ".dat";
            writeFile(path, buffer);
            buffer.clear();
            orderedStrings.push_back(path);
        }
    }
    if (!buffer.empty()) {
        sort(buffer.begin(), buffer.end());
        std::string path = outputPath + "/Ordered_String_" + std::to_string(runCnt++) + ".dat";
        writeFile(path, buffer);
        orderedStrings.push_back(path);
    }
    return orderedStrings;
}

std::string ExternalSort::mergeString() {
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
        std::ifstream in2(input2, std::ios::binary);
        std::ofstream out(output, std::ios::binary | std::ios::trunc);
        loadBuffer(in1, buffer1);
        loadBuffer(in2, buffer2);
        int index1 = 0, index2 = 0;
        bool more1 = true, more2 = true;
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
            }
        }
    };
    std::vector<std::string> ostrings = orderedString();
    if (ostrings.empty()) {
        return {};
    }
    std::vector<std::string> queue = ostrings;
    int head = 0;
    while (!queue.empty() && head < queue.size() - 1) {
        std::string in1 = queue[head], in2 = queue[head + 1];
        std::string temp = outputPath + "/temp_ordered_string" + std::to_string(head / 2);
        queue.push_back(temp);
        head += 2;
        mergeSort(in1, in2, temp);
    }
    return queue.back();
}

