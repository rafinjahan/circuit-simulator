#pragma once
#include "TimeVaryingFunction.hpp"

// Implements a TRIANGLE wave with a 50% rise/fall time.
class TriangleFunction : public TimeVaryingFunction {
public:
    TriangleFunction(double v_low, double v_high, double frequency);
    double getValue(double time) const override;
private:
    double _v_low, _v_high, _frequency;
};