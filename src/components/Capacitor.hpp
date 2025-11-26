#pragma once

#include "Component.hpp"

class Capacitor : public Component {
public:
    Capacitor(const std::string& name, double capacitance, int n1, int n2)
        : Component(name, {n1, n2}), _capacitance(capacitance) {}

    void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const override;
    void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const override;
    void stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const override;

    void updateState(const Eigen::VectorXd& x) override;
    double getCapacitance() const { return _capacitance; }

private:
    double _capacitance;
    double _prev_voltage = 0.0;
};