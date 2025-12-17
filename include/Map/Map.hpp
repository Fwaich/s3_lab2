#pragma once
#include <stdexcept>
#include "Sequences.hpp"

template <typename TKey, typename TValue>
class IMap 
{
public:
    virtual ~IMap() = default;

    virtual size_t get_size() = 0;
    virtual size_t get_capacity() = 0;
    
    virtual void add(TKey key, TValue value) = 0;
    virtual void remove(TKey key) = 0;

    virtual TValue get(TKey key) = 0;

    virtual bool contains_key(TKey key) = 0;
};

template <typename TKey, typename TValue>
class Map : public IMap<TKey, TValue>
{
private:
    struct Key_Value {
        TKey key;
        TValue value;

        Key_Value(const TKey& k, const TValue& v) : key(k), value(v) {}
    };

    Array_Sequence<List_Sequence<Key_Value>> buckets; 
    std::function<size_t(TKey)> hash_function;
    size_t size;
    size_t capacity;

private:
    void rehash();

public:
    Map(std::function<size_t(TKey)> hash_function, size_t capacity = 16);
    
    size_t get_size() override;
    size_t get_capacity() override;
    
    void add(TKey key, TValue value) override;
    void remove(TKey key) override;

    TValue get(TKey key) override;

    bool contains_key(TKey key) override;

};

template <typename TKey, typename TValue>
Map<TKey, TValue>::Map(std::function<size_t(TKey)> hash_function, size_t capacity)
    : hash_function(hash_function), size(0), 
    capacity(capacity), buckets(capacity) {
}

template <typename TKey, typename TValue>
void Map<TKey, TValue>::rehash() {
    if (size < capacity * 2) return;

    auto old_buckets = std::move(buckets);
    capacity *= 2;
    buckets = Array_Sequence<List_Sequence<Key_Value>>(capacity);

    size = 0;
    for (size_t i = 0; i < old_buckets.get_size(); i++) {
        auto& bucket = old_buckets.get(i);
        for (size_t j = 0; j < bucket.get_size(); j++) {
            auto& kv = bucket.get(j);
            this->add(kv.key, kv.value);
        }        
    }
}

template <typename TKey, typename TValue>
size_t Map<TKey, TValue>::get_size() {
    return size;
}

template <typename TKey, typename TValue>
size_t Map<TKey, TValue>::get_capacity() {
    return capacity;
}

template <typename TKey, typename TValue>
void Map<TKey, TValue>::add(TKey key, TValue value) {
    size_t index = hash_function(key) % capacity;

    auto& bucket = buckets.get(index);

    for (size_t i = 0; i < bucket.get_size(); i++){
        Key_Value& kv = bucket.get(i);
        if (kv.key == key) {
            bucket.set(i,Key_Value(key, value));
            return; 
        }
    }

    bucket.append(Key_Value(key, value));
    size++;
    this->rehash();
}

template <typename TKey, typename TValue>
void Map<TKey, TValue>::remove(TKey key) {
    size_t index = hash_function(key) % capacity;

    auto& bucket = buckets.get(index);

    for (size_t i = 0; i < bucket.get_size(); i++){
        Key_Value& kv = bucket.get(i);
        if (kv.key == key) {
            bucket.remove(i); 
            size--;
            return;
        }
    }
}

template <typename TKey, typename TValue>
TValue Map<TKey, TValue>::get(TKey key) {
    size_t index = hash_function(key) % capacity;

    auto& bucket = buckets.get(index);

    for (size_t i = 0; i < bucket.get_size(); i++){
        Key_Value& kv = bucket.get(i);
        if (kv.key == key)
            return kv.value;
    }

    throw std::runtime_error("Key not found");
}

template <typename TKey, typename TValue>
bool Map<TKey, TValue>::contains_key(TKey key) {
    size_t index = hash_function(key) % capacity;
    
    auto& bucket = buckets.get(index);
    
    for (size_t i = 0; i < bucket.get_size(); i++) {
        Key_Value& kv = bucket.get(i);
        if (kv.key == key) {
            return true;
        }
    }
    
    return false;
}


