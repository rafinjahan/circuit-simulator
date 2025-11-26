#pragma once
#include <string>
#include <memory>
#include "TimeVaryingFunction.hpp"

// Takes a function definition string (e.g., "SIN(0 1 500)") and returns
// a unique_ptr to the corresponding concrete function object.
std::unique_ptr<TimeVaryingFunction> createTimeFunction(const std::string& definition);