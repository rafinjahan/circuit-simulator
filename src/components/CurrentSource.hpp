#pragma once

#include "Component.hpp"

class CurrentSource : public Component {
public:
    // Connects from node n_plus to n_minus.
    CurrentSource(const std::string& name, double current, int n_plus, int n_minus)
        : Component(name, {n_plus, n_minus}), _current(current) {}

    void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const override;
    void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const override;

    double getCurrent() const { return _current; }

private:
    double _current;
};