#pragma once

#include "observation.hpp"

class Criterion {
public:
    virtual ~Criterion() = default;
    virtual bool matches(const Observation& observation) const = 0;
};

class TemperatureBelow : public Criterion {
private:
    double limit_;

public:
    explicit TemperatureBelow(double limit);
    bool matches(const Observation& observation) const override;
};

class AllObservations : public Criterion {
public:
    bool matches(const Observation& observation) const override;
};
