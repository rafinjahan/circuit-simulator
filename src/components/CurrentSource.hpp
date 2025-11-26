#pragma once

#include "Component.hpp"
#include "../functions/FunctionFactory.hpp"

class CurrentSource : public Component {
public:
    // Connects from node n_plus to n_minus.
    CurrentSource(const std::string& name, double current, int n_plus, int n_minus)
        : Component(name, {n_plus, n_minus}), _current(current) {}

    void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const override;
    void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const override;
    void stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const override;

    double getCurrent() const { return _current; }
    void setAC(double mag, double phase);

    // A "setter" for the parser to inject the time-varying behavior.
    void setTimeFunction(std::unique_ptr<TimeVaryingFunction> func);
    // A method for the solver to call at each time step.
    void updateValue(double time);

private:
    double _current;
    std::unique_ptr<TimeVaryingFunction> _time_func;

    // AC Params
    double _ac_mag = 0.0;
    double _ac_phase = 0.0;
};