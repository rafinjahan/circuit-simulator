#pragma once

#include <Eigen/Dense>
#include <complex>
#include <string>
#include <vector>

// --------- basic component modeling for AC ---------

using cplx = std::complex<double>;

enum class CompType { Resistor, Capacitor, Inductor, Wire, VSource };

struct Component {
  // Human-readable name like "V1", "R3", etc.
  std::string name;

  // Node numbers (0 = ground). Matches what runAC expects.
  int n1;
  int n2;

  // Value meaning:
  //  - Resistor: Ohms
  //  - Capacitor: Farads
  //  - Inductor: Henry
  //  - Wire: (ignored except to force short)
  //  - VSource: Voltage amplitude (RMS or peak; you treat it as phasor
  //  magnitude)
  double value;

  // Only meaningful for VSource: source phase in degrees
  double phaseDeg;

  CompType type;
};

// Result of AC analysis
struct SimResult {
  bool ok = false;
  std::string log;
  // nodeV[i] = complex voltage of node i (node 0 is ground = 0)
  std::vector<cplx> nodeV;
};

// --------- schematic / GUI node data ---------

struct NodeData {
  float x;
  float y;
};

// Resistor for the DC-ish / topology editing UI.
// This maps to the "resistor tool" in the left panel.
struct ResistorComponent {
  int a;
  int b;
  float r_ohm;
};

// --------- simulator class that App.cpp talks to ---------

class Simulator {
 public:
  Simulator();

  // GUI editing / circuit building -------------
  void addResistor(int a, int b, float rOhm);

  int getSupplyNode() const;
  void setSupplyNode(int n);

  float getSupplyVoltage() const;
  void setSupplyVoltage(float v);

  int getNodeCount() const;
  void ensureNode(int idx);

  NodeData getNodePos(int idx) const;
  void moveNode(int idx, float dx, float dy);

  const std::vector<ResistorComponent>& getResistors() const;

  // Solving ------------------------------------

  // Called by App::update()
  // We'll do a simple DC node-voltage solve to populate nodeVoltages_.
  // (AC run is separate.)
  void solve();

  // nodeVoltages_ is a plain real DC voltage estimate for UI display
  const std::vector<double>& getNodeVoltages() const;

  // Full AC analysis (frequency domain, complex voltages)
  // You already wrote this math.
  SimResult runAC(const std::vector<Component>& net, double freqHz,
                  int maxNode);

 private:
  // supply info
  int supplyNode_;
  float supplyVolt_;

  // node topology / layout
  int nodeCount_;
  std::vector<NodeData> nodes_;               // GUI positions
  std::vector<ResistorComponent> resistors_;  // resistors between nodes

  // cached scalar voltages (DC-ish, for UI panel)
  std::vector<double> nodeVoltages_;
};
