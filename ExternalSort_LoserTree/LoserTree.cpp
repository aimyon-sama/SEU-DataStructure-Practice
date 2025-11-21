//
// Created by MSI16 on 25-11-2.
//

#include <climits>

#include "LoserTree.h"

void LoserTree::adjust(int s) {
    int parent = (s + k) / 2;
    while (parent > 0) {
        if (leaves[s] > leaves[tree[parent]]) {
            std::swap(s, tree[parent]);
        }
        parent /= 2;
    }
    tree[0] = s;
}

LoserTree::LoserTree(std::vector<int>& _leaves) :k(static_cast<int>(_leaves.size())){
    tree.assign(k, k);
    for (auto i : _leaves) {
        leaves.emplace_back(i);
    }
    leaves.emplace_back(INT_MIN, INT_MIN);
    for (int i = k - 1; i >= 0; i--) {
        adjust(i);
    }
}

void LoserTree::resetMin(int value, int runCnt) {
    int minIndex = getWinnerIndex();
    leaves[minIndex] = Node(value, runCnt);
    adjust(minIndex);
}

int LoserTree::getWinner() {
    return leaves[tree[0]].val;
}

int LoserTree::getWinnerRunCnt() {
    return leaves[tree[0]].runCnt;
}

int LoserTree::getWinnerIndex() {
    return tree[0];
}

bool LoserTree::empty() {
    for (int i = 0; i < k; i++) {
        if (leaves[i].val != invalid) {
            return false;
        }
    }
    return true;
}
