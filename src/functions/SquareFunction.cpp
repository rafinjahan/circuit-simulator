#include "SquareFunction.hpp"
#include <cmath> // For fmod

SquareFunction::SquareFunction(double v_low, double v_high, double frequency, double duty_cycle)
    : _v_low(v_low), _v_high(v_high), _frequency(frequency), _duty_cycle(duty_cycle) {}

double SquareFunction::getValue(double time) const {
    // Handle edge case of zero frequency
    if (_frequency <= 0.0) {
        return _v_low;
    }

    const double period = 1.0 / _frequency;
    // Find where the current time falls within a single period
    const double time_in_period = fmod(time, period);
    
    // Check if we are in the "high" portion of the duty cycle
    if (time_in_period < period * _duty_cycle) {
        return _v_high;
    } else {
        return _v_low;
    }
}