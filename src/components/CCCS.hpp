#pragma once
#include "Component.hpp"

// F-Source: Current Controlled Current Source
// Netlist: Fname n+ n- Vcontrol_name value
class CCCS : public Component {
public:
    CCCS(const std::string& name, int n_plus, int n_minus, const std::string& v_control_name, double gain)
        : Component(name, {n_plus, n_minus}), _control_name(v_control_name), _gain(gain) {}

    void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const override;
    void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const override;
    void stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const override;

private:
    std::string _control_name;
    double _gain;
};