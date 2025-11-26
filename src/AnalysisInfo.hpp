#pragma once

#include <string>

struct AnalysisInfo {
    enum Type { DC, AC, TRAN };
    enum AcScale { LIN, DEC, OCT }; // AC Sweep type
    Type analysis_type = DC;

    // AC Params
    AcScale ac_scale = DEC;
    double ac_start_freq = 0.0;
    double ac_stop_freq = 0.0;
    int ac_points = 0;

    // TRAN Params
    double tran_stop_time = 0.0;
    double tran_time_step = 1e-9; // Max time step
};