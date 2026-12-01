#pragma once

#include "observation.hpp"

#include <cstddef>
#include <iosfwd>
#include <memory>

class ObservationArray {
private:
    std::unique_ptr<std::weak_ptr<const Observation>[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void reserve(std::size_t new_capacity);
    void swap(ObservationArray& other) noexcept;

public:
    ObservationArray() = default;
    ObservationArray(const ObservationArray& other);
    ObservationArray(ObservationArray&& other) noexcept;
    ObservationArray& operator=(const ObservationArray& other);
    ObservationArray& operator=(ObservationArray&& other) noexcept;
    ~ObservationArray() = default;

    void add(std::weak_ptr<const Observation> observation);
    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;
    std::weak_ptr<const Observation> operator[](std::size_t index) const;

    friend std::ostream& operator<<(std::ostream& output, const ObservationArray& array);
};
