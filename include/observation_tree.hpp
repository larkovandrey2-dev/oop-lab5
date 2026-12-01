#pragma once

#include "criterion.hpp"
#include "observation_array.hpp"

#include <cstddef>
#include <memory>

class ObservationTree {
private:
    struct Node;
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;

    static bool add_node(std::unique_ptr<Node>& node, const Observation& observation);
    static bool remove_node(std::unique_ptr<Node>& node, const Observation& sample);
    static std::shared_ptr<const Observation> take_min(std::unique_ptr<Node>& node);
    static std::size_t node_height(const Node* node);
    static void collect(const Node* node, const Criterion& criterion,
                        ObservationArray& result, bool reverse);

public:
    ObservationTree();
    ObservationTree(const ObservationTree& other) = delete;
    ObservationTree& operator=(const ObservationTree& other) = delete;
    ObservationTree(ObservationTree&& other) noexcept;
    ObservationTree& operator=(ObservationTree&& other) noexcept;
    ~ObservationTree();

    bool add(const Observation& observation);
    bool remove(const Observation& sample);
    std::weak_ptr<const Observation> find(const Observation& sample) const;
    std::size_t size() const;
    std::size_t height() const;
    bool empty() const;

    ObservationArray select(const Criterion& criterion, bool reverse = false) const;
};
