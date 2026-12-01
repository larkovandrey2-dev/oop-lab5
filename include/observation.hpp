#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

class Observation {
private:
    std::string city_;
    double temperature_;
    double humidity_;
    static std::size_t alive_count_;

public:
    Observation(const std::string& city, double temperature, double humidity);
    Observation(const Observation& other);
    Observation(Observation&& other) noexcept;
    Observation& operator=(const Observation& other) = default;
    Observation& operator=(Observation&& other) noexcept = default;
    ~Observation();

    const std::string& city() const;
    double temperature() const;
    double humidity() const;
    static std::size_t alive_count();

    bool operator<(const Observation& other) const;
    bool operator==(const Observation& other) const;

    friend std::ostream& operator<<(std::ostream& output, const Observation& observation);
};
