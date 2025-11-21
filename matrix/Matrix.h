
#ifndef MATRIX_H
#define MATRIX_H


#include <string>
#include "Cache.h"

class Matrix {
private:
    Cache cache;
    std::string name;
    std::string path;
    int row, col, sum;
public:
    Matrix(int cacheSize, int _row, int _col, std::string name);
    int getNum(int x, int y);
    void setNum(int x, int y, int num);
    int getRow();
    int getCol();
    int getSum();
    void clear();
    std::string generate(bool empty = false);
};


#endif //MATRIX_H
