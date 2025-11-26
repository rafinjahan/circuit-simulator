#define _USE_MATH_DEFINES
#include <cmath>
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

std::vector<std::pair<double, Eigen::VectorXcd>> MNASolver::solveAC(Circuit& circuit, const AnalysisInfo& info) {
    
    // 1. Setup Matrix Sizes and Indices
    const int num_nodes = circuit.getNodeCount();
    const int num_extra_vars = circuit.getVoltageSourceCount() + circuit.getInductorCount() + circuit.getVCVSCount() + circuit.getCCVSCount();
    const int matrix_size = num_nodes + num_extra_vars;

    std::map<std::string, int> current_name_map;
    int current_idx = num_nodes;
    for (const auto& comp : circuit.getComponents()) {
        if (auto* c = dynamic_cast<VoltageSource*>(comp.get())) { c->setCurrentIndex(current_idx); current_name_map[c->getName()] = current_idx++; continue; }
        if (auto* c = dynamic_cast<Inductor*>(comp.get()))      { c->setCurrentIndex(current_idx); current_name_map[c->getName()] = current_idx++; continue; }
        if (auto* c = dynamic_cast<VCVS*>(comp.get()))          { c->setCurrentIndex(current_idx); current_name_map[c->getName()] = current_idx++; continue; }
        if (auto* c = dynamic_cast<CCVS*>(comp.get()))          { c->setCurrentIndex(current_idx); current_name_map[c->getName()] = current_idx++; }
    }

    // 2. Prepare for Sweep
    std::vector<std::pair<double, Eigen::VectorXcd>> results;
    
    double freq = info.ac_start_freq;
    double stop_freq = info.ac_stop_freq;
    int points = info.ac_points;
    
    // Handle edge case: Single point analysis
    if (points <= 0 || freq == stop_freq) {
        points = 1;
        stop_freq = freq; // Ensure loop runs once
    }

    // Calculate step parameters
    double step_mul = 1.0; // Multiplier for Log sweep
    double step_add = 0.0; // Adder for Linear sweep
    int total_steps = 0;

    if (info.ac_scale == AnalysisInfo::LIN) {
        total_steps = points;
        if (points > 1) step_add = (stop_freq - freq) / (points - 1);
    } else if (info.ac_scale == AnalysisInfo::DEC) {
        // Points per decade: freq * 10^(1/pts)
        step_mul = std::pow(10.0, 1.0 / points);
    } else if (info.ac_scale == AnalysisInfo::OCT) {
        // Points per octave: freq * 2^(1/pts)
        step_mul = std::pow(2.0, 1.0 / points);
    }

    // 3. The Sweep Loop
    bool first_pass = true;
    while (first_pass || (info.ac_scale == AnalysisInfo::LIN ? (total_steps-- > 0) : (freq <= stop_freq * 1.00001))) {
        first_pass = false;
        double omega = 2.0 * M_PI * freq;

        // A. Build Matrices
        Eigen::MatrixXcd A = Eigen::MatrixXcd::Zero(matrix_size, matrix_size);
        Eigen::VectorXcd z = Eigen::VectorXcd::Zero(matrix_size);

        // B. Stamp
        for (const auto& comp : circuit.getComponents()) {
            comp->stampAC(A, z, omega, current_name_map);
        }

        // C. Solve
        Eigen::VectorXcd x = A.colPivHouseholderQr().solve(z);
        results.push_back({freq, x});

        // D. Advance Frequency
        if (info.ac_scale == AnalysisInfo::LIN) {
            freq += step_add;
        } else {
            freq *= step_mul;
            // Safety check for infinite loop if start freq is 0 in log mode
            if (freq == 0) freq = stop_freq; 
        }
    }

    return results;
}

std::vector<Eigen::VectorXd> MNASolver::solveTRAN(Circuit& circuit, const AnalysisInfo& info) {
    const double h = info.tran_time_step;
    
    // --- Sizing and Index/Map creation is IDENTICAL to DC/AC ---
    const int num_nodes = circuit.getNodeCount();
    const int num_extra_vars = circuit.getVoltageSourceCount() + circuit.getInductorCount() + circuit.getVCVSCount() + circuit.getCCVSCount();
    const int matrix_size = num_nodes + num_extra_vars;

    std::map<std::string, int> current_name_map;
    int current_idx = num_nodes;
    for (const auto& comp : circuit.getComponents()) {
        if (auto* c = dynamic_cast<VoltageSource*>(comp.get())) { c->setCurrentIndex(current_idx); current_name_map[c->getName()] = current_idx++; continue; }
        if (auto* c = dynamic_cast<Inductor*>(comp.get()))      { c->setCurrentIndex(current_idx); current_name_map[c->getName()] = current_idx++; continue; }
        if (auto* c = dynamic_cast<VCVS*>(comp.get()))          { c->setCurrentIndex(current_idx); current_name_map[c->getName()] = current_idx++; continue; }
        if (auto* c = dynamic_cast<CCVS*>(comp.get()))          { c->setCurrentIndex(current_idx); current_name_map[c->getName()] = current_idx++; }
    }
    
    std::vector<Eigen::VectorXd> results;

    // --- The Main Time-Stepping Loop ---
    for (double t = 0; t <= info.tran_stop_time; t += h) {
        // 1. Initialize matrices for this time step
        Eigen::MatrixXd A = Eigen::MatrixXd::Zero(matrix_size, matrix_size);
        Eigen::VectorXd z = Eigen::VectorXd::Zero(matrix_size);
        
        // 2. Update all time-varying sources to their value at the current time 't'
        for (const auto& comp : circuit.getComponents()) {
            if (auto* vs = dynamic_cast<VoltageSource*>(comp.get())) vs->updateValue(t);
            if (auto* is = dynamic_cast<CurrentSource*>(comp.get())) is->updateValue(t);
        }

        // 3. Stamp all components using their TRAN companion models
        for (const auto& comp : circuit.getComponents()) {
            comp->stampTRAN(A, z, current_name_map, h);
        }

        // 4. Solve the linear system for this single time step
        Eigen::VectorXd x_t = A.colPivHouseholderQr().solve(z);
        results.push_back(x_t);

        // 5. CRITICAL: Update the internal state of reactive components (C and L)
        // This sets their "_prev_voltage" or "_prev_current" for the next iteration.
        for (const auto& comp : circuit.getComponents()) {
            comp->updateState(x_t);
        }
    }
    
    return results;
}