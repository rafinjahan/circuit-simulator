#include "Circuit.hpp"
#include <sstream>
#include <algorithm>
#include <iostream>
#include "Utils.hpp"

static void trim(std::string& s) {
    s.erase(0, s.find_first_not_of(" \t\r\n"));
    s.erase(s.find_last_not_of(" \t\r\n") + 1);
}

void Circuit::updateNodeCount(const std::vector<int>& nodes) {
    for (int node_idx : nodes) {
        if (node_idx > _node_count) {
            _node_count = node_idx;
        }
    }
}

// --- Public Methods for Programmatic Building ---
void Circuit::addResistor(const std::string& name, double r, int n1, int n2) {
    _components.push_back(std::make_unique<Resistor>(name, r, n1, n2));
    updateNodeCount({n1, n2});
}

void Circuit::addCapacitor(const std::string& name, double c, int n1, int n2) {
    _components.push_back(std::make_unique<Capacitor>(name, c, n1, n2));
    updateNodeCount({n1, n2});
}

void Circuit::addInductor(const std::string& name, double l, int n1, int n2) {
    _components.push_back(std::make_unique<Inductor>(name, l, n1, n2));
    updateNodeCount({n1, n2});
    _inductor_count++;
}

void Circuit::addVoltageSource(const std::string& name, double v, int n1, int n2) {
    _components.push_back(std::make_unique<VoltageSource>(name, v, n1, n2));
    updateNodeCount({n1, n2});
    _vsource_count++;
}

void Circuit::addCurrentSource(const std::string& name, double i, int n1, int n2) {
    _components.push_back(std::make_unique<CurrentSource>(name, i, n1, n2));
    updateNodeCount({n1, n2});
}

void Circuit::addVCCS(const std::string& name, int n_plus, int n_minus, int nc_plus, int nc_minus, double gain) {
    _components.push_back(std::make_unique<VCCS>(name, n_plus, n_minus, nc_plus, nc_minus, gain));
    updateNodeCount({n_plus, n_minus, nc_plus, nc_minus});
}

void Circuit::addVCVS(const std::string& name, int n_plus, int n_minus, int nc_plus, int nc_minus, double gain) {
    _components.push_back(std::make_unique<VCVS>(name, n_plus, n_minus, nc_plus, nc_minus, gain));
    updateNodeCount({n_plus, n_minus, nc_plus, nc_minus});
    _vcvs_count++; // Increment the new counter
}

void Circuit::addCCCS(const std::string& name, int n_plus, int n_minus, const std::string& v_control_name, double gain) {
    _components.push_back(std::make_unique<CCCS>(name, n_plus, n_minus, v_control_name, gain));
    updateNodeCount({n_plus, n_minus});
}

void Circuit::addCCVS(const std::string& name, int n_plus, int n_minus, const std::string& v_control_name, double gain) {
    _components.push_back(std::make_unique<CCVS>(name, n_plus, n_minus, v_control_name, gain));
    updateNodeCount({n_plus, n_minus});
    _ccvs_count++;
}

