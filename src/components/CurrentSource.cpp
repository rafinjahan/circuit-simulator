#define _USE_MATH_DEFINES
#include <cmath>
#include <complex>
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

    double phase_rad = _ac_phase * M_PI / 180.0;
    std::complex<double> ac_val = std::polar(_ac_mag, phase_rad);
    
    if (n_minus != 0) { z(n_minus - 1) -= ac_val; }
    if (n_plus != 0)  { z(n_plus - 1) += ac_val; }
}

void CurrentSource::setAC(double mag, double phase) {
    _ac_mag = mag;
    _ac_phase = phase;
}

void CurrentSource::stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const {
    stampDC(A, z, name_map);
}

void CurrentSource::setTimeFunction(std::unique_ptr<TimeVaryingFunction> func) {
    _time_func = std::move(func);
}

void CurrentSource::updateValue(double time) {
    if (_time_func) {
        _current = _time_func->getValue(time);
    }
}