#pragma once
#include "TimeVaryingFunction.hpp"

// Implements a SIN function: offset + amplitude * sin(2*pi*f*t)
class SinFunction : public TimeVaryingFunction {
public:
    SinFunction(double offset, double amplitude, double frequency);
    double getValue(double time) const override;
private:
    double _offset, _amplitude, _frequency;
};