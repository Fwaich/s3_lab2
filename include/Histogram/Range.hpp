#pragma once
#include <functional>
#include <concepts>

template<typename V>
concept Comparable = requires(V a, V b) {
    {a == b} -> std::convertible_to<bool>;
    {a != b} -> std::convertible_to<bool>;
    {a < b} -> std::convertible_to<bool>;
    {a > b} -> std::convertible_to<bool>;
    {a <= b} -> std::convertible_to<bool>;
    {a >= b} -> std::convertible_to<bool>;
    {a + b} -> std::convertible_to<V>;//отдельный концепт
    {a - b} -> std::convertible_to<V>;//отдельный концепт
};

template <typename V>
requires Comparable<V>
struct Range {
    V left;
    V right;

    bool contains(const V& value) const {
        return value >= left && value <= right;
    }

    bool operator==(const Range<V>& other) const {
        return left == other.left && right == other.right;
    }

    bool operator==(const V& value) const {
        return contains(value);
    }
};

namespace std {
    template<typename V>
    struct hash<Range<V>> {
        size_t operator()(const Range<V>& r) const {
            return std::hash<V>()(r.left) * 31 + std::hash<V>()(r.right);
        }
    };
}

