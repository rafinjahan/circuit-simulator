#pragma once

#include <string>

struct AnalysisInfo {
    enum Type { DC, AC, TRAN };
    Type analysis_type = DC;
    double ac_frequency = 0.0;
    double tran_stop_time = 0.0;
    double tran_time_step = 1e-9; // Max time step
};