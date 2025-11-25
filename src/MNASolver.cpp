#include "MNASolver.hpp"
#include <iostream>

Eigen::VectorXd MNASolver::solveDC(Circuit& circuit) {
    // --- Step 1: Determine the size of the MNA system ---
    const int num_nodes = circuit.getNodeCount();
    const int num_extra_vars = circuit.getVoltageSourceCount() + circuit.getInductorCount() + circuit.getVCVSCount() + circuit.getCCVSCount();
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
    std::map<std::string, int> current_name_map;
    int current_idx = num_nodes;

    for (const auto& comp : circuit.getComponents()) {
        auto* vsource = dynamic_cast<VoltageSource*>(comp.get());
        if (vsource) {
            vsource->setCurrentIndex(current_idx);
            current_name_map[vsource->getName()] = current_idx;
            current_idx++;
            continue;
        }
        auto* inductor = dynamic_cast<Inductor*>(comp.get());
        if (inductor) {
            inductor->setCurrentIndex(current_idx);
            current_name_map[inductor->getName()] = current_idx;
            current_idx++;
            continue;
        }
        auto* vcvs = dynamic_cast<VCVS*>(comp.get());
        if (vcvs) {
            vcvs->setCurrentIndex(current_idx);
            current_name_map[vcvs->getName()] = current_idx;
            current_idx++;
            continue;
        }
        auto* ccvs = dynamic_cast<CCVS*>(comp.get());
        if (ccvs) {
            ccvs->setCurrentIndex(current_idx);
            current_name_map[ccvs->getName()] = current_idx;
            current_idx++;
        }
    }

    // --- Step 4: Stamp each component onto the matrices ---
    for (const auto& comp : circuit.getComponents()) {
        comp->stampDC(A, z, current_name_map);
    }
    
    // --- Step 5: Solve the linear system A*x = z ---
    std::cout << "Solving system..." << std::endl;
    Eigen::VectorXd x = A.colPivHouseholderQr().solve(z);

    return x;
}

Eigen::VectorXcd MNASolver::solveAC(Circuit& circuit, double frequency) {
    // AC analysis is done in the frequency domain with angular frequency ω
    const double omega = 2.0 * M_PI * frequency;

    // --- Step 1: Sizing (Identical to DC) ---
    const int num_nodes = circuit.getNodeCount();
    const int num_extra_vars = circuit.getVoltageSourceCount() + circuit.getInductorCount() 
                             + circuit.getVCVSCount() + circuit.getCCVSCount();
    const int matrix_size = num_nodes + num_extra_vars;

    // --- Step 2: Initialize COMPLEX matrices ---
    Eigen::MatrixXcd A = Eigen::MatrixXcd::Zero(matrix_size, matrix_size);
    Eigen::VectorXcd z = Eigen::VectorXcd::Zero(matrix_size);

    // --- Step 3: Assign indices and create map (Identical to DC) ---
    std::map<std::string, int> current_name_map;
    int current_idx = num_nodes;

    for (const auto& comp : circuit.getComponents()) {
        auto* vsource = dynamic_cast<VoltageSource*>(comp.get());
        if (vsource) {
            vsource->setCurrentIndex(current_idx);
            current_name_map[vsource->getName()] = current_idx++;
            continue;
        }
        auto* inductor = dynamic_cast<Inductor*>(comp.get());
        if (inductor) {
            inductor->setCurrentIndex(current_idx);
            current_name_map[inductor->getName()] = current_idx++;
            continue;
        }
        auto* vcvs = dynamic_cast<VCVS*>(comp.get());
        if (vcvs) {
            vcvs->setCurrentIndex(current_idx);
            current_name_map[vcvs->getName()] = current_idx++;
            continue;
        }
        auto* ccvs = dynamic_cast<CCVS*>(comp.get());
        if (ccvs) {
            ccvs->setCurrentIndex(current_idx);
            current_name_map[ccvs->getName()] = current_idx++;
        }
    }

    // --- Step 4: Stamp each component using its AC behavior ---
    for (const auto& comp : circuit.getComponents()) {
        comp->stampAC(A, z, omega, current_name_map);
    }
    
    // --- Step 5: Solve the complex linear system A*x = z ---
    return A.colPivHouseholderQr().solve(z);
}