#include "criterion.hpp"

#include <cmath>
#include <stdexcept>

TemperatureBelow::TemperatureBelow(double limit) : limit_(limit) {
    if (!std::isfinite(limit)) {
        throw std::invalid_argument("Invalid temperature limit");
    }
}

bool TemperatureBelow::matches(const Observation& observation) const {
    return observation.temperature() < limit_;
}

bool AllObservations::matches(const Observation&) const {
    return true;
}
