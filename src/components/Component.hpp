#pragma once

#include <string>
#include <vector>
#include <complex>
#include <map>
#include <Eigen/Dense>

// Abstract base class for any circuit component.
class Component {
public:
    // Constructor takes a unique name and the list of nodes it connects to.
    Component(const std::string& name, const std::vector<int>& nodes)
        : _name(name), _nodes(nodes) {}

    // Virtual destructor is crucial for base classes with virtual methods.
    virtual ~Component() = default;

    // Pure virtual function for DC analysis (real matrices).
    virtual void stampDC(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map) const = 0;

    // Pure virtual function for AC analysis (complex matrices).
    virtual void stampAC(Eigen::MatrixXcd& A, Eigen::VectorXcd& z, double omega, const std::map<std::string, int>& name_map) const = 0;

    virtual void stampTRAN(Eigen::MatrixXd& A, Eigen::VectorXd& z, const std::map<std::string, int>& name_map, double h) const = 0;

    virtual void updateState(const Eigen::VectorXd& x) {}

    // Getters
    const std::string& getName() const { return _name; }
    const std::vector<int>& getNodes() const { return _nodes; }
    size_t getNodeCount() const { return _nodes.size(); }

protected:
    std::string _name;
    std::vector<int> _nodes; // Node IDs this component is connected to
};