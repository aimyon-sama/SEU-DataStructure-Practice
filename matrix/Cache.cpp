//
// Created by MSI16 on 25-10-22.
//

#include "Cache.h"
#include <fstream>
using std::ofstream;
using std::ifstream;
using std::ios;

Cache::Cache(std::string _path, int _size) :size(_size), origin(-1), path(_path), end(-1) {
    data = std::vector<int>(size);
}

int Cache::getNum(int index, int &num) {
    if (origin == -1 || index >= origin + size || index < origin) {
        setCache(index, origin != -1);
        return 1;
    }
    num = data[index % size];
    return 0;
}

int Cache::setNum(int index, int num) {
    if (origin == -1 || index >= origin + size || index < origin) {
        setCache(index, origin != -1);
        return 1;
    }
    data[index % size] = num;
    return 0;
}

void Cache::setCache(int _origin, bool write) {
    if (write) {
        ofstream out(path, ios::binary);
        out.seekp(origin, ios::beg);
        for (int i = 0; i < size && i < end; i++) {
            out.write(reinterpret_cast<char *>(&data[i]), sizeof(int));
        }
    }
    origin = _origin, end = 0;
    ifstream in(path, ios::binary);
    in.seekg(origin, ios::beg);
    for (int i = 0; i < size; i++, end++) {
        if(!in.read(reinterpret_cast<char *>(&data[i]), sizeof(int))) {
            break;
        }
    }
}

void Cache::clear() {
    origin = -1;
}