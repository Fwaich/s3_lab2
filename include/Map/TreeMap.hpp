#pragma once

#include <optional>
#include "BinaryTree.hpp"
#include "Concepts.hpp"

template <typename TKey, typename TValue>
requires Comparable<TKey>
class Tree_Map : public IMap<TKey, TValue>
{
private:
    struct Key_Value {
        TKey key;
        std::optional<TValue> value;

        Key_Value(const TKey& k, TValue v) 
            : key(k), value(std::move(v)) {}

        Key_Value(const TKey& k) 
            : key(k), value(std::nullopt) {}

        bool operator<(const Key_Value& other) const {
            return key < other.key;
        }

        bool operator>(const Key_Value& other) const {
            return key > other.key;
        }

        bool operator==(const Key_Value& other) const {
            return key == other.key;
        }
    };

    BinaryTree<Key_Value> tree;

public:
    Tree_Map() = default;
    
    // size_t get_size() const override;
    
    Tree_Map<TKey, TValue>* add(const TKey& key, TValue value) override;
    Tree_Map<TKey, TValue>* clear() override;
    
    TValue get(const TKey& key) const override;
    
    bool update_value(const TKey& key, TValue) override;
    bool remove(const TKey& key) override;
    bool contains_key(const TKey& key) const override;

};

template <typename TKey, typename TValue>
requires Comparable<TKey>
Tree_Map<TKey, TValue>*  Tree_Map<TKey, TValue>::add(const TKey& key, TValue value) {
    Key_Value probe(key);
    
    if (tree.contains(probe)) return this;

    tree.add(Key_Value(key, value));
    return this;
}

template <typename TKey, typename TValue>
requires Comparable<TKey>
Tree_Map<TKey, TValue>*  Tree_Map<TKey, TValue>::clear() {
    tree.clear();
}

template <typename TKey, typename TValue>
requires Comparable<TKey>
TValue Tree_Map<TKey, TValue>::get(const TKey& key) const {
    Key_Value probe(key);
    const Key_Value* found = tree.find_ptr(probe);

    if (!found || !found->value.has_value()) {
        throw std::runtime_error("No such key");
    }

    return *(found->value);
}

template <typename TKey, typename TValue>
requires Comparable<TKey>
bool Tree_Map<TKey, TValue>::update_value(const TKey& key, TValue value) {
    Key_Value probe(key);
    Key_Value* found = tree.find_ptr(probe);

    if (found) {
        found->value = value;
        return true; 
    }
    return false;
}

template <typename TKey, typename TValue>
requires Comparable<TKey>
bool Tree_Map<TKey, TValue>::contains_key(const TKey& key) const {
    return tree.contains(Key_Value(key));
}

template <typename TKey, typename TValue>
requires Comparable<TKey>
bool Tree_Map<TKey, TValue>::remove(const TKey& key) {
    return tree.remove(Key_Value(key));
}