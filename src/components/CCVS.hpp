#pragma once
#include "Component.hpp"

// H-Source: Current Controlled Voltage Source
// Netlist: Hname n+ n- Vcontrol_name value
class CCVS : public Component {
public:
    CCVS(const std::string& name, int n_plus, int n_minus, const std::string& v_control_name, double gain)
        : Component(name, {n_plus, n_minus}), _control_name(v_control_name), _transresistance(gain) {}

    void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const override;
    void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const override;
    void stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const override;

    void setCurrentIndex(int index) { _current_idx = index; }
    int getCurrentIndex() const { return _current_idx; }

private:
    std::string _control_name;
    double _transresistance; // Gain 'h' (Volts per Amp, i.e., Ohms)
    int _current_idx = -1;
};