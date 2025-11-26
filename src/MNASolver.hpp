#pragma once
#define _USE_MATH_DEFINES

#include <Eigen/Dense>
#include "Circuit.hpp"
#include <cmath>

// The MNASolver class is responsible for taking a Circuit object,
// constructing the MNA matrices, and solving the system of linear equations.
class MNASolver {
public:
    static Eigen::VectorXd solveDC(Circuit& circuit);
    static Eigen::VectorXcd solveAC(Circuit& circuit, double frequency);
    static std::vector<Eigen::VectorXd> solveTRAN(Circuit& circuit, const AnalysisInfo& info);

private:
    MNASolver() = default;
};