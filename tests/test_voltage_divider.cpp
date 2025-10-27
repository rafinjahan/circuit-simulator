#include <cmath>
#include <iostream>
#include <string>

#include "../src/Circuit.hpp"
#include "../src/MNASolver.hpp"

/**
 * Test: Voltage Divider Circuit
 *
 * Circuit:
 *   V1 (10V) -- R1 (1kΩ) -- Node1 -- R2 (2kΩ) -- GND
 *
 * Expected Results (Ohm's Law):
 *   Total Resistance = 1k + 2k = 3kΩ
 *   Current = V/R = 10V / 3kΩ = 0.00333 A (3.33 mA)
 *   Voltage at Node1 = I * R2 = 0.00333 * 2000 = 6.667 V
 *
 * This tests:
 * - Resistor stamping
 * - Voltage source stamping
 * - DC solver correctness
 */

bool test_voltage_divider() {
  std::cout << "\n=== Test: Voltage Divider ===" << std::endl;

  // Define netlist
  const std::string netlist = R"(
* Voltage Divider Test Circuit
V1 1 0 10V
R1 1 2 1000
R2 2 0 2000
)";

  // Parse circuit
  Circuit circuit;
  try {
    circuit.parseNetlist(netlist);
    std::cout << "✓ Netlist parsed successfully" << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "✗ Parse error: " << e.what() << std::endl;
    return false;
  }

  // Solve circuit
  Eigen::VectorXd solution;
  try {
    solution = MNASolver::solveDC(circuit);
    std::cout << "✓ Circuit solved successfully" << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "✗ Solver error: " << e.what() << std::endl;
    return false;
  }

  // Expected values
  const double expected_voltage_node1 = 10.0;   // Voltage source
  const double expected_voltage_node2 = 6.667;  // Voltage divider point
  const double expected_current =
      -0.00333;                   // Current through V1 (negative by convention)
  const double tolerance = 0.01;  // 1% tolerance

  // Get results
  const int num_nodes = circuit.getNodeCount();
  double voltage_node1 = solution(0);       // Node 1
  double voltage_node2 = solution(1);       // Node 2
  double current_v1 = solution(num_nodes);  // Current through V1

  // Verify Node 1 voltage
  std::cout << "\nNode 1 voltage: " << voltage_node1
            << " V (expected: " << expected_voltage_node1 << " V)" << std::endl;
  if (std::abs(voltage_node1 - expected_voltage_node1) > tolerance) {
    std::cerr << "✗ FAIL: Node 1 voltage out of tolerance" << std::endl;
    return false;
  }
  std::cout << "✓ PASS: Node 1 voltage correct" << std::endl;

  // Verify Node 2 voltage
  std::cout << "\nNode 2 voltage: " << voltage_node2
            << " V (expected: " << expected_voltage_node2 << " V)" << std::endl;
  if (std::abs(voltage_node2 - expected_voltage_node2) > tolerance) {
    std::cerr << "✗ FAIL: Node 2 voltage out of tolerance" << std::endl;
    return false;
  }
  std::cout << "✓ PASS: Node 2 voltage correct" << std::endl;

  // Verify current
  std::cout << "\nCurrent through V1: " << current_v1
            << " A (expected: " << expected_current << " A)" << std::endl;
  if (std::abs(current_v1 - expected_current) >
      tolerance * std::abs(expected_current)) {
    std::cerr << "✗ FAIL: Current out of tolerance" << std::endl;
    return false;
  }
  std::cout << "✓ PASS: Current correct" << std::endl;

  return true;
}

int main() {
  std::cout << "====================================" << std::endl;
  std::cout << "Circuit Simulator Test Suite" << std::endl;
  std::cout << "====================================" << std::endl;

  bool all_passed = true;

  // Run test
  if (!test_voltage_divider()) {
    all_passed = false;
  }

  // Summary
  std::cout << "\n====================================" << std::endl;
  if (all_passed) {
    std::cout << "✓ ALL TESTS PASSED" << std::endl;
    std::cout << "====================================" << std::endl;
    return 0;
  } else {
    std::cout << "✗ SOME TESTS FAILED" << std::endl;
    std::cout << "====================================" << std::endl;
    return 1;
  }
}
