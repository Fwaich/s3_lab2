#pragma once
#include <stdexcept>
#include "Sequences.hpp"
#include "IMap.hpp"

template <typename TKey, typename TValue>
class Map : public IMap<TKey, TValue> //HashMap
{
private:
    struct Key_Value {
        TKey key;
        TValue value; //при любых манипуляциях происходит копирование

        Key_Value(const TKey& k, const TValue& v) : key(k), value(v) {}
    };

    Array_Sequence<List_Sequence<Key_Value>> buckets; // smart указатель на Key_Value
    std::function<size_t(TKey)> hash_function; //по ссылке Tkey
    size_t size;
    size_t capacity;

private:
    void rehash();

public:
    Map(std::function<size_t(TKey)> hash_function, size_t capacity = 16);
    
    size_t get_size() const override;
    //set_capacity() сделать
    
    Map<TKey, TValue>* add(TKey key, TValue value) override;
    
    TValue get(TKey key) const override;
    
    bool remove(TKey key) override;
    bool contains_key(TKey key) const override;

};

template <typename TKey, typename TValue>
Map<TKey, TValue>::Map(std::function<size_t(TKey)> hash_function, size_t capacity)
    : hash_function(hash_function), size(0), 
    capacity(capacity), buckets(capacity) {
}

template <typename TKey, typename TValue>
void Map<TKey, TValue>::rehash() {
    if (size < capacity * 2) return; //при remove уменьшать

    auto old_buckets = std::move(buckets);
    capacity *= 2;
    buckets = Array_Sequence<List_Sequence<Key_Value>>(capacity);

    size = 0;
    for (size_t i = 0; i < old_buckets.get_size(); i++) {
        auto& bucket = old_buckets.get(i); //иетраторы или разрущающее копирование
        for (size_t j = 0; j < bucket.get_size(); j++) {
            auto& kv = bucket.get(j);
            this->add(kv.key, kv.value);
        }        
    }
}

template <typename TKey, typename TValue>
size_t Map<TKey, TValue>::get_size() const {
    return size;
}

template <typename TKey, typename TValue>
Map<TKey, TValue>* Map<TKey, TValue>::add(TKey key, TValue value) { // по ссылке
    size_t index = hash_function(key) % capacity;

    auto& bucket = buckets.get(index);

    for (size_t i = 0; i < bucket.get_size(); i++){
        Key_Value& kv = bucket.get(i); //неэфективный перебор
        if (kv.key == key) {
            bucket.set(i,Key_Value(key, value));
            return this; 
        }
    }

    bucket.append(Key_Value(key, value));
    size++;
    rehash(); //в начале add

    return this;
}

template <typename TKey, typename TValue>
bool Map<TKey, TValue>::remove(TKey key) {
    size_t index = hash_function(key) % capacity;

    auto& bucket = buckets.get(index);

    for (size_t i = 0; i < bucket.get_size(); i++){ //5 раза цикл повторяется, нужно вынести
        Key_Value& kv = bucket.get(i); //неэфективный перебор
        if (kv.key == key) {
            bucket.remove(i); 
            size--;
            return true;
        }
    }
    
    return false;
}

template <typename TKey, typename TValue>
TValue Map<TKey, TValue>::get(TKey key) const {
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
bool Map<TKey, TValue>::contains_key(TKey key) const {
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


