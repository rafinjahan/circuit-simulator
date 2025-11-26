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

        // Control parsing
        if (line[0] == '.') {
            std::stringstream line_ss(line);
            std::string card_type;
            line_ss >> card_type;

            // Transform to uppercase to be case-insensitive
            std::transform(card_type.begin(), card_type.end(), card_type.begin(), ::toupper);

            if (card_type == ".AC") {
                _analysis_info.analysis_type = AnalysisInfo::AC;
                
                // Format: .AC [DEC/OCT/LIN] [POINTS] [START] [STOP]
                // Example: .AC DEC 10 1 10k
                std::string scale_str;
                line_ss >> scale_str;
                
                // Detect Scale
                std::transform(scale_str.begin(), scale_str.end(), scale_str.begin(), ::toupper);
                if (scale_str == "DEC") _analysis_info.ac_scale = AnalysisInfo::DEC;
                else if (scale_str == "OCT") _analysis_info.ac_scale = AnalysisInfo::OCT;
                else if (scale_str == "LIN") _analysis_info.ac_scale = AnalysisInfo::LIN;
                else {
                    // Fallback if scale is missing (e.g. just ".AC 1k") - treat as single point LIN
                    // This supports the legacy format slightly
                    _analysis_info.ac_scale = AnalysisInfo::LIN;
                    _analysis_info.ac_points = 1;
                    _analysis_info.ac_start_freq = parseValue(scale_str); // Treat 1st arg as freq
                    _analysis_info.ac_stop_freq = _analysis_info.ac_start_freq;
                    continue; 
                }

                std::string pts, start, stop;
                line_ss >> pts >> start >> stop;
                
                if (!pts.empty())   _analysis_info.ac_points = std::stoi(pts);
                if (!start.empty()) _analysis_info.ac_start_freq = parseValue(start);
                if (!stop.empty())  _analysis_info.ac_stop_freq = parseValue(stop);

            } else if (card_type == ".TRAN") {
                _analysis_info.analysis_type = AnalysisInfo::TRAN;
                std::string step_str, stop_str;
                line_ss >> step_str >> stop_str;
                if (!step_str.empty()) _analysis_info.tran_time_step = parseValue(step_str);
                if (!stop_str.empty()) _analysis_info.tran_stop_time = parseValue(stop_str);
            }

            continue; 
        }

        std::stringstream line_ss(line);
        std::string name, n1_str, n2_str, val_str;
        char type = std::toupper(line[0]);

        try {
            switch (type) {
                case 'V':
                    {
                        line_ss >> name >> n1_str >> n2_str;
                        std::getline(line_ss, val_str); // Read rest of line
                        trim(val_str);

                        // A. Look for AC definition
                        double ac_mag = 0.0;
                        double ac_phase = 0.0;
                        size_t ac_pos = val_str.find("AC");
                        
                        if (ac_pos != std::string::npos) {
                            // Parse the AC values after "AC"
                            std::stringstream ac_ss(val_str.substr(ac_pos + 2));
                            ac_ss >> ac_mag;
                            // Attempt to read phase, default to 0 if missing
                            if (!(ac_ss >> ac_phase)) ac_phase = 0.0;

                            // Remove the AC part from the string so we can parse DC/TRAN
                            val_str = val_str.substr(0, ac_pos);
                            trim(val_str);
                        }

                        // B. Create Component (Initial DC/TRAN setup)
                        if (val_str.find('(') != std::string::npos) {
                            // It's a time function (SIN, PULSE, etc)
                            addVoltageSource(name, 0, std::stoi(n1_str), std::stoi(n2_str));
                            auto* ptr = dynamic_cast<VoltageSource*>(_components.back().get());
                            auto time_func = createTimeFunction(val_str);
                            if (ptr && time_func) ptr->setTimeFunction(std::move(time_func));
                        } else {
                            // It's a simple DC value (or empty if line was just "V1 1 0 AC 1")
                            double dc_val = val_str.empty() ? 0.0 : parseValue(val_str);
                            addVoltageSource(name, dc_val, std::stoi(n1_str), std::stoi(n2_str));
                        }

                        // C. Apply AC values
                        auto* ptr = dynamic_cast<VoltageSource*>(_components.back().get());
                        if (ptr) ptr->setAC(ac_mag, ac_phase);
                    }
                    break;
                case 'I':
                    {
                        line_ss >> name >> n1_str >> n2_str;
                        std::getline(line_ss, val_str);
                        trim(val_str);

                        double ac_mag = 0.0;
                        double ac_phase = 0.0;
                        size_t ac_pos = val_str.find("AC");
                        
                        if (ac_pos != std::string::npos) {
                            std::stringstream ac_ss(val_str.substr(ac_pos + 2));
                            ac_ss >> ac_mag;
                            if (!(ac_ss >> ac_phase)) ac_phase = 0.0;
                            val_str = val_str.substr(0, ac_pos);
                            trim(val_str);
                        }

                        if (val_str.find('(') != std::string::npos) {
                            addCurrentSource(name, 0, std::stoi(n1_str), std::stoi(n2_str));
                            auto* ptr = dynamic_cast<CurrentSource*>(_components.back().get());
                            auto time_func = createTimeFunction(val_str);
                            if (ptr && time_func) ptr->setTimeFunction(std::move(time_func));
                        } else {
                            double dc_val = val_str.empty() ? 0.0 : parseValue(val_str);
                            addCurrentSource(name, dc_val, std::stoi(n1_str), std::stoi(n2_str));
                        }

                        auto* ptr = dynamic_cast<CurrentSource*>(_components.back().get());
                        if (ptr) ptr->setAC(ac_mag, ac_phase);
                    }
                    break;
                case 'R':
                    line_ss >> name >> n1_str >> n2_str >> val_str;
                    addResistor(name, parseValue(val_str), std::stoi(n1_str), std::stoi(n2_str));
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