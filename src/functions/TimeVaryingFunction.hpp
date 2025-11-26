#pragma once

class TimeVaryingFunction {
public:
    virtual ~TimeVaryingFunction() = default;
    virtual double getValue(double time) const = 0;
};