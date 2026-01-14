#pragma once

#include "BinaryTree.hpp"

template <typename TKey, typename TValue>
class Tree_Map : public IMap<TKey, TValue>
{
private:
    struct Key_Value {
        TKey key;
        TValue value;

        Key_Value(const TKey& k, const TValue& v) 
            : key(k), value(v) {}
    };

    BinaryTree<Key_Value> tree;

public:
    Tree_Map();
    
    size_t get_size() const override;
    
    Tree_Map<TKey, TValue>* add(const TKey& key, const TValue& value) override;
    
    TValue get(const TKey& key) const override;
    
    bool contains_key(const TKey& key) const override;
    bool remove(const TKey& key) override;

};

template <typename TKey, typename TValue>
Tree_Map<TKey, TValue>::Tree_Map() {}

template <typename TKey, typename TValue>
Tree_Map<TKey, TValue>*  Tree_Map<TKey, TValue>::add(const TKey& key, const TValue& value) {
    
}