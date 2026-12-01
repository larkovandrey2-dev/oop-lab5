#include "observation_array.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

ObservationArray::ObservationArray(const ObservationArray& other) {
    reserve(other.capacity_);
    for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }
    size_ = other.size_;
}

ObservationArray::ObservationArray(ObservationArray&& other) noexcept {
    swap(other);
}

ObservationArray& ObservationArray::operator=(const ObservationArray& other) {
    if (this != &other) {
        ObservationArray copy(other);
        swap(copy);
    }
    return *this;
}

ObservationArray& ObservationArray::operator=(ObservationArray&& other) noexcept {
    if (this != &other) {
        ObservationArray moved(std::move(other));
        swap(moved);
    }
    return *this;
}

void ObservationArray::swap(ObservationArray& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void ObservationArray::reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }

    auto new_data = std::make_unique<std::weak_ptr<const Observation>[]>(new_capacity);
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    data_ = std::move(new_data);
    capacity_ = new_capacity;
}

void ObservationArray::add(std::weak_ptr<const Observation> observation) {
    if (size_ == capacity_) {
        if (capacity_ == 0) {
            reserve(1);
        } else {
            reserve(capacity_ * 2);
        }
    }
    data_[size_] = observation;
    ++size_;
}

std::size_t ObservationArray::size() const { return size_; }
std::size_t ObservationArray::capacity() const { return capacity_; }
bool ObservationArray::empty() const { return size_ == 0; }

std::weak_ptr<const Observation> ObservationArray::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Observation index out of range");
    }
    return data_[index];
}

std::ostream& operator<<(std::ostream& output, const ObservationArray& array) {
    output << array.size_ << '\n';
    for (std::size_t i = 0; i < array.size_; ++i) {
        if (auto observation = array.data_[i].lock()) {
            output << *observation << '\n';
        } else {
            output << "запись удалена\n";
        }
    }
    return output;
}
