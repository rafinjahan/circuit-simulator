#pragma once

#include "Component.hpp"
#include "../functions/FunctionFactory.hpp"

class VoltageSource : public Component {
public:
    // Connects from node n_plus to n_minus.
    VoltageSource(const std::string& name, double voltage, int n_plus, int n_minus)
        : Component(name, {n_plus, n_minus}), _voltage(voltage) {}

    void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const override;
    void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const override;
    void stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const override;

    // The solver will assign an index for the new current variable this
    // source introduces. This method allows the solver to inform the component
    // of its index before stamping.
    void setCurrentIndex(int index) { _current_idx = index; }
    int getCurrentIndex() const { return _current_idx; }
    
    double getVoltage() const { return _voltage; } // DC Voltage
    void setAC(double mag, double phase);

    // A "setter" for the parser to inject the time-varying behavior.
    void setTimeFunction(std::unique_ptr<TimeVaryingFunction> func);
    // A method for the solver to call at each time step.
    void updateValue(double time);

private:
    double _voltage;
    int _current_idx = -1; // Index for this source's current in the 'x' vector
    std::unique_ptr<TimeVaryingFunction> _time_func;

    // AC Params
    double _ac_mag = 0.0;
    double _ac_phase = 0.0;
};