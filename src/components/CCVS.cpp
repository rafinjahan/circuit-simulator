#include "CCVS.hpp"
#include <stdexcept>

void CCVS::stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const {
    if (_current_idx < 0) {
        throw std::runtime_error("Solver has not assigned a current index to CCVS " + _name);
    }
    if (name_map.find(_control_name) == name_map.end()) {
        throw std::runtime_error("Unknown controlling component for CCVS: " + _name);
    }

    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const double h = _transresistance;
    const int idx = _current_idx;
    const int control_idx = name_map.at(_control_name);

    // Part 1: KCL contribution (like any voltage source)
    // Injects its own unknown current, I_out, into the KCL equations.
    if (n_plus != 0)  { A(n_plus - 1, idx) += 1.0; }
    if (n_minus != 0) { A(n_minus - 1, idx) -= 1.0; }

    // Part 2: The new equation that defines the source's behavior.
    // This goes in the 'Aux' row corresponding to this component's current (idx).
    // Equation: V(n+) - V(n-) - h * I_control = 0
    if (n_plus != 0)  { A(idx, n_plus - 1) += 1.0; }
    if (n_minus != 0) { A(idx, n_minus - 1) -= 1.0; }

    // Part 3: The current-control part.
    // This links this component's equation to the controlling current variable.
    // This modifies the 'D' submatrix.
    A(idx, control_idx) -= h;
}

void CCVS::stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const {
    if (_current_idx < 0) {
        throw std::runtime_error("Solver has not assigned a current index to CCVS " + _name);
    }
    if (name_map.find(_control_name) == name_map.end()) {
        throw std::runtime_error("Unknown controlling component for CCVS: " + _name);
    }

    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const std::complex<double> h(_transresistance, 0.0);
    const int idx = _current_idx;
    const int control_idx = name_map.at(_control_name);

    if (n_plus != 0)  { A(n_plus - 1, idx) += 1.0; }
    if (n_minus != 0) { A(n_minus - 1, idx) -= 1.0; }

    if (n_plus != 0)  { A(idx, n_plus - 1) += 1.0; }
    if (n_minus != 0) { A(idx, n_minus - 1) -= 1.0; }
    
    A(idx, control_idx) -= h;
}

void CCVS::stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const {
    stampDC(A, z, name_map);
}