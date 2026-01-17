#pragma once
#include "ArraySequence.hpp"
#include "Pair.hpp"
#include "Range.hpp"
#include <fstream>
#include <string>
#include <stdexcept>

template <typename TRange>
static void export_histogram_csv(
    const Array_Sequence< Pair<Range<TRange>, int> >& result,
    const std::string& filename
) {
    std::ofstream out(filename);
    if (!out) {
        throw std::runtime_error("Cannot open file for writing: " + filename);
    }

    out << "left,right,count\n";
    for (int i = 0; i < result.get_size(); ++i) {
        const auto& pair = result.get(i);
        const auto& r = pair.first;
        out << r.left << "," << r.right << "," << pair.second << "\n";
    }
}