#pragma once
#include <functional>
#include "ArraySequence.hpp"
#include "BinaryTree.hpp"
#include "Range.hpp"
#include "Pair.hpp"

// template <typename TValue>
// requires Comparable<TValue> && AddSub<TValue>
// struct Histogram_Parameters {
//     TValue min_value;
//     TValue max_value;
//     size_t bins_count;
// };

//в дереве только значения, минимальное и максимальное смотрим по тому что есть в дереве, количество разбиение можно указать
// и загонять значения в процессе inorder обхода дерева в Array_Sequence<Пара< Пара<TValue, TValue>, int>> построив эти пары рэнжей предварительно
//сделать пару как отдельный класс универсальный
//возврашать  Array_Sequence<Пара< Пара<TValue, TValue>, int>>
//визуалировать выход гистограмы
//xdg-open приемлемо для визуелизации


template <typename TSource, typename TValue>
class Histogram {
private:
    size_t min_bins_count;
    std::function<TValue(const TSource&)> criterion;

    BinaryTree<TValue> value_tree;

public:
    Histogram(
        std::function<TValue(const TSource&)> criterion
    )
        : min_bins_count(0),
          criterion(criterion)
    {}

    void set_min_bins_count(size_t min_bins_count) {
        this->min_bins_count = min_bins_count;
    }

    void clear() {
        value_tree.clear();
    }

    void add_values(const Sequence<TSource>& data) {
        for (int i = 0; i < data.get_size(); i++) {
            TValue value = criterion(data.get(i));
            value_tree.add(value);
        }
    }

    Array_Sequence< Pair<Range<TValue>, int> > get_result() const {
        if (min_bins_count == 0) throw std::runtime_error("Incorrect bins count");
        if (value_tree.empty()) throw std::runtime_error("Histogram is empty");
        TValue min_value = value_tree.get_min();
        TValue max_value = value_tree.get_max();
        size_t bins_count = min_bins_count;

        TValue step = (max_value - min_value) / (bins_count);
        if (step == TValue{0}) step = TValue{1};

        if (max_value >= min_value + (bins_count * step)) {
            bins_count++;
        }

        Array_Sequence< Pair<Range<TValue>, int> > result;

        auto it = value_tree.iterator();
        
        for (size_t i = 0; i < bins_count; i++) {
            auto current_range = Range<TValue>(min_value + i * step, min_value + (i + 1) * step);
            int count = 0;
            
            while (it.has_next()) {
                const TValue& value = it.peek();
                
                if (current_range.contains(value)) {
                    count++; 
                    it.next();
                } else {
                    break;
                }
                
            }
            
            result.append(Pair<Range<TValue>, int>(current_range, count));

        }


        return result;
    }
};