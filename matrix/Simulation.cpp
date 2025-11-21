//
// Created by MSI16 on 25-10-22.
//

#include "Simulation.h"
#include <fstream>
#include <random>
using std::ofstream;

int Simulation::ijk(Matrix a, Matrix b, Matrix c) {
    for (int i = 0; i < c.getRow(); i++) {
        for (int j = 0; j < c.getCol(); j++) {
            for (int k = 0; k < a.getCol(); k++) {
                int temp = c.getNum(i, j);
                temp += a.getNum(i, k) * b.getNum(k, j);
                c.setNum(i, j, temp);
            }
        }
    }
    return a.getSum() + b.getSum() + c.getSum();
}

int Simulation::ikj(Matrix a, Matrix b, Matrix c) {
    for (int i = 0; i < c.getRow(); i++) {
         for (int k = 0; k < a.getCol(); k++) {
            for (int j = 0; j < c.getCol(); j++) {
                int temp = c.getNum(i, j);
                temp += a.getNum(i, k) * b.getNum(k, j);
                c.setNum(i, j, temp);
            }
        }
    }
    return a.getSum() + b.getSum() + c.getSum();
}

int Simulation::jik(Matrix a, Matrix b, Matrix c) {
    for (int j = 0; j < c.getCol(); j++) {
        for (int i = 0; i < c.getRow(); i++) {
            for (int k = 0; k < a.getCol(); k++) {
                int temp = c.getNum(i, j);
                temp += a.getNum(i, k) * b.getNum(k, j);
                c.setNum(i, j, temp);
            }
        }
    }
    return a.getSum() + b.getSum() + c.getSum();
}

int Simulation::jki(Matrix a, Matrix b, Matrix c) {
    for (int j = 0; j < c.getCol(); j++) {
        for (int k = 0; k < a.getCol(); k++) {
            for (int i = 0; i < c.getRow(); i++) {
                int temp = c.getNum(i, j);
                temp += a.getNum(i, k) * b.getNum(k, j);
                c.setNum(i, j, temp);
            }
        }
    }
    return a.getSum() + b.getSum() + c.getSum();
}

int Simulation::kij(Matrix a, Matrix b, Matrix c) {
    for (int k = 0; k < a.getCol(); k++) {
        for (int i = 0; i < c.getRow(); i++) {
            for (int j = 0; j < c.getCol(); j++) {
                int temp = c.getNum(i, j);
                temp += a.getNum(i, k) * b.getNum(k, j);
                c.setNum(i, j, temp);
            }
        }
    }
    return a.getSum() + b.getSum() + c.getSum();
}

int Simulation::kji(Matrix a, Matrix b, Matrix c) {
    for (int k = 0; k < a.getCol(); k++) {
        for (int j = 0; j < c.getCol(); j++) {
            for (int i = 0; i < c.getRow(); i++) {
                int temp = c.getNum(i, j);
                temp += a.getNum(i, k) * b.getNum(k, j);
                c.setNum(i, j, temp);
            }
        }
    }
    return a.getSum() + b.getSum() + c.getSum();
}


