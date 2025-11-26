#include "VCCS.hpp"

void VCCS::stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const {
    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const int nc_plus = _nodes[2];
    const int nc_minus = _nodes[3];
    const double g = _transconductance;

    // The KCL equation at node n+ is affected by the voltage at nc+ and nc-.
    // Current is leaving n+, so we subtract g * (V(nc+) - V(nc-)) from the equation.
    // This translates to: ... = g * V(nc+) - g * V(nc-)
    if (n_plus != 0) {
        if (nc_plus != 0)  { A(n_plus - 1, nc_plus - 1) += g; }
        if (nc_minus != 0) { A(n_plus - 1, nc_minus - 1) -= g; }
    }

    // The KCL equation at node n- is also affected.
    // Current is entering n-, so we add g * (V(nc+) - V(nc-)) to the equation.
    // This translates to: ... = -g * V(nc+) + g * V(nc-)
    if (n_minus != 0) {
        if (nc_plus != 0)  { A(n_minus - 1, nc_plus - 1) -= g; }
        if (nc_minus != 0) { A(n_minus - 1, nc_minus - 1) += g; }
    }
}

void VCCS::stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const {
    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const int nc_plus = _nodes[2];
    const int nc_minus = _nodes[3];
    const std::complex<double> g(_transconductance, 0.0);

    if (n_plus != 0) {
        if (nc_plus != 0)  { A(n_plus - 1, nc_plus - 1) += g; }
        if (nc_minus != 0) { A(n_plus - 1, nc_minus - 1) -= g; }
    }
    if (n_minus != 0) {
        if (nc_plus != 0)  { A(n_minus - 1, nc_plus - 1) -= g; }
        if (nc_minus != 0) { A(n_minus - 1, nc_minus - 1) += g; }
    }
}

void VCCS::stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const {
    stampDC(A, z, name_map);
}