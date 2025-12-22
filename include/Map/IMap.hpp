#pragma once

template <typename TKey, typename TValue>
class IMap 
{
public:
    virtual ~IMap() = default;

    virtual size_t get_size() const = 0;
    
    virtual IMap<TKey, TValue>* add(TKey key, TValue value) = 0;// для изменения по ключу не add
    
    virtual TValue get(TKey key) const = 0; //по ссылке Tkey
    
    virtual bool remove(TKey key) = 0;
    virtual bool contains_key(TKey key) const = 0;
};