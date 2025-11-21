//
// Created by MSI16 on 25-11-11.
//

#ifndef KWAYMERGE_H
#define KWAYMERGE_H

#include "Writer.h"
#include "BufferPool.h"
#include "KBufferReader.h"
#include "TournamentTree.h"

class KWayMerge {
private:
    struct Run {
        std::string path;
        int length;
        explicit Run(std::string _path, int _length):path(std::move(_path)), length(_length) {
        }
        bool operator>(const Run& o) const {
            return length > o.length;
        }
    };
    struct Node {
        int val;
        int runCnt;
        explicit Node(int _val, int _runCnt = 0) : val(_val), runCnt(_runCnt) {
            if (_val == INT_MIN) {
                runCnt = INT_MIN;
            }
        }
        bool operator>(const Node& n) const {
            return runCnt == n.runCnt ? val > n.val : runCnt > n.runCnt;
        }
    };
    int k;
    int bufferSize;
    std::string inputPath;
    std::string outputPath;
    KBufferReader reader;
    std::ios_base::openmode mode;
    Writer writer;
public:
    KWayMerge(std::string _inputPath, std::string _outputPath, int _bufferSize, int _k);
    void merge();
    std::vector<std::pair<std::string, int>> orderedString();
    void run();
};


#endif //KWAYMERGE_H

