#pragma once

#include <vector>
#include <utility>
#include <Eigen/Dense>
#include "Circuit.hpp"
#include "AnalysisInfo.hpp"

// The MNASolver class is responsible for taking a Circuit object,
// constructing the MNA matrices, and solving the system of linear equations.
class MNASolver {
public:
    static Eigen::VectorXd solveDC(Circuit& circuit);
    static std::vector<std::pair<double, Eigen::VectorXcd>> solveAC(Circuit& circuit, const AnalysisInfo& info);
    static std::vector<Eigen::VectorXd> solveTRAN(Circuit& circuit, const AnalysisInfo& info);

private:
    MNASolver() = default;
};