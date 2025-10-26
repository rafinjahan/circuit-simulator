#include <iostream>
#include <string>
#include <vector>
#include <iomanip> // For std::fixed and std::setprecision

#include "Circuit.hpp"
#include "MNASolver.hpp"
#include "components/VoltageSource.hpp"
#include "components/Inductor.hpp"

int main() {
    // Define the circuit using an ngspice-compatible netlist format.
    const std::string netlist = R"(
* Simple Test Circuit for DC Analysis (default example from falstad.com)
V1 1 0 5V
R1 1 2 10
L1 1 3 1
C1 2 3 15u
R2 3 0 100
)";

    // Step 1: Create and parse the circuit
    Circuit circuit;
    try {
        circuit.parseNetlist(netlist);
        std::cout << "Successfully parsed the netlist." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error during parsing: " << e.what() << std::endl;
        return 1;
    }

    // Step 2: Solve the circuit
    try {
        Eigen::VectorXd solution = MNASolver::solveDC(circuit);

        // Step 3: Interpret and print the results
        std::cout << "\n--- DC Simulation Results ---" << std::endl;
        std::cout << std::fixed << std::setprecision(4);

        // The solution vector 'x' contains node voltages first, then currents.
        const int num_nodes = circuit.getNodeCount();

        // Print node voltages
        for (int i = 0; i < num_nodes; ++i) {
            std::cout << "Voltage at Node " << (i + 1) << ": " << solution(i) << " V" << std::endl;
        }
        
        // Print currents through voltage sources and inductors
        std::vector<std::string> current_names;
        for (const auto& comp : circuit.getComponents()) {
            if (dynamic_cast<VoltageSource*>(comp.get()) || dynamic_cast<Inductor*>(comp.get())) {
                current_names.push_back(comp->getName());
            }
        }
        
        int current_idx_offset = num_nodes;
        for(size_t i = 0; i < current_names.size(); ++i) {
             std::cout << "Current through " << current_names[i] << ": " 
                       << solution(current_idx_offset + i) << " A" << std::endl;
        }

    } catch (const std::runtime_error& e) {
        std::cerr << "\nRuntime Error during simulation: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}