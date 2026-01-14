#pragma once

template <typename TKey, typename TValue>
class IMap 
{
public:
    virtual ~IMap() = default;

    virtual size_t get_size() const = 0;
    
    virtual IMap<TKey, TValue>* add(const TKey& key, const TValue& value) = 0;// для изменения по ключу не add
    
    virtual TValue get(const TKey& key) const = 0;
    
    virtual bool remove(const TKey& key) = 0;
    virtual bool contains_key(const TKey& key) const = 0;
};