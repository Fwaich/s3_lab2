#include <iostream>
#include "Histogram.hpp"
#include "IntegerInput.hpp"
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

    // Histogram<int, int>(3, [](const int& n) {return n;});

    // bool running = true;
    // while (running) {
    //     std::cout << "Menu:"
    //               << "1.Add values"
    //               << "2.Set bins count"
    //               << "3.Clear histogram"
    //               << "0.Exit"
    //             ;

    //     int opt = get_integer_input("Your choice:");
    //     switch (opt) {

    //     }
        
    // }

    return 1;
}