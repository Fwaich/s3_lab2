#include <iostream>
#include "Map.hpp"


auto hash = [](std::string key) -> size_t {
    std::hash<std::string> h;
    return h(key);
};

int main() {
    Map<std::string, int> map(hash, 8);

    
    map.add("asd", 1);
    map.add("asd2", 1);
    map.add("asd3", 1);
    map.add("asd4", 1);
    map.add("asd5", 1);
    map.add("asd6", 1);
    map.add("asd7", 1);
    map.add("asd8", 1);
    map.add("asd9", 1);
    map.add("asd10", 1);

    std::cout << map.get("asd") << std::endl;
    map.remove("asd");

    // Array_Sequence<List_Sequence<int>> arr(1);
    // List_Sequence<int>& a = arr.get(0);
    // a.append(2332);
    // auto ar = std::move(arr);
    // arr = Array_Sequence<List_Sequence<int>>();
    return 1;
}