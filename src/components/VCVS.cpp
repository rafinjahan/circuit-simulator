#include "VCVS.hpp"
#include <stdexcept>

void VCVS::stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const {
    if (_current_idx < 0) {
        throw std::runtime_error("Solver has not assigned a current index to VCVS " + _name);
    }

    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const int nc_plus = _nodes[2];
    const int nc_minus = _nodes[3];
    const double e = _gain;
    const int idx = _current_idx;

    // Part 1: KCL contribution (B and C matrices)
    // The VCVS is a voltage source, so it injects an unknown current into the KCL equations.
    if (n_plus != 0)  { A(n_plus - 1, idx) += 1.0; }
    if (n_minus != 0) { A(n_minus - 1, idx) -= 1.0; }

    // Part 2: The new equation that defines the source's behavior.
    // This goes in the 'Aux' row corresponding to this component's current.
    // V(n+) - V(n-) - e*V(nc+) + e*V(nc-) = 0
    if (n_plus != 0)   { A(idx, n_plus - 1) += 1.0; }
    if (n_minus != 0)  { A(idx, n_minus - 1) -= 1.0; }
    if (nc_plus != 0)  { A(idx, nc_plus - 1) -= e; }
    if (nc_minus != 0) { A(idx, nc_minus - 1) += e; }
}

void VCVS::stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const {
    if (_current_idx < 0) {
        throw std::runtime_error("Solver has not assigned a current index to VCVS " + _name);
    }

    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const int nc_plus = _nodes[2];
    const int nc_minus = _nodes[3];
    const std::complex<double> e(_gain, 0.0);
    const int idx = _current_idx;

    if (n_plus != 0)  { A(n_plus - 1, idx) += 1.0; }
    if (n_minus != 0) { A(n_minus - 1, idx) -= 1.0; }

    if (n_plus != 0)   { A(idx, n_plus - 1) += 1.0; }
    if (n_minus != 0)  { A(idx, n_minus - 1) -= 1.0; }
    if (nc_plus != 0)  { A(idx, nc_plus - 1) -= e; }
    if (nc_minus != 0) { A(idx, nc_minus - 1) += e; }
}

void VCVS::stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const {
    stampDC(A, z, name_map);
}