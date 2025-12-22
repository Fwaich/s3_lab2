#pragma once
#include <functional>
#include "ArraySequence.hpp"
#include "Map.hpp"
#include "Range.hpp"

template <typename TRange>
requires Comparable<TRange>
struct Histogram_Parameters {
    TRange min_value;
    TRange max_value;
    size_t bins_count;
};

template <typename TSource, typename TRange>
class Histogram {
private:
    Histogram_Parameters<TRange> params;
    std::function<TRange(const TSource&)> criterion;

    Array_Sequence<Range<TRange>> ranges;
    Map<Range<TRange>, int> table; //хэш таблица тут такое себе, скорее дерево B+ мб( перебор неэффективный)
    //переберать по всем range не круто 
    //либо чтото прилумать с хэш таблицей
    //либо с таким успезом можно Array_seq тут делать
    // скорее всего как по мне лучше сделать binary tree если не хэш-таблицу

private:
    // void FindMinMax(const Sequence<TSource>& data);
    void build_ranges();

public:
    Histogram(
        const Histogram_Parameters<TRange>& params,
        std::function<TRange(const TSource&)> criterion
    );

    void build(const Sequence<TSource>& data);
    const Sequence<Range<TRange>>& get_ranges();
    const IMap<Range<TRange>, int>& get_result() const;
};

template <typename TSource, typename TRange>
Histogram<TSource, TRange>::Histogram(
    const Histogram_Parameters<TRange>& params,
    std::function<TRange(const TSource&)> criterion
)   : params(params),
      criterion(criterion),
      table([](const Range<TRange>& range) {
        std::hash<Range<TRange>> hasher;
        return hasher(range);
      })
{
    build_ranges();

    for (int i = 0; i < ranges.get_size(); i++) {
        table.add(ranges.get(i), 0);
    }
}

template <typename TSource, typename TRange>
void Histogram<TSource, TRange>::build(const Sequence<TSource>& data) {
    for (int i = 0; i < data.get_size(); i++) {
        TRange value = criterion(data.get(i));

        if (value < params.min_value || value > params.max_value)
            continue;

        for (int j = 0; j < ranges.get_size(); j++) { //проблема в ranges а не в table
            Range<TRange>& range = ranges.get(j);
            if (range.contains(value)) {
                int count = table.get(range);
                table.remove(range);
                table.add(range, count + 1);
                break;
            }
        }
    }
}

// template <typename TSource, typename TRange>
// void Histogram<TSource, TRange>::FindMinMax(const Sequence<TSource>& data) {
//     if (data.get_size() == 0)
//         throw std::runtime_error("Empty sequence");

//     TRange first = criterion(data.get(0));
//     TRange min_value = first;
//     TRange max_value = first;

//     for (int i = 1; i < data.get_size(); i++) {
//         TRange value = criterion(data.get(i));
//         if (value < min_value) min_value = value;
//         if (value > max_value) max_value = value;
//     }
// }

template <typename TSource, typename TRange>
void Histogram<TSource, TRange>::build_ranges() {
    ranges.reset();

    TRange step = (params.max_value - params.min_value) / params.bins_count;
    if (step == TRange{}) step = TRange{1};

    TRange current = params.min_value;

    for (int i = 0; i < params.bins_count; i++) {
        TRange left = current;
        TRange right = (i == params.bins_count - 1)
            ? params.max_value
            : current + step;

        ranges.append({left, right});
        current = right;
    }
}

template <typename TSource, typename TRange>
const Sequence<Range<TRange>>& Histogram<TSource, TRange>::get_ranges() {
    return ranges;
}

template <typename TSource, typename TRange>
const IMap<Range<TRange>, int>& Histogram<TSource, TRange>::get_result() const {
    return table;
}