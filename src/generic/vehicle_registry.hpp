#ifndef VEHICLE_REGISTRY_HPP
#define VEHICLE_REGISTRY_HPP

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class vehicle_registry {

private:

    std::vector<T> items_;

public:

    void add(T item) {
        items_.push_back(std::move(item));
    }

    const T& at(std::size_t index) const {
        return items_.at(index);
    }

    T& at(std::size_t index) {
        return items_.at(index);
    }

    std::size_t size() const noexcept {
        return items_.size();
    }

    bool empty() const noexcept {
        return items_.empty();
    }

    const std::vector<T>& items() const noexcept {
        return items_;
    }
};

#endif