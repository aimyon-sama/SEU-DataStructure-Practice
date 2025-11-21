#ifndef CACHE_H
#define CACHE_H

#include<vector>
#include<string>

class Cache {
private:
    std::string path;
    std::vector<int> data;
    int size;
    int end;
    int origin;
public:
    Cache() = default;
    Cache(std::string _type, int _size);
    int getNum(int index, int &num);
    int setNum(int index, int num);
    void setCache(int _origin, bool write = false);
    void clear();
};


#endif //CACHE_H
