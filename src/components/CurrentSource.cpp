#include "CurrentSource.hpp"

void CurrentSource::stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const {
    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];

    if (n_minus != 0) {
        z(n_minus - 1) -= _current;
    }
    if (n_plus != 0) {
        z(n_plus - 1) += _current;
    }
}

void CurrentSource::stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const {
    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    
    // The current is treated as a complex number with 0 phase.
    const std::complex<double> i(_current, 0.0);
    if (n_minus != 0) {
        z(n_minus - 1) -= i;
    }
    if (n_plus != 0) {
        z(n_plus - 1) += i;
    }
}