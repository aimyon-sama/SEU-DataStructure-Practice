//
// Created by MSI16 on 25-10-23.
//

#ifndef EXTERNALSORT_H
#define EXTERNALSORT_H

#include<string>
#include<vector>

class ExternalSort {
private:
    std::string inputPath, outputPath;
    int bufferSize;
public:
    ExternalSort(std::string _inputPath, std::string _outputPath, int bufferSize);

    std::vector<std::string> orderedString();
    std::string mergeString();
};



#endif //EXTERNALSORT_H
