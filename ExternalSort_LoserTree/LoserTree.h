//
// Created by MSI16 on 25-11-2.
//

#ifndef LOSERTREE_H
#define LOSERTREE_H

#include <vector>


class LoserTree {
private:
    struct Node {
        int val;
        int runCnt;
        explicit Node(int _val, int _runCnt = 0) : val(_val), runCnt(_runCnt) {}
        bool operator>(const Node& n) const {
            return runCnt == n.runCnt ? val > n.val : runCnt > n.runCnt;
        }
    };
    std::vector<int> tree;
    std::vector<Node> leaves;
    int k;
    void adjust(int s);
    int getWinnerIndex();
public:
    static constexpr int invalid = INT_MAX;
    explicit LoserTree(std::vector<int>& _leaves);
    void resetMin(int value, int runCnt);
    int getWinner();
    int getWinnerRunCnt();
    bool empty();
};


#endif //LOSERTREE_H
