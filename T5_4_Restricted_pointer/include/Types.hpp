
#ifndef TYPES_HPP
#define TYPES_HPP

#include <complex>
#include <string>
#include <vector>
using cplx = std::complex<double>;
enum class CompType { Resistor, Capacitor, Inductor, VSource, Wire };
struct Component {
  std::string name{"R1"};
  CompType type{CompType::Resistor};
  int n1{1};
  int n2{0};
  double value{1000.0};  // R [ohm], C [F], L [H], or V amplitude [V]
  double phaseDeg{0.0};  // for VSource only
};
struct SimSettings {
  double freqHz{50.0};
  int maxNode{3};
};

#endif  // TYPES_HPP