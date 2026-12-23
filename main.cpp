#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstddef>
#include <unordered_map>
#include <utility>


std::vector<int> toBytes(std::string const& str) {
    std::vector<int> bytes;
    for (char const &c: str) {
        bytes.push_back(int(std::byte(c)));
    }

    return bytes;
}




int main() {

    std::string str = "HELLO WORLD";

    // get the string's bytes
    std::vector<int> bytes = toBytes(str);
    
    // print the bytes
//    for (auto byte: bytes) {
//        std::cout << byte << " ";
//    }
//    std::cout << "\n";

    std::unordered_map<int, int> stats;
    for (auto byte: bytes) {
        stats[byte]++;
    };
    
    for (const auto& [byte, freq]: stats) {
        std::cout << byte << " " << freq << "\n";
    }
    

    return 0;
}
