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

void Capacitor::stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const {
    const int n1 = _nodes[0];
    const int n2 = _nodes[1];
    
    // Part 1: Resistor with conductance G = C/h
    const double g_eq = _capacitance / h;
    if (n1 != 0) { A(n1 - 1, n1 - 1) += g_eq; }
    if (n2 != 0) { A(n2 - 1, n2 - 1) += g_eq; }
    if (n1 != 0 && n2 != 0) {
        A(n1 - 1, n2 - 1) -= g_eq;
        A(n2 - 1, n1 - 1) -= g_eq;
    }

    // Part 2: Current source with I = (C/h) * V_prev
    const double i_eq = g_eq * _prev_voltage;
    if (n1 != 0) { z(n1 - 1) -= i_eq; } // Current flows out of n1
    if (n2 != 0) { z(n2 - 1) += i_eq; } // and into n2
}

void Capacitor::updateState(const Eigen::VectorXd& x) {
    const int n1 = _nodes[0];
    const int n2 = _nodes[1];
    const double v1 = (n1 == 0) ? 0.0 : x(n1 - 1);
    const double v2 = (n2 == 0) ? 0.0 : x(n2 - 1);
    _prev_voltage = v1 - v2;
}