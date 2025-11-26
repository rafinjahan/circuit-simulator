#pragma once
#include "Component.hpp"

// G-Source: Voltage Controlled Current Source
// Netlist: Gname n+ n- nc+ nc- gain
class VCCS : public Component {
public:
    VCCS(const std::string& name, int n_plus, int n_minus, int nc_plus, int nc_minus, double gain)
        : Component(name, {n_plus, n_minus, nc_plus, nc_minus}), _transconductance(gain) {}

    void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const override;
    void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const override;
    void stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const override;

private:
    double _transconductance; // Gain g (A/V)
};