#include "observation.hpp"

#include <cmath>
#include <ostream>
#include <stdexcept>
#include <utility>

std::size_t Observation::alive_count_ = 0;

Observation::Observation(const std::string& city, double temperature, double humidity) :
    city_(city),
    temperature_(temperature),
    humidity_(humidity) {
    if (!std::isfinite(temperature) || !std::isfinite(humidity) ||
        humidity < 0 || humidity > 100) {
        throw std::invalid_argument("Invalid temperature or humidity");
    }
    ++alive_count_;
}

Observation::Observation(const Observation& other) :
    city_(other.city_),
    temperature_(other.temperature_),
    humidity_(other.humidity_) {
    ++alive_count_;
}

Observation::Observation(Observation&& other) noexcept :
    city_(std::move(other.city_)),
    temperature_(other.temperature_),
    humidity_(other.humidity_) {
    ++alive_count_;
}

Observation::~Observation() {
    --alive_count_;
}

const std::string& Observation::city() const { return city_; }
double Observation::temperature() const { return temperature_; }
double Observation::humidity() const { return humidity_; }
std::size_t Observation::alive_count() { return alive_count_; }

bool Observation::operator<(const Observation& other) const {
    return temperature_ < other.temperature_;
}

bool Observation::operator==(const Observation& other) const {
    return temperature_ == other.temperature_;
}

std::ostream& operator<<(std::ostream& output, const Observation& observation) {
    return output << observation.city_ << ' ' << observation.temperature_
                  << ' ' << observation.humidity_;
}
