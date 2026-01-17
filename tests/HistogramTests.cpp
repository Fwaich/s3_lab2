#include <gtest/gtest.h>
#include "Histogram.hpp"
#include "ArraySequence.hpp"

TEST(HistogramTest, AddValuesTest) {
    Histogram<int, int> histogram([](const int& value) { return value; });
    histogram.set_min_bins_count(2);

    Array_Sequence<int> data;
    data.append(1);
    data.append(2);
    data.append(3);
    data.append(4);
    data.append(5);

    histogram.add_values(data);

    auto result = histogram.get_result();

    ASSERT_EQ(result.get_size(), 3);

    ASSERT_EQ(result.get(0).second, 2);
    ASSERT_EQ(result.get(1).second, 2);
    ASSERT_EQ(result.get(2).second, 1);
}

TEST(HistogramTest, GetResultTest) {
    Histogram<int, int> histogram([](const int& value) { return value; });
    histogram.set_min_bins_count(3);

    Array_Sequence<int> data;
    data.append(1);
    data.append(2);
    data.append(3);
    data.append(4);
    data.append(5);
    data.append(6);
    data.append(7);

    histogram.add_values(data);

    auto result = histogram.get_result();

    ASSERT_EQ(result.get_size(), 4);

    ASSERT_EQ(result.get(0).first.left, 1);
    ASSERT_EQ(result.get(0).first.right, 3);

    ASSERT_EQ(result.get(1).first.left, 3);
    ASSERT_EQ(result.get(1).first.right, 5);

    ASSERT_EQ(result.get(2).first.left, 5);
    ASSERT_EQ(result.get(2).first.right, 7);

    ASSERT_EQ(result.get(3).first.left, 7);
    ASSERT_EQ(result.get(3).first.right, 9);

    
    ASSERT_EQ(result.get(0).second, 2);
    ASSERT_EQ(result.get(1).second, 2);
    ASSERT_EQ(result.get(2).second, 2);
    ASSERT_EQ(result.get(3).second, 1);
}

TEST(HistogramTest, ClearTest) {
    Histogram<int, int> histogram([](const int& value) { return value; });
    histogram.set_min_bins_count(3);

    Array_Sequence<int> data;
    data.append(1);
    data.append(2);
    data.append(3);

    histogram.add_values(data);

    histogram.clear();

    ASSERT_THROW(histogram.get_result(), std::runtime_error);
}


