#include "observation_tree.hpp"

#include <utility>

struct ObservationTree::Node {
    std::shared_ptr<const Observation> data;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(const Observation& observation) :
        data(std::make_shared<Observation>(observation)) {}
};

ObservationTree::ObservationTree() = default;
ObservationTree::~ObservationTree() = default;

ObservationTree::ObservationTree(ObservationTree&& other) noexcept :
    root_(std::move(other.root_)),
    size_(other.size_) {
    other.size_ = 0;
}

ObservationTree& ObservationTree::operator=(ObservationTree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = other.size_;
        other.size_ = 0;
    }
    return *this;
}

bool ObservationTree::add(const Observation& observation) {
    if (!add_node(root_, observation)) {
        return false;
    }
    ++size_;
    return true;
}

bool ObservationTree::add_node(std::unique_ptr<Node>& node, const Observation& observation) {
    if (!node) {
        node = std::make_unique<Node>(observation);
        return true;
    }
    if (observation < *node->data) {
        return add_node(node->left, observation);
    }
    if (*node->data < observation) {
        return add_node(node->right, observation);
    }
    return false;
}

std::weak_ptr<const Observation> ObservationTree::find(const Observation& sample) const {
    const Node* node = root_.get();
    while (node) {
        if (sample < *node->data) {
            node = node->left.get();
        } else if (*node->data < sample) {
            node = node->right.get();
        } else {
            return node->data;
        }
    }
    return {};
}

bool ObservationTree::remove(const Observation& sample) {
    if (!remove_node(root_, sample)) {
        return false;
    }
    --size_;
    return true;
}

bool ObservationTree::remove_node(std::unique_ptr<Node>& node, const Observation& sample) {
    if (!node) {
        return false;
    }
    if (sample < *node->data) {
        return remove_node(node->left, sample);
    }
    if (*node->data < sample) {
        return remove_node(node->right, sample);
    }

    if (node->left && node->right) {
        node->data = take_min(node->right);
    } else {
        std::unique_ptr<Node> removed = std::move(node);
        if (removed->left) {
            node = std::move(removed->left);
        } else {
            node = std::move(removed->right);
        }
    }
    return true;
}

std::shared_ptr<const Observation> ObservationTree::take_min(std::unique_ptr<Node>& node) {
    if (node->left) {
        return take_min(node->left);
    }

    std::shared_ptr<const Observation> data = std::move(node->data);
    std::unique_ptr<Node> removed = std::move(node);
    node = std::move(removed->right);
    return data;
}

std::size_t ObservationTree::size() const { return size_; }
bool ObservationTree::empty() const { return size_ == 0; }

std::size_t ObservationTree::node_height(const Node* node) {
    if (!node) {
        return 0;
    }
    std::size_t left_height = node_height(node->left.get());
    std::size_t right_height = node_height(node->right.get());
    if (left_height > right_height) {
        return left_height + 1;
    }
    return right_height + 1;
}

std::size_t ObservationTree::height() const {
    return node_height(root_.get());
}

void ObservationTree::collect(const Node* node, const Criterion& criterion,
                              ObservationArray& result, bool reverse) {
    if (!node) {
        return;
    }

    if (reverse) {
        collect(node->right.get(), criterion, result, reverse);
    } else {
        collect(node->left.get(), criterion, result, reverse);
    }
    if (criterion.matches(*node->data)) {
        result.add(node->data);
    }
    if (reverse) {
        collect(node->left.get(), criterion, result, reverse);
    } else {
        collect(node->right.get(), criterion, result, reverse);
    }
}

ObservationArray ObservationTree::select(const Criterion& criterion, bool reverse) const {
    ObservationArray result;
    collect(root_.get(), criterion, result, reverse);
    return result;
}
