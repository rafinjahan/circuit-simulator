#include "Capacitor.hpp"

void Capacitor::stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const {
    
}

void Capacitor::stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const {
    const int n1 = _nodes[0];
    const int n2 = _nodes[1];
    // Admittance Yc = jωC
    const std::complex<double> admittance(0.0, omega * _capacitance);

    if (n1 != 0) { A(n1 - 1, n1 - 1) += admittance; }
    if (n2 != 0) { A(n2 - 1, n2 - 1) += admittance; }
    if (n1 != 0 && n2 != 0) {
        A(n1 - 1, n2 - 1) -= admittance;
        A(n2 - 1, n1 - 1) -= admittance;
    }
}