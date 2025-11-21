//
// Created by MSI16 on 25-10-22.
//

#include "matrix.h"
#include "cache.h"
#include <random>
#include <fstream>

Matrix::Matrix(int cacheSize, int _row, int _col, std::string name) :row(_row), col(_col), sum(0) {
    cache = Cache(path, cacheSize);
    path = "matrix/data/" + name + ".dat";
}

int Matrix::getNum(int x, int y) {
    int index = x * col + y;
    int num = int();
    sum += cache.getNum(index, num);
    return num;
}

void Matrix::setNum(int x, int y, int num) {
    int index = x * col + y;
    sum += cache.setNum(index, num);
}

int Matrix::getRow() {
    return row;
}

int Matrix::getCol() {
    return col;
}

int Matrix::getSum() {
    return sum;
}

void Matrix::clear() {
    cache.clear();
}

std::string Matrix::generate(bool empty) {
    auto rand = [](int l, int r) -> int {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(l, r);
        return dist(gen);
    };
    std::ofstream output(path, std::ios::binary);
    for (int i = 0; i < row * col; i++) {
        int val = empty ? 0 : rand(0, static_cast<int>(1e5));
        output.write(reinterpret_cast<char*>(&val), sizeof(int));
    }
    output.close();
    return path;
}

