#pragma once
#include "Component.hpp"

// E-Source: Voltage Controlled Voltage Source
// Netlist: Ename n+ n- nc+ nc- gain
class VCVS : public Component {
public:
    VCVS(const std::string& name, int n_plus, int n_minus, int nc_plus, int nc_minus, double gain)
        : Component(name, {n_plus, n_minus, nc_plus, nc_minus}), _gain(gain) {}

    void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const override;
    void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const override;
    void stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const override;

    // The solver needs to tell this component its position in the matrix
    void setCurrentIndex(int index) { _current_idx = index; }
    int getCurrentIndex() const { return _current_idx; }

private:
    double _gain;
    int _current_idx = -1;
};