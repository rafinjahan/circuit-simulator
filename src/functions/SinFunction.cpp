#define _USE_MATH_DEFINES // For M_PI
#include <cmath>
#include "SinFunction.hpp"

SinFunction::SinFunction(double offset, double amplitude, double frequency)
    : _offset(offset), _amplitude(amplitude), _frequency(frequency) {}

double SinFunction::getValue(double time) const {
    // Standard sine wave equation
    return _offset + _amplitude * std::sin(2.0 * M_PI * _frequency * time);
}