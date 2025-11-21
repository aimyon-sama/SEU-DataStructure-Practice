//
// Created by MSI16 on 25-11-11.
//

#ifndef TOURNAMENTTREE_H
#define TOURNAMENTTREE_H

#include <vector>
#include <climits>

template<typename T>
class TournamentTree {
public:
    std::vector<int> tree;
    std::vector<T> leaves;
    int k;
    void adjust(int s) {
        int parent = (s + k) / 2;
        while (parent > 0) {
            if (leaves[s] > leaves[tree[parent]]) {
                std::swap(s, tree[parent]);
            }
            parent /= 2;
        }
        tree[0] = s;
    }

public:
    static constexpr int invalid = INT_MAX;
    explicit TournamentTree(int _k) :k(_k){
        tree.assign(k, k);
        leaves.reserve(k + 1);
    }

    void resetMin(T value) {
        int minIndex = getWinnerIndex();
        leaves[minIndex] = value;
        adjust(minIndex);
    }

    void addLeaf(T value) {
        leaves.push_back(value);
    }

    void init() {
        leaves.push_back(T(INT_MIN));
        for (int i = k - 1; i >= 0; i--) {
            adjust(i);
        }
    }

    T getWinner() {
        return leaves[tree[0]];
    }

    int getWinnerIndex() {
        return tree[0];
    }

    bool empty() {
        for (int i = 0; i < k; i++) {
            if (leaves[i] != invalid) {
                return false;
            }
        }
        return true;
    }

    void clear() {
        leaves.clear();
        tree.assign(k, k);
    }
};


#endif //TOURNAMENTTREE_H
