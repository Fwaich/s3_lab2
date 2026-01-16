#pragma once
#include <functional>
#include "Concepts.hpp"

template <typename V>
requires Comparable<V> && AddSub<V>
struct Range {
    V left;
    V right;

    bool contains(const V& value) const {
        return value >= left && value <= right;
    }

    // bool operator==(const Range<V>& other) const {
    //     return left == other.left && right == other.right;
    // }

    // bool operator==(const V& value) const {
    //     return contains(value);
    // }
};

namespace std {
    template<typename V>
    struct hash<Range<V>> {
        size_t operator()(const Range<V>& r) const {
            return std::hash<V>()(r.left) * 31 + std::hash<V>()(r.right);
        }
    };
}

