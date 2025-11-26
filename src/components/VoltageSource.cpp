#define _USE_MATH_DEFINES
#include <cmath>
#include <complex>
#include "VoltageSource.hpp"
#include <stdexcept>

void VoltageSource::stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const {
    if (_current_idx < 0) {
        throw std::runtime_error(
            "Solver has not assigned a current index to voltage source " + _name);
    }

    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const int idx = _current_idx; // This is the row/col for the new current variable

    // Contribution to KCL (B matrix part):
    // Current 'i' flows out of n_plus and into n_minus.
    if (n_plus != 0) {
        A(n_plus - 1, idx) += 1.0;
    }
    if (n_minus != 0) {
        A(n_minus - 1, idx) -= 1.0;
    }

    // New equation for the voltage source (C matrix part):
    // v_plus - v_minus = V_s
    if (n_plus != 0) {
        A(idx, n_plus - 1) += 1.0;
    }
    if (n_minus != 0) {
        A(idx, n_minus - 1) -= 1.0;
    }

    // Add the known voltage to the source vector 'z'
    z(idx) += _voltage;
}

void VoltageSource::stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const {
    if (_current_idx < 0) {
        throw std::runtime_error("Solver has not assigned a current index to voltage source " + _name);
    }
    const int n_plus = _nodes[0];
    const int n_minus = _nodes[1];
    const int idx = _current_idx;

    if (n_plus != 0)  { A(n_plus - 1, idx) += 1.0; }
    if (n_minus != 0) { A(n_minus - 1, idx) -= 1.0; }

    if (n_plus != 0)  { A(idx, n_plus - 1) += 1.0; }
    if (n_minus != 0) { A(idx, n_minus - 1) -= 1.0; }
    
    double phase_rad = _ac_phase * M_PI / 180.0;
    std::complex<double> ac_val = std::polar(_ac_mag, phase_rad);

    z(idx) += ac_val;
}

void VoltageSource::setAC(double mag, double phase) {
    _ac_mag = mag;
    _ac_phase = phase;
}

void VoltageSource::stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const {
    stampDC(A, z, name_map);
}

void VoltageSource::setTimeFunction(std::unique_ptr<TimeVaryingFunction> func) {
    _time_func = std::move(func);
}

void VoltageSource::updateValue(double time) {
    // If this source has a time function...
    if (_time_func) {
        // ...update its internal value for the current time step.
        _voltage = _time_func->getValue(time);
    }
}