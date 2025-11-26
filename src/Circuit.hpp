#pragma once

#include <vector>
#include <memory>
#include <string>
#include "components/Component.hpp"
#include "components/Resistor.hpp"
#include "components/Capacitor.hpp"
#include "components/Inductor.hpp"
#include "components/VoltageSource.hpp"
#include "components/CurrentSource.hpp"
#include "components/VCCS.hpp"
#include "components/VCVS.hpp"
#include "components/CCCS.hpp"
#include "components/CCVS.hpp"
#include "AnalysisInfo.hpp"

class Circuit {
public:
    Circuit() = default;

    // --- Programmatic Building ---
    void addResistor(const std::string& name, double resistance, int n1, int n2);
    void addCapacitor(const std::string& name, double cap, int n1, int n2);
    void addInductor(const std::string& name, double ind, int n1, int n2);
    void addVoltageSource(const std::string& name, double voltage, int n1, int n2);
    void addCurrentSource(const std::string& name, double current, int n1, int n2);
    void addVCCS(const std::string& name, int n_plus, int n_minus, int nc_plus, int nc_minus, double gain);
    void addVCVS(const std::string& name, int n_plus, int n_minus, int nc_plus, int nc_minus, double gain);
    void addCCCS(const std::string& name, int n_plus, int n_minus, const std::string& v_control_name, double gain);
    void addCCVS(const std::string& name, int n_plus, int n_minus, const std::string& v_control_name, double gain);

    // --- Netlist Parsing ---
    // Parses a multi-line string in ngspice netlist format.
    void parseNetlist(const std::string& netlist_content);

    // --- Getters for Solver ---
    int getNodeCount() const { return _node_count; }
    int getVoltageSourceCount() const { return _vsource_count; }
    int getInductorCount() const { return _inductor_count; }
    int getVCVSCount() const { return _vcvs_count; }
    int getCCVSCount() const { return _ccvs_count; }
    const std::vector<std::unique_ptr<Component>>& getComponents() const {
        return _components;
    }
    const AnalysisInfo& getAnalysisInfo() const { return _analysis_info; }

private:
    void updateNodeCount(const std::vector<int>& nodes);

    std::vector<std::unique_ptr<Component>> _components; // Components vector
    int _node_count = 0;
    int _vsource_count = 0;
    int _inductor_count = 0;
    int _vcvs_count = 0;
    int _ccvs_count = 0;
    AnalysisInfo _analysis_info;
};