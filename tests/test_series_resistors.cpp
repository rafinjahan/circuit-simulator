#include <cmath>
#include <iostream>
#include <string>

#include "../src/Circuit.hpp"
#include "../src/MNASolver.hpp"

/**
 * Test: Series Resistor Circuit
 *
 * Circuit:
 *   V1 (12V) -- R1 (100Ω) -- Node1 -- R2 (200Ω) -- Node2 -- R3 (300Ω) -- GND
 *
 * Expected Results:
 *   Total Resistance = 100 + 200 + 300 = 600Ω
 *   Current = V/R = 12V / 600Ω = 0.02 A (20 mA)
 *   Voltage at Node1 = 12 - (I * R1) = 12 - (0.02 * 100) = 10V
 *   Voltage at Node2 = 12 - (I * (R1+R2)) = 12 - (0.02 * 300) = 6V
 */

bool test_series_resistors() {
  std::cout << "\n=== Test: Series Resistors ===" << std::endl;

  const std::string netlist = R"(
* Series Resistor Test Circuit
V1 1 0 12V
R1 1 2 100
R2 2 3 200
R3 3 0 300
)";

  Circuit circuit;
  try {
    circuit.parseNetlist(netlist);
    std::cout << "✓ Netlist parsed successfully" << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "✗ Parse error: " << e.what() << std::endl;
    return false;
  }

  Eigen::VectorXd solution;
  try {
    solution = MNASolver::solveDC(circuit);
    std::cout << "✓ Circuit solved successfully" << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "✗ Solver error: " << e.what() << std::endl;
    return false;
  }

  const double expected_v1 = 12.0;
  const double expected_v2 = 10.0;
  const double expected_v3 = 6.0;
  const double tolerance = 0.01;

  double v1 = solution(0);
  double v2 = solution(1);
  double v3 = solution(2);

  std::cout << "\nNode 1 voltage: " << v1 << " V (expected: " << expected_v1
            << " V)" << std::endl;
  if (std::abs(v1 - expected_v1) > tolerance) {
    std::cerr << "✗ FAIL: Node 1 voltage out of tolerance" << std::endl;
    return false;
  }
  std::cout << "✓ PASS: Node 1 voltage correct" << std::endl;

  std::cout << "\nNode 2 voltage: " << v2 << " V (expected: " << expected_v2
            << " V)" << std::endl;
  if (std::abs(v2 - expected_v2) > tolerance) {
    std::cerr << "✗ FAIL: Node 2 voltage out of tolerance" << std::endl;
    return false;
  }
  std::cout << "✓ PASS: Node 2 voltage correct" << std::endl;

  std::cout << "\nNode 3 voltage: " << v3 << " V (expected: " << expected_v3
            << " V)" << std::endl;
  if (std::abs(v3 - expected_v3) > tolerance) {
    std::cerr << "✗ FAIL: Node 3 voltage out of tolerance" << std::endl;
    return false;
  }
  std::cout << "✓ PASS: Node 3 voltage correct" << std::endl;

  return true;
}

int main() {
  std::cout << "====================================" << std::endl;
  std::cout << "Series Resistors Test" << std::endl;
  std::cout << "====================================" << std::endl;

  if (test_series_resistors()) {
    std::cout << "\n====================================" << std::endl;
    std::cout << "✓ TEST PASSED" << std::endl;
    std::cout << "====================================" << std::endl;
    return 0;
  } else {
    std::cout << "\n====================================" << std::endl;
    std::cout << "✗ TEST FAILED" << std::endl;
    std::cout << "====================================" << std::endl;
    return 1;
  }
}
