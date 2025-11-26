#include "Resistor.hpp"

void Resistor::stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const {
    const int n1 = _nodes[0];
    const int n2 = _nodes[1];
    const double g = 1.0 / _resistance; // Conductance g

    // A(n1, n1) += g
    if (n1 != 0) {
        A(n1 - 1, n1 - 1) += g;
    }
    // A(n2, n2) += g
    if (n2 != 0) {
        A(n2 - 1, n2 - 1) += g;
    }
    // A(n1, n2) -= g and A(n2, n1) -= g
    if (n1 != 0 && n2 != 0) {
        A(n1 - 1, n2 - 1) -= g;
        A(n2 - 1, n1 - 1) -= g;
    }
}

void Resistor::stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const {
    const int n1 = _nodes[0];
    const int n2 = _nodes[1];
    // A resistor's conductance is purely real.
    const std::complex<double> g(1.0 / _resistance, 0.0);

    if (n1 != 0) { A(n1 - 1, n1 - 1) += g; }
    if (n2 != 0) { A(n2 - 1, n2 - 1) += g; }
    if (n1 != 0 && n2 != 0) {
        A(n1 - 1, n2 - 1) -= g;
        A(n2 - 1, n1 - 1) -= g;
    }
}

void Resistor::stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const {
    stampDC(A, z, name_map);
}