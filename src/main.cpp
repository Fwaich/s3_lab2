#include <iostream>
#include "HashMap.hpp"
#include "TreeMap.hpp"
#include "Stack.hpp"
#include "Histogram.hpp"
#include "BinaryTree.hpp"

class Person {
private:
    int age;
public:
    Person() = default;

    Person(int a) : age(a) {}

    int get_age() const {
        return age;
    }
};

int main() {
    auto hash = [](std::string key) -> size_t {
        std::hash<std::string> h;
        return h(key);
    };
    // Map<std::string, int> map(hash, 8);

    
    // map.add("asd", 1);
    // map.add("asd2", 1);
    // map.add("asd3", 1);
    // map.add("asd4", 1);
    // map.add("asd5", 1);
    // map.add("asd6", 1);
    // map.add("asd7", 1);
    // map.add("asd8", 1);
    // map.add("asd9", 1);
    // map.add("asd10", 1);

    // std::cout << map.get("asd") << std::endl;
    // map.remove("asd");

    // Array_Sequence<List_Sequence<int>> arr(1);
    // List_Sequence<int>& a = arr.get(0);
    // a.append(2332);
    // auto ar = std::move(arr);
    // arr = Array_Sequence<List_Sequence<int>>();

    // Histogram_Parameters<int> params{0, 100, 5};

    Person a(5);
    Person a1(2);
    Person a2(25);
    Person a3(45);
    Person a4(12);
    Person a5(89);

    Array_Sequence<Person> people;
    people.append(a);
    people.append(a1);
    people.append(a2);
    people.append(a3);
    people.append(a4);
    people.append(a5);


    Person b(1);
    Person b1(2);
    Person b2(3);
    Person b3(56);
    Person b4(5);

    Array_Sequence<Person> people2;
    people2.append(b);
    people2.append(b1);
    people2.append(b2);
    people2.append(b3);
    people2.append(b4);

    Histogram<Person, int> histogram(
        3,
        [](const Person& p) {
            return p.get_age();
        }
    );

    histogram.add_values(people);
    histogram.clear();
    histogram.add_values(people2);
    auto map = histogram.get_result();

    for (int i = 0; i < map.get_size(); i++) {
        auto& p = map.get(i);
        auto& cur_range = p.first;

        std::cout << "[" << cur_range.left << ", " << cur_range.right << "]: ";
        std::cout << p.second << std::endl;
    }

    // auto& ranges = histogram.get_ranges();
    // auto& result = histogram.get_result();

    // histogram.add_values(people2);
    // for (int i = 0; i < ranges.get_size(); i++) {
    //     const Range<int>& range = ranges.get(i); 
    //     std::cout << result.get(range) << std::endl;
    // }

    // BinaryTree<int> a;

    // a.add(1);
    // a.add(-10);
    // a.add(29);
    // a.add(-15);

    
    // if (a.remove(-10)) {
    //     std::cout << "da" << std::endl;
    // } else {
    //     std::cout << "net" << std::endl;
    // }

    // std::cout << a.get_max() << std::endl;
    // std::cout << a.get_min() << std::endl;


    // auto it = a.iterator();
    // while (it.has_next()) {
    //     std::cout << it.next() << std::endl;
    // }

    // a.add(29);
    // a.add(-15);
    // if (a.contains(12)) {
    //     std::cout << "da" << std::endl;
    // } else {
    //     std::cout << "net" << std::endl;
    // }

    // it = a.iterator();
    // while (it.has_next()) {
    //     std::cout << it.next() << std::endl;
    // }

    // Tree_Map<std::string, int> map;

    // map.add("a", 2);
    // map.remove("a");

    // std::cout << map.contains_key("a") << std::endl;


    return 1;
}