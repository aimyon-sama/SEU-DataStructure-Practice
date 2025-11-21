//
// Created by MSI16 on 25-11-2.
//

#ifndef EXTERNALSORTLOSERTREE_H
#define EXTERNALSORTLOSERTREE_H

#include "Reader.h"

#include <string>
#include <vector>
#include <unordered_set>

class ExternalSortLoserTree {
private:
    std::string inputPath;
    std::string outputPath;
    int bufferSize;
    Reader reader;
    std::ios_base::openmode mode;
    struct stringSize {
        std::string path;
        int size;
        explicit stringSize(std::string _path, int _size) : path(std::move(_path)), size(_size) {
        }
        bool operator>(const stringSize& s) const {
            return size > s.size;
        }
    };
public:
    ExternalSortLoserTree(std::string _inputPath, std::string outputPath, int _bufferSize);
    bool readFile(std::vector<int>& data, int& threadID);
    std::vector<std::pair<std::string, int>> orderedString();
    std::string mergeString();
    void run();
};

#endif //EXTERNALSORTLOSERTREE_H
