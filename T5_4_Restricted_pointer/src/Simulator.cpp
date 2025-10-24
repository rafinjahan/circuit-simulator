#include "Simulator.hpp"

#include <algorithm>
#include <cmath>
#include <unordered_map>

// ------------------ internal helpers for AC ------------------

using CMat = Eigen::MatrixXcd;
using CVec = Eigen::VectorXcd;

static void stampY(CMat& Y, int n1, int n2, cplx y) {
  // n1,n2 are node numbers where 0 means ground.
  // We build a conductance-like stamp into Y, but indices in Y are (node-1)
  // because node 0 (ground) is omitted.
  if (n1 != 0) Y(n1 - 1, n1 - 1) += y;
  if (n2 != 0) Y(n2 - 1, n2 - 1) += y;
  if (n1 != 0 && n2 != 0) {
    Y(n1 - 1, n2 - 1) -= y;
    Y(n2 - 1, n1 - 1) -= y;
  }
}

// ------------------ Simulator ctor ------------------

Simulator::Simulator()
    : supplyNode_(1),
      supplyVolt_(5.0f),
      nodeCount_(1)  // node 0 = ground
{
  // node 0 visual position + default voltage
  nodes_.push_back(NodeData{100.f, 300.f});
  nodeVoltages_.push_back(0.0);
}

// ------------------ ensureNode & layout ------------------

void Simulator::ensureNode(int idx) {
  if (idx >= nodeCount_) {
    for (int i = nodeCount_; i <= idx; ++i) {
      float x = 200.f + 80.f * static_cast<float>(i);
      float y = 150.f + 40.f * static_cast<float>(i);
      nodes_.push_back(NodeData{x, y});
      nodeVoltages_.push_back(0.0);
    }
    nodeCount_ = idx + 1;
  }
}

int Simulator::getNodeCount() const { return nodeCount_; }

NodeData Simulator::getNodePos(int idx) const {
  if (idx < 0 || idx >= nodeCount_) {
    return NodeData{0.f, 0.f};
  }
  return nodes_[idx];
}

void Simulator::moveNode(int idx, float dx, float dy) {
  if (idx < 0 || idx >= nodeCount_) return;
  nodes_[idx].x += dx;
  nodes_[idx].y += dy;
}

// ------------------ Resistors / supply ------------------

void Simulator::addResistor(int a, int b, float rOhm) {
  if (a == b) return;
  if (a < 0) a = 0;
  if (b < 0) b = 0;
  if (rOhm <= 0.f) rOhm = 0.001f;

  ensureNode(std::max(a, b));

  resistors_.push_back(ResistorComponent{a, b, rOhm});
}

const std::vector<ResistorComponent>& Simulator::getResistors() const {
  return resistors_;
}

int Simulator::getSupplyNode() const { return supplyNode_; }

void Simulator::setSupplyNode(int n) {
  if (n < 1) n = 1;  // don't allow 0 == ground
  ensureNode(n);
  supplyNode_ = n;
}

float Simulator::getSupplyVoltage() const { return supplyVolt_; }

void Simulator::setSupplyVoltage(float v) { supplyVolt_ = v; }

// ------------------ DC-ish solver for UI ------------------
//
// We'll do a purely resistive nodal solve with one ideal source from
// supplyNode_ to ground at supplyVolt_. This is the same basic approach
// we used earlier: modified nodal, but simplified since there's only one
// voltage source to ground.
//
// Output goes to nodeVoltages_ (real values).

void Simulator::solve() {
  // make sure nodeVoltages_ is large enough
  if ((int)nodeVoltages_.size() < nodeCount_) {
    nodeVoltages_.resize(nodeCount_, 0.0);
  }

  // Build mapping of "unknown" nodes.
  // Node 0 is ground (0 V).
  // supplyNode_ is clamped to supplyVolt_.
  std::vector<int> nodeToEq(nodeCount_, -1);
  int eqCount = 0;
  for (int n = 1; n < nodeCount_; ++n) {
    if (n == supplyNode_) continue;
    nodeToEq[n] = eqCount++;
  }

  if (eqCount == 0) {
    // Only ground and maybe supply node exist.
    nodeVoltages_[0] = 0.0;
    if (supplyNode_ >= 0 && supplyNode_ < nodeCount_) {
      nodeVoltages_[supplyNode_] = supplyVolt_;
    }
    return;
  }

  // Build G matrix and RHS.
  Eigen::MatrixXd G = Eigen::MatrixXd::Zero(eqCount, eqCount);
  Eigen::VectorXd rhs = Eigen::VectorXd::Zero(eqCount);

  auto isKnown = [&](int n) { return (n == 0) || (n == supplyNode_); };

  auto knownVoltage = [&](int n) -> double {
    if (n == 0) return 0.0;
    if (n == supplyNode_) return (double)supplyVolt_;
    return 0.0;
  };

  auto stampG = [&](int ni, int nj, double g) {
    if (ni < 0 || ni >= nodeCount_ || ni == nj) return;
    int ei = nodeToEq[ni];
    int ej = nodeToEq[nj];

    if (ei >= 0) {
      // +g * Vi
      G(ei, ei) += g;

      // -g * Vj
      if (ej >= 0) {
        G(ei, ej) -= g;
      } else if (isKnown(nj)) {
        rhs(ei) += g * knownVoltage(nj);
      }
    }
  };

  // Stamp all resistors as conductances
  for (const auto& r : resistors_) {
    double g = 1.0 / (double)r.r_ohm;
    stampG(r.a, r.b, g);
    stampG(r.b, r.a, g);
  }

  // Solve G * v = rhs
  Eigen::VectorXd x;
  {
    Eigen::ColPivHouseholderQR<Eigen::MatrixXd> solver(G);
    x = solver.solve(rhs);
  }

  // write solution back
  if (nodeVoltages_.size() < (size_t)nodeCount_) {
    nodeVoltages_.resize(nodeCount_, 0.0);
  }

  nodeVoltages_[0] = 0.0;
  if (supplyNode_ >= 0 && supplyNode_ < nodeCount_) {
    nodeVoltages_[supplyNode_] = supplyVolt_;
  }

  for (int n = 1; n < nodeCount_; ++n) {
    int ei = nodeToEq[n];
    if (ei >= 0 && ei < x.size()) {
      nodeVoltages_[n] = x(ei);
    }
  }
}

const std::vector<double>& Simulator::getNodeVoltages() const {
  return nodeVoltages_;
}

// ------------------ AC solver you provided ------------------
//
// This computes the steady-state phasor voltages at a given frequency.
// It treats capacitors/inductors as frequency-dependent impedances.
// Wires are stamped as very large conductance (1 / 1e-9 Ohm).
// Voltage sources get special rows/cols (classic MNA).
//
// NOTE: This 'runAC' uses a flat netlist of Components and a max node index;
// it does NOT automatically mirror the GUI resistors_/supplyNode_ state.
// You can build that netlist externally before calling runAC().

SimResult Simulator::runAC(const std::vector<Component>& net, double freqHz,
                           int maxNode) {
  SimResult r;
  const double w = 2.0 * M_PI * freqHz;

  // Count voltage sources
  int m = 0;
  for (auto& c : net) {
    if (c.type == CompType::VSource) m++;
  }

  int N = std::max(0, maxNode);  // highest node index in the circuit
  int dim = N + m;

  // A is the MNA matrix, z is the source vector
  CMat A = CMat::Zero(dim, dim);
  CVec z = CVec::Zero(dim);

  // assign each VSource a row/col after the node equations
  int k = 0;
  std::unordered_map<std::string, int> vsIndex;
  for (auto& c : net) {
    if (c.type == CompType::VSource) {
      vsIndex[c.name] = k++;
    }
  }

  for (auto& c : net) {
    switch (c.type) {
      case CompType::Resistor:
        if (c.value > 0.0) {
          stampY(A, c.n1, c.n2, cplx(1.0 / c.value, 0.0));
        }
        break;

      case CompType::Capacitor:
        // admittance = j*w*C
        stampY(A, c.n1, c.n2, cplx(0.0, w * c.value));
        break;

      case CompType::Inductor:
        // admittance = 1 / (j*w*L) = -j/(wL)
        if (c.value > 0.0) {
          stampY(A, c.n1, c.n2, 1.0 / cplx(0.0, w * c.value));
        }
        break;

      case CompType::Wire:
        // near-short. Big conductance.
        stampY(A, c.n1, c.n2, cplx(1.0 / 1e-9, 0.0));
        break;

      case CompType::VSource: {
        int si = vsIndex[c.name];
        int row = N + si;  // index in MNA for that source

        // rows/cols that enforce V(n1)-V(n2) = source voltage
        if (c.n1 != 0) {
          A(row, c.n1 - 1) = cplx(1.0, 0.0);
          A(c.n1 - 1, row) = cplx(1.0, 0.0);
        }
        if (c.n2 != 0) {
          A(row, c.n2 - 1) = cplx(-1.0, 0.0);
          A(c.n2 - 1, row) = cplx(-1.0, 0.0);
        }

        double ph = c.phaseDeg * M_PI / 180.0;
        z(row) = cplx(c.value * std::cos(ph), c.value * std::sin(ph));
      } break;
    }
  }

  try {
    CVec x = A.fullPivLu().solve(z);

    r.nodeV.assign(maxNode + 1, cplx(0.0, 0.0));
    for (int i = 1; i <= maxNode; ++i) {
      // node i maps to x(i-1)
      if (i - 1 < x.size()) {
        r.nodeV[i] = x(i - 1);
      }
    }

    r.ok = true;
    r.log.clear();
  } catch (...) {
    r.ok = false;
    r.log = "Solve failed";
  }

  return r;
}
