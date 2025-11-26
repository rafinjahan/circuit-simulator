#include "FunctionFactory.hpp"
#include <sstream>
#include "SinFunction.hpp"
// #include "SquareFunction.hpp"
// #include "TriangleFunction.hpp"

std::unique_ptr<TimeVaryingFunction> createTimeFunction(const std::string& def) {
    if (def.rfind("SIN(", 0) == 0) {
        std::string params_str = def.substr(4, def.length() - 5);
        std::stringstream ss(params_str);
        double vo, va, f;
        ss >> vo >> va >> f;
        return std::make_unique<SinFunction>(vo, va, f);

    // } else if (def.rfind("SQUARE(", 0) == 0) {
    //     std::string params_str = def.substr(7, def.length() - 8);
    //     std::stringstream ss(params_str);
    //     double v_low, v_high, freq, duty;
    //     ss >> v_low >> v_high >> freq >> duty;
    //     return std::make_unique<SquareFunction>(v_low, v_high, freq, duty);

    // } else if (def.rfind("TRIANGLE(", 0) == 0) {
    //     std::string params_str = def.substr(9, def.length() - 10);
    //     std::stringstream ss(params_str);
    //     double v_low, v_high, freq;
    //     ss >> v_low >> v_high >> freq;
    //     return std::make_unique<TriangleFunction>(v_low, v_high, freq);
    }

    return nullptr;
}