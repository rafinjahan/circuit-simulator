#include "Circuit.hpp"
#include <sstream>
#include <algorithm>
#include <iostream>
#include "Utils.hpp"
#include "components/CurrentSource.hpp"

void Circuit::updateNodeCount(int n1, int n2) {
    _node_count = std::max({_node_count, n1, n2});
}

// --- Public Methods for Programmatic Building ---
void Circuit::addResistor(const std::string& name, double r, int n1, int n2) {
    _components.push_back(std::make_unique<Resistor>(name, r, n1, n2));
    updateNodeCount(n1, n2);
}

void Circuit::addCapacitor(const std::string& name, double c, int n1, int n2) {
    _components.push_back(std::make_unique<Capacitor>(name, c, n1, n2));
    updateNodeCount(n1, n2);
}

void Circuit::addInductor(const std::string& name, double l, int n1, int n2) {
    _components.push_back(std::make_unique<Inductor>(name, l, n1, n2));
    updateNodeCount(n1, n2);
    _inductor_count++;
}

void Circuit::addVoltageSource(const std::string& name, double v, int n1, int n2) {
    _components.push_back(std::make_unique<VoltageSource>(name, v, n1, n2));
    updateNodeCount(n1, n2);
    _vsource_count++;
}

void Circuit::addCurrentSource(const std::string& name, double i, int n1, int n2) {
    _components.push_back(std::make_unique<CurrentSource>(name, i, n1, n2));
    updateNodeCount(n1, n2);
}

// --- Public Method for Netlist Parsing ---
void Circuit::parseNetlist(const std::string& netlist_content) {
    std::stringstream ss(netlist_content);
    std::string line;

    // The first line is reserved for title.
    std::getline(ss, line); 

    while (std::getline(ss, line)) {
        // Trim leading/trailing whitespace
        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);

        if (line.empty() || line[0] == '*' || line[0] == '.') {
            // Skip comments, control cards, and empty lines
            continue;
        }

        std::stringstream line_ss(line);
        std::string name, n1_str, n2_str, val_str;
        char type = std::toupper(line[0]);

        try {
            switch (type) {
                case 'R':
                    line_ss >> name >> n1_str >> n2_str >> val_str;
                    addResistor(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
                    break;
                case 'V':
                    line_ss >> name >> n1_str >> n2_str >> val_str;
                    addVoltageSource(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
                    break;
                case 'I':
                    line_ss >> name >> n1_str >> n2_str >> val_str;
                    addCurrentSource(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
                    break;
                case 'C':
                     line_ss >> name >> n1_str >> n2_str >> val_str;
                    addCapacitor(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
                    break;
                case 'L':
                     line_ss >> name >> n1_str >> n2_str >> val_str;
                    addInductor(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
                    break;
                default:
                    std::cerr << "Warning: Skipping unsupported component type: " << type << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Warning: Could not parse line: '" << line << "'. Error: " << e.what() << std::endl;
        }
    }
}