#include "CCCS.hpp"
#include <stdexcept>

void CCCS::stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const {
    // Find the matrix index for the controlling current from the map.
    if (name_map.find(_control_name) == name_map.end()) {
        throw std::runtime_error("Unknown controlling component for CCCS: " + _name);
    }
    const int control_idx = name_map.at(_control_name);

    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const double f = _gain;

    // The output current I_out = f * I_control.
    // This affects the KCL equations at n+ and n-.
    // KCL at n+ gets a term: +f * I_control
    // KCL at n- gets a term: -f * I_control
    if (n_plus != 0)  { A(n_plus - 1, control_idx) += f; }
    if (n_minus != 0) { A(n_minus - 1, control_idx) -= f; }
}

void CCCS::stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const {
    if (name_map.find(_control_name) == name_map.end()) {
        throw std::runtime_error("Unknown controlling component for CCCS: " + _name);
    }
    const int control_idx = name_map.at(_control_name);

    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const std::complex<double> f(_gain, 0.0);

    if (n_plus != 0)  { A(n_plus - 1, control_idx) += f; }
    if (n_minus != 0) { A(n_minus - 1, control_idx) -= f; }
}

void CCCS::stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const {
    stampDC(A, z, name_map);
}