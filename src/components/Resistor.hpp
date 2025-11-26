#pragma once

#include "Component.hpp"

class Resistor : public Component {
public:
    Resistor(const std::string& name, double resistance, int n1, int n2)
        : Component(name, {n1, n2}), _resistance(resistance) {}

    void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const override;
    void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const override;
    void stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const override;
    double getResistance() const { return _resistance; }

private:
    double _resistance;
};