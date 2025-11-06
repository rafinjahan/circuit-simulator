#include "MNASolver.hpp"
#include <iostream>

Eigen::VectorXd MNASolver::solveDC(Circuit& circuit) {
    // --- Step 1: Determine the size of the MNA system ---
    const int num_nodes = circuit.getNodeCount();
    const int num_extra_vars = circuit.getVoltageSourceCount() + circuit.getInductorCount() + circuit.getVCVSCount();
    const int matrix_size = num_nodes + num_extra_vars;

    std::cout << "Starting DC Analysis..." << std::endl;
    std::cout << "Nodes: " << num_nodes << ", V-Sources/Inductors: " << num_extra_vars << std::endl;
    std::cout << "Matrix size: " << matrix_size << " x " << matrix_size << std::endl;

    // --- Step 2: Initialize matrices to zero ---
    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(matrix_size, matrix_size);
    Eigen::VectorXd z = Eigen::VectorXd::Zero(matrix_size);

    // --- Step 3: Assign indices to voltage sources and inductors ---
    // These components add new rows/columns to the MNA matrix, so we must
    // tell each one which row/column it corresponds to.
    int current_idx = num_nodes;
    for (const auto& comp : circuit.getComponents()) {
        auto* vsource = dynamic_cast<VoltageSource*>(comp.get());
        if (vsource) {
            vsource->setCurrentIndex(current_idx++);
            continue;
        }
        auto* inductor = dynamic_cast<Inductor*>(comp.get());
        if (inductor) {
            inductor->setCurrentIndex(current_idx++);
        }
        auto* vcvs = dynamic_cast<VCVS*>(comp.get());
        if (vcvs) {
            vcvs->setCurrentIndex(current_idx++);
        }
    }

    // --- Step 4: Stamp each component onto the matrices ---
    for (const auto& comp : circuit.getComponents()) {
        comp->stampDC(A, z);
    }
    
    // --- Step 5: Solve the linear system A*x = z ---
    std::cout << "Solving system..." << std::endl;
    Eigen::VectorXd x = A.colPivHouseholderQr().solve(z);

    return x;
}

Eigen::VectorXcd MNASolver::solveAC(Circuit& circuit, double omega) {

}