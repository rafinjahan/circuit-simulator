#include "Graph.hpp"

#include <cmath>

Graph::Graph(const Eigen::VectorXcd& acSolution, const Circuit& circuit,
             int num_nodes)
    : acSolution_(&acSolution),  // copy, for no dangling pointer
      circuit_(&circuit),
      num_nodes_(num_nodes),
      nodeToPlot_(1),
      freqHz_(50.0f),
      t0_(0.0f),
      periods_(2),
      samples_(400) {}

void Graph::setACsolution(const Eigen::VectorXcd& acSolution) {
  acSolution_ = &acSolution;
}

void Graph::setCircuit(const Circuit& circuit) { circuit_ = &circuit; }

// void Graph::setNumNodes(int num_nodes) { num_nodes_ = num_nodes; }
void Graph::setNumNodes(int num_nodes) {
  num_nodes_ = num_nodes;
  if (nodeToPlot_ > num_nodes_) {
    nodeToPlot_ = num_nodes_;
  }
  if (nodeToPlot_ < 1 && num_nodes_ > 0) {
    nodeToPlot_ = 1;
  }
}

std::pair<std::vector<double>, std::vector<double>>
Graph::generateTimeDomainSamples(const std::complex<double>& Vphasor,
                                 double omega, double t0, double duration,
                                 int samples) {
  std::vector<double> t_vals(samples);
  std::vector<double> v_vals(samples);

  double Vpeak = std::abs(Vphasor);  // peak amplitude
  double phase = std::arg(Vphasor);  // radians

  for (int i = 0; i < samples; ++i) {
    double t = t0 + duration * i / (samples - 1);
    t_vals[i] = t;
    v_vals[i] = Vpeak * std::sin(omega * t + phase);
  }

  return {std::move(t_vals), std::move(v_vals)};
}

void Graph::renderACGraph() {
  if (acSolution_->size() == 0 || !circuit_ || num_nodes_ <= 0) {
    ImGui::Text("Graph data not available");
    return;
  }

  // ===========================
  // ImPlot time-domain waveform
  // ===========================
  ImGui::SliderInt("Node index", &nodeToPlot_, 1, num_nodes_);
  ImGui::SliderInt("Periods", &periods_, 1, 50);
  ImGui::Text("Frequency: %.2f Hz", freqHz_);

  // for future control
  if (freqHz_ <= 0.0f) freqHz_ = 50.0f;
  if (periods_ <= 0) periods_ = 2;

  int idx_node = nodeToPlot_ - 1;

  if (idx_node < 0 || idx_node >= num_nodes_ ||
      idx_node >= static_cast<int>(acSolution_->size())) {
    ImGui::Text("Invalid node index or no AC solution data");
    return;
  }

  const double f = static_cast<double>(freqHz_);
  const double omega = 2.0 * M_PI * f;
  const double T = 1.0 / f;
  const double duration = static_cast<double>(periods_) * T;

  // Complex phasor for selected node (assumed PEAK value)
  std::complex<double> Vphasor = (*acSolution_)(idx_node);
  const double Vpeak = std::abs(Vphasor);
  const double Vrms = Vpeak / std::sqrt(2.0);

  ImGui::Text("Node V_%d: Vpeak = %.6f V, Vrms = %.6f V, phase = %.3f rad",
              nodeToPlot_, Vpeak, Vrms, std::arg(Vphasor));

  // ===============================
  // time-domain samples
  // (this will change whenever nodeToPlot_ or periods_ changes)
  // ===============================
  // Generate samples
  auto [t_vals, v_vals] =
      generateTimeDomainSamples(Vphasor, omega, t0_, duration, samples_);

  if (ImPlot::BeginPlot("Voltage (peak) vs Time")) {
    ImPlot::SetupAxes("Time (s)", "Voltage (V)");

    ImPlot::SetupAxesLimits(static_cast<double>(t0_),
                            static_cast<double>(t0_) + duration, -1.2 * Vpeak,
                            +1.2 * Vpeak, ImPlotCond_Always);

    std::string label = "V_" + std::to_string(nodeToPlot_);
    ImPlot::PlotLine(label.c_str(), t_vals.data(), v_vals.data(), samples_);

    ImPlot::EndPlot();
  }
}