// --- Public Method for Netlist Parsing ---
void Circuit::parseNetlist(const std::string& netlist_content) {
    std::stringstream ss(netlist_content);
    std::string line;

    // The first line is reserved for title.
    std::getline(ss, line); 

    while (std::getline(ss, line)) {
        // Trim leading/trailing whitespace
        trim(line);

        if (line.empty() || line[0] == '*') {
            // Skip comments, and empty lines
            continue;
        }

        if (line[0] == '.') {
            // Control logic
            std::stringstream line_ss(line);
            std::string card_type;
            line_ss >> card_type;

            if (card_type == ".AC") {
                _analysis_info.analysis_type = AnalysisInfo::AC;

                // The next word should be the frequency.
                std::string freq_str;
                line_ss >> freq_str;
                if (!freq_str.empty()) {
                    _analysis_info.ac_frequency = parseValue(freq_str);
                } else {
                    std::cerr << "Warning: .AC card found but no frequency specified." << std::endl;
                }
            } else if (card_type == ".TRAN") {
                _analysis_info.analysis_type = AnalysisInfo::TRAN;

                std::string step_str, stop_str;
                line_ss >> step_str >> stop_str;

                if (!step_str.empty()) {
                    _analysis_info.tran_time_step = parseValue(step_str);
                }
                if (!stop_str.empty()) {
                    _analysis_info.tran_stop_time = parseValue(stop_str);
                }
            }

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
                    line_ss >> name >> n1_str >> n2_str;
                    std::getline(line_ss, val_str);
                    trim(val_str);
                    // Check if the value is a function definition
                    if (val_str.find('(') != std::string::npos) {
                        // 1. Create the source component with a placeholder value
                        addVoltageSource(name, 0, std::stoi(n1_str), std::stoi(n2_str));
                        // 2. Get a pointer to the component we just added
                        auto* source_ptr = dynamic_cast<VoltageSource*>(_components.back().get());
                        // 3. Use the factory to create the function object
                        auto time_func = createTimeFunction(val_str);
                        // 4. Inject the function into the component
                        if (source_ptr && time_func) {
                            source_ptr->setTimeFunction(std::move(time_func));
                        }
                    } else {
                        // If not a function, it's a simple DC value
                        addVoltageSource(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
                    }
                    break;
                case 'I':
                    line_ss >> name >> n1_str >> n2_str;
                    std::getline(line_ss, val_str);
                    trim(val_str);
                    if (val_str.find('(') != std::string::npos) {
                        addCurrentSource(name, 0, std::stoi(n1_str), std::stoi(n2_str));
                        auto* source_ptr = dynamic_cast<CurrentSource*>(_components.back().get());
                        auto time_func = createTimeFunction(val_str);
                        if (source_ptr && time_func) {
                            source_ptr->setTimeFunction(std::move(time_func));
                        }
                    } else {
                        addCurrentSource(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
                    }
                    break;
                case 'C':
                    line_ss >> name >> n1_str >> n2_str >> val_str;
                    addCapacitor(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
                    break;
                case 'L':
                    line_ss >> name >> n1_str >> n2_str >> val_str;
                    addInductor(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
                    break;
                case 'G':
                    {
                        std::string nc_plus_str, nc_minus_str;
                        line_ss >> name >> n1_str >> n2_str >> nc_plus_str >> nc_minus_str >> val_str;
                        addVCCS(name, std::stoi(n1_str), std::stoi(n2_str), 
                                    std::stoi(nc_plus_str), std::stoi(nc_minus_str), parseValue(val_str));
                    }
                    break;
                case 'E':
                    {
                        std::string nc_plus_str, nc_minus_str;
                        line_ss >> name >> n1_str >> n2_str >> nc_plus_str >> nc_minus_str >> val_str;
                        addVCVS(name, std::stoi(n1_str), std::stoi(n2_str),
                                    std::stoi(nc_plus_str), std::stoi(nc_minus_str), parseValue(val_str));
                    }
                    break;
                case 'F':
                    {
                        std::string v_control_name;
                        line_ss >> name >> n1_str >> n2_str >> v_control_name >> val_str;
                        addCCCS(name, std::stoi(n1_str), std::stoi(n2_str), v_control_name, parseValue(val_str));
                    }
                    break;
                case 'H':
                    {
                        std::string v_control_name;
                        line_ss >> name >> n1_str >> n2_str >> v_control_name >> val_str;
                        addCCVS(name, std::stoi(n1_str), std::stoi(n2_str), v_control_name, parseValue(val_str));
                    }
                    break;
                default:
                    std::cerr << "Warning: Skipping unsupported component type: " << type << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Warning: Could not parse line: '" << line << "'. Error: " << e.what() << std::endl;
        }
    }
}