#pragma once

#include <complex>
#include <string>
#include <vector>

#include "Circuit.hpp"
#include "imgui.h"
#include "implot.h"

/**
 * TimeDomainGraph - Encapsulates time-domain and frequency-domain graph
 * rendering
 *
 * Responsible for:
 * - Time-domain waveform plotting (AC analysis)
 * - Graph UI controls (node selection, time window, samples)
 * - Phase and amplitude calculations from AC solution
 */
class TimeDomainGraph {
 public:
  /**
   * Constructor
   * @param acSolution AC frequency domain solution (complex phasors)
   * @param circuit Reference to the circuit for component information
   * @param num_nodes Total number of nodes in the circuit
   */
  TimeDomainGraph(const Eigen::VectorXcd& acSolution, const Circuit& circuit,
                  int num_nodes);

  /**
   * Renders the AC time-domain graph visualization
   * Includes controls for node selection
   * Creates ImPlot graph showing voltage vs time
   */
  void renderNodeVoltageGraph();

  /**
   * Renders the AC time-domain graph visualization
   * Includes controls for voltage source current selection
   * Creates ImPlot graph showing current vs time
   */
  void renderVoltageSourceCurrentGraph();

  /**
   * Set the AC solution to render
   * Should be called after each AC analysis run
   */
  void setACsolution(const Eigen::VectorXcd& acSolution);

  /**
   * Set circuit reference
   */
  void setCircuit(const Circuit& circuit);

  /**
   * Set number of nodes
   */
  void setNumNodes(int num_nodes);

 private:
  const Eigen::VectorXcd* acSolution_;
  const Circuit* circuit_;
  int num_nodes_;

  // UI state variables
  int nodeToPlot_;
  int currentToPlot_ = 0;
  float freqHz_ = 50.0f;  // frequency in Hz
  float t0_;              // start time (s)
  int periods_ = 2;       // number of periods to show
  int samples_;           // number of samples

  /**
   * Generates time-domain samples from phasor representation
   * @param Vnode Complex voltage phasor
   * @param omega Angular frequency (rad/s)
   * @param t0 Start time
   * @param duration Total time duration
   * @param samples Number of samples to generate
   * @return Pair of vectors: (time_values, voltage_values)
   */
  std::pair<std::vector<double>, std::vector<double>> generateTimeDomainSamples(
      const std::complex<double>& Vnode, double omega, double t0,
      double duration, int samples);
};
