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

std::vector<std::pair<byte_pair, int>> getStats(const std::vector<int>& bytes) {
    Unordered_map stats;

    for (int i = 0; i + 1 < bytes.size(); ++i) {
        ++stats[std::make_pair(bytes[i], bytes[i + 1])];
    }

    std::vector<std::pair<byte_pair, int>> sorted_stats(stats.begin(), stats.end());
    std::sort(sorted_stats.begin(), sorted_stats.end(), [](const auto& a, const auto& b) { return a.second > b.second; });

    return sorted_stats;
}


//std::pair<std::vector<int>, std::unordered_map<int, byte_pair>> train(std::string const& str, int num_merges) {
std::unordered_map<int, byte_pair> train(std::string const& str, int num_merges) {
    std::vector<int> bytes = toBytes(str);
    std::vector<std::pair<byte_pair, int>> sorted_stats;
    std::unordered_map<int, byte_pair> merges;
    
    int id = 256;
    for (int j = 0; j < num_merges; ++j) {
        sorted_stats = getStats(bytes);
        
        if ((sorted_stats.empty()) || (sorted_stats[0].second < 2)) { break; }
        
        for (int i = 0; i + 1 < bytes.size(); ++i) {
            if ((bytes[i] == sorted_stats[0].first.first) && (bytes[i + 1] == sorted_stats[0].first.second)) {
                bytes[i] = id;
                bytes.erase(bytes.begin() + i + 1);
            }
        }
//        for (auto byte: bytes) { std::cout << byte << " "; } std::cout << "\n";

        merges[id] = sorted_stats[0].first; 

        ++id;
    }

//    for (int i = 256; i < id; ++i) { std::cout << "(" << merges[i].first << ", " << merges[i].second << "): " << i << "\n"; }
    
    //return std::make_pair(bytes, merges);
    return merges;
}


int main() {

    std::string str = "HELLO HELLO";
//    std::string str = "aaabdaaabacaaabdaaabacaaabdaaabac";

    // get the string's bytes
    //std::vector<int> bytes = toBytes(str);
    
    // print the bytes
    //for (auto byte: bytes) { std::cout << byte << " "; } std::cout << "\n";

    int num_merges = 10;
    auto merges = train(str, num_merges);

    std::vector<int> tokens = toBytes(str);
    for (int id = 256; id < 256 + merges.size(); ++id) {
        const auto& [first, second] = merges.at(id);
        for (int i = 0; i + 1 < tokens.size(); ++i) {
            if (tokens[i] == first && tokens[i + 1] == second) {
                tokens[i] = id;
                tokens.erase(tokens.begin() + i + 1);
            }
        }
    }
    
    for (int i = 0; i < tokens.size(); ++i) {
        std::cout << tokens[i] << " ";
    }
    std::cout << "\n";
    

    return 0;
}
