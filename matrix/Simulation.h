//
// Created by MSI16 on 25-10-22.
//

#ifndef SIMULATION_H
#define SIMULATION_H

#include "Matrix.h"

class Simulation {
public:
    static int ijk(Matrix a, Matrix b, Matrix c);
    static int ikj(Matrix a, Matrix b, Matrix c);
    static int jik(Matrix a, Matrix b, Matrix c);
    static int jki(Matrix a, Matrix b, Matrix c);
    static int kij(Matrix a, Matrix b, Matrix c);
    static int kji(Matrix a, Matrix b, Matrix c);
};



#endif //SIMULATION_H
