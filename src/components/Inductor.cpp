#include "Inductor.hpp"
#include <stdexcept>

void Inductor::stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const {
    if (_current_idx < 0) {
        throw std::runtime_error("Solver has not assigned a current index to inductor " + _name);
    }

    // In DC analysis, an inductor acts as a short circuit.
    // To find the current through it, we model it as a 0-volt voltage source.
    const int n1 = _nodes[0];
    const int n2 = _nodes[1];
    const int idx = _current_idx;

    // Contribution to KCL (B matrix part)
    if (n1 != 0) { A(n1 - 1, idx) += 1.0; }
    if (n2 != 0) { A(n2 - 1, idx) -= 1.0; }

    // New equation for the inductor's voltage (C matrix part)
    // v1 - v2 = 0
    if (n1 != 0) { A(idx, n1 - 1) += 1.0; }
    if (n2 != 0) { A(idx, n2 - 1) -= 1.0; }
}

void Inductor::stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const {
    if (_current_idx < 0) {
        throw std::runtime_error("Solver has not assigned a current index to inductor " + _name);
    }
    const int n1 = _nodes[0];
    const int n2 = _nodes[1];
    const int idx = _current_idx;

    // Part 1: KCL contribution (like a voltage source)
    if (n1 != 0) { A(n1 - 1, idx) += 1.0; }
    if (n2 != 0) { A(n2 - 1, idx) -= 1.0; }

    // Part 2: New equation V(n1) - V(n2) - jωL*I = 0
    if (n1 != 0) { A(idx, n1 - 1) += 1.0; }
    if (n2 != 0) { A(idx, n2 - 1) -= 1.0; }
    
    // Part 3: Impedance term Zl = jωL
    // This goes into the D submatrix, modifying A(idx, idx)
    A(idx, idx) -= std::complex<double>(0.0, omega * _inductance);
}

void Inductor::stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const {
    if (_current_idx < 0) {
        throw std::runtime_error("Solver has not assigned a current index to inductor " + _name);
    }
    const int n1 = _nodes[0];
    const int n2 = _nodes[1];
    const int idx = _current_idx;

    // Part 1: KCL contribution (like any voltage source)
    if (n1 != 0) { A(n1 - 1, idx) += 1.0; }
    if (n2 != 0) { A(n2 - 1, idx) -= 1.0; }

    // Part 2: New equation V(n1)-V(n2) - (L/h)*I + (L/h)*I_prev = 0
    if (n1 != 0) { A(idx, n1 - 1) += 1.0; }
    if (n2 != 0) { A(idx, n2 - 1) -= 1.0; }
    
    // Part 3: Resistor with R = L/h
    A(idx, idx) -= _inductance / h;

    // Part 4: Voltage source with V = (L/h) * I_prev
    z(idx) -= (_inductance / h) * _prev_current;
}

void Inductor::updateState(const Eigen::VectorXd& x) {
    if (_current_idx < 0) {
        throw std::runtime_error("Cannot update state for inductor with unassigned index: " + _name);
    }
    _prev_current = x(_current_idx);
}