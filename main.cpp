#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstddef>
#include <unordered_map>
#include <utility>
#include <functional>


struct pair_hash {
    template <class T1, class T2>   
    std::size_t operator () (const std::pair<T1, T2> &p) const {
        auto h1 = std::hash<T1>{}(p.first);
        auto h2 = std::hash<T2>{}(p.second);

        return h1 ^ (h2 << 1);
    }
};


std::vector<int> toBytes(std::string const& str) {
    std::vector<int> bytes;
    for (char const &c: str) {
        bytes.push_back(int(std::byte(c)));
    }

    return bytes;
}


using byte_pair = std::pair<int, int>;
using Unordered_map = std::unordered_map<byte_pair, int, pair_hash>;

std::vector<std::pair<byte_pair, int>> getStats(std::vector<int> bytes) {
    Unordered_map stats;

    for (int i = 0; i < bytes.size() - 1; ++i) {
        ++stats[std::make_pair(bytes[i], bytes[i + 1])];
    }

    std::vector<std::pair<byte_pair, int>> sorted_stats(stats.begin(), stats.end());
    std::sort(sorted_stats.begin(), sorted_stats.end(), [](const auto& a, const auto& b) { return a.second > b.second; });

    return sorted_stats;
}




int main() {

    std::string str = "HELLO HELLO";
//    std::string str = "aaabdaaabac";


    // get the string's bytes
    std::vector<int> bytes = toBytes(str);
    
    // print the bytes
    for (auto byte: bytes) {
        std::cout << byte << " ";
    }
    std::cout << "\n";

    int id = 256;
    std::vector<std::pair<byte_pair, int>> sorted_stats;

    for (int j = 0; j < 6; ++j) {
        sorted_stats = getStats(bytes);
        
        for (int i = 0; i < bytes.size() - 1; ++i) {
            if ((bytes[i] == sorted_stats[0].first.first) && (bytes[i + 1] == sorted_stats[0].first.second)) {
                bytes[i] = id;
                bytes.erase(bytes.begin() + i + 1);
            }
        }
        for (auto byte: bytes) {
            std::cout << byte << " ";
        }
        std::cout << "\n";

        ++id;
    }

    return 0;
}


//    for (const auto& [byte, freq]: stats) {
//        std::cout << byte.first << ", " << byte.second << ": " << freq << "\n";
//    }
//    std::cout << "\n";

//    for (int i = 0; i < sorted_stats.size(); i++) {
//        std::cout << sorted_stats[i].first.first << ", " << sorted_stats[i].first.second << ": " << sorted_stats[i].second << "\n";
//    }

