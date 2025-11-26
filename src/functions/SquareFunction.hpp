#pragma once
#include "TimeVaryingFunction.hpp"

// Implements a SQUARE wave based on user-defined parameters.
class SquareFunction : public TimeVaryingFunction {
public:
    SquareFunction(double v_low, double v_high, double frequency, double duty_cycle);
    double getValue(double time) const override;
private:
    double _v_low, _v_high, _frequency, _duty_cycle;
};