#include "TriangleFunction.hpp"
#include <cmath> // For fmod

TriangleFunction::TriangleFunction(double v_low, double v_high, double frequency)
    : _v_low(v_low), _v_high(v_high), _frequency(frequency) {}

double TriangleFunction::getValue(double time) const {
    if (_frequency <= 0.0) {
        return _v_low;
    }

    const double period = 1.0 / _frequency;
    const double half_period = period / 2.0;
    const double amplitude = _v_high - _v_low;
    const double time_in_period = fmod(time, period);

    // Check if we are in the rising or falling portion of the wave
    if (time_in_period < half_period) {
        // Rising slope
        const double slope = amplitude / half_period;
        return _v_low + slope * time_in_period;
    } else {
        // Falling slope
        const double slope = -amplitude / half_period;
        // Time relative to the start of the falling edge
        const double time_in_fall = time_in_period - half_period;
        return _v_high + slope * time_in_fall;
    }
}