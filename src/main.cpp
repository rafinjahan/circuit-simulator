#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <complex>
#include <cmath>
#include <fstream>

#include "Circuit.hpp"
#include "MNASolver.hpp"
#include "AnalysisInfo.hpp"

// Helper to print DC results
void print_dc_results(const Circuit& circuit, const Eigen::VectorXd& solution) {
    std::cout << "\n--- DC Simulation Results ---" << std::endl;
    std::cout << std::fixed << std::setprecision(4);

    const int num_nodes = circuit.getNodeCount();

    // Print node voltages
    for (int i = 0; i < num_nodes; ++i) {
        std::cout << "V(" << (i + 1) << "): " << solution(i) << " V" << std::endl;
    }

    // Print currents through components that have them
    int current_idx_offset = num_nodes;
    for (const auto& comp : circuit.getComponents()) {
        // Use dynamic_cast to check if the component is one of the types
        // that introduces an unknown current.
        if (dynamic_cast<VoltageSource*>(comp.get()) ||
            dynamic_cast<Inductor*>(comp.get()) ||
            dynamic_cast<VCVS*>(comp.get()) ||
            dynamic_cast<CCVS*>(comp.get())) {
            
            std::cout << "I(" << comp->getName() << "): " 
                      << solution(current_idx_offset++) << " A" << std::endl;
        }
    }
}

// Helper to print AC Sweep results
void print_ac_results(const Circuit& circuit, const std::vector<std::pair<double, Eigen::VectorXcd>>& results) {
    std::string filename = "ac_results.csv";
    std::ofstream outfile(filename);

    std::cout << "\n--- AC Simulation Results ---" << std::endl;
    std::cout << "Data saved to " << filename << std::endl;

    // 1. Create CSV Header
    outfile << "Freq(Hz),";
    // Node voltages
    for (int i = 0; i < circuit.getNodeCount(); ++i) {
        outfile << "|V(" << (i + 1) << ")|,Ph(V" << (i + 1) << "),";
    }
    // Currents
    std::map<int, std::string> current_idx_to_name;
    for (const auto& comp : circuit.getComponents()) {
        if (auto* c = dynamic_cast<VoltageSource*>(comp.get())) { current_idx_to_name[c->getCurrentIndex()] = "I(" + c->getName() + ")"; }
        if (auto* c = dynamic_cast<Inductor*>(comp.get()))      { current_idx_to_name[c->getCurrentIndex()] = "I(" + c->getName() + ")"; }
        if (auto* c = dynamic_cast<VCVS*>(comp.get()))          { current_idx_to_name[c->getCurrentIndex()] = "I(" + c->getName() + ")"; }
        if (auto* c = dynamic_cast<CCVS*>(comp.get()))          { current_idx_to_name[c->getCurrentIndex()] = "I(" + c->getName() + ")"; }
    }
    for(const auto& pair : current_idx_to_name) {
        outfile << "|" << pair.second << "|,Ph(" << pair.second << "),";
    }
    outfile << std::endl;

    // 2. Write Data Rows
    for (const auto& entry : results) {
        double freq = entry.first;
        const Eigen::VectorXcd& x = entry.second;

        outfile << freq << ",";

        // Loop through all unknowns in the solution vector
        for (int i = 0; i < x.size(); ++i) {
            double mag = std::abs(x(i));
            double phase_rad = std::arg(x(i));
            double phase_deg = phase_rad * 180.0 / M_PI;
            
            outfile << mag << "," << phase_deg << ",";
        }
        outfile << std::endl;
    }
}

// Helper to print TRAN analysis results
void print_transient_results(const Circuit& circuit, const AnalysisInfo& info, const std::vector<Eigen::VectorXd>& results) {
    std::string filename = "transient_results.csv";
    std::ofstream outfile(filename);

    std::cout << "\n--- Transient Simulation Results ---" << std::endl;
    std::cout << "Data saved to " << filename << std::endl;

    // --- Create Header ---
    outfile << "Time,";
    // Node voltages
    for (int i = 0; i < circuit.getNodeCount(); ++i) {
        outfile << "V(" << (i + 1) << "),";
    }
    // Component currents
    std::map<int, std::string> current_idx_to_name;
    for (const auto& comp : circuit.getComponents()) {
        if (auto* c = dynamic_cast<VoltageSource*>(comp.get())) { current_idx_to_name[c->getCurrentIndex()] = "I(" + c->getName() + ")"; }
        if (auto* c = dynamic_cast<Inductor*>(comp.get()))      { current_idx_to_name[c->getCurrentIndex()] = "I(" + c->getName() + ")"; }
        if (auto* c = dynamic_cast<VCVS*>(comp.get()))          { current_idx_to_name[c->getCurrentIndex()] = "I(" + c->getName() + ")"; }
        if (auto* c = dynamic_cast<CCVS*>(comp.get()))          { current_idx_to_name[c->getCurrentIndex()] = "I(" + c->getName() + ")"; }
    }
    for(const auto& pair : current_idx_to_name) {
        outfile << pair.second << ",";
    }
    outfile << std::endl;

    // --- Write Data ---
    double t = 0;
    for (const auto& x_t : results) {
        outfile << t << ",";
        for (int i = 0; i < x_t.size(); ++i) {
            outfile << x_t(i) << ",";
        }
        outfile << std::endl;
        t += info.tran_time_step;
    }
}

void simulate_and_print(const std::string& title, const std::string& netlist) {
    std::cout << "======================================================" << std::endl;
    std::cout << "Running Simulation: " << title << std::endl;
    std::cout << "======================================================" << std::endl;

    Circuit circuit;
    try {
        circuit.parseNetlist(netlist);
        std::cout << "Successfully parsed the netlist." << std::endl;

        const auto& info = circuit.getAnalysisInfo();
        switch (info.analysis_type) {
            case AnalysisInfo::DC:
                {
                    Eigen::VectorXd solution = MNASolver::solveDC(circuit);
                    print_dc_results(circuit, solution);
                }
                break;
            case AnalysisInfo::AC:
                {
                    auto results = MNASolver::solveAC(circuit, info);
                    print_ac_results(circuit, results);
                }
                break;
            case AnalysisInfo::TRAN:
                {
                    auto results = MNASolver::solveTRAN(circuit, info);
                    print_transient_results(circuit, info, results);
                }
                break;
        }
    } catch (const std::exception& e) {
        std::cerr << "\n*** ERROR during simulation: " << e.what() << " ***" << std::endl;
    }
    std::cout << "\n\n";
}

void run_falstad_dc_example() {
    const std::string netlist = R"(
* Simple RLC Test Circuit for DC Analysis
V1 1 0 5V
R1 1 2 10
L1 1 3 1
C1 2 3 15u
R2 3 0 100
)";
    simulate_and_print("Falstad RLC DC Test", netlist);
}

void run_transient_rc_example() {
    const std::string netlist = R"(
* RC Low-Pass Filter - Transient Analysis
Vin 1 0 SIN(0 1 200000)
R1 1 2 10k
C1 2 0 1nF
.TRAN 0.05us 25us
)";
    simulate_and_print("Transient RC Filter Test", netlist);
}

int main() {
    run_falstad_dc_example();
    run_transient_rc_example();
    return 0;
}