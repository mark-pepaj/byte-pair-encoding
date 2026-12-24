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


std::vector<int> stringToBytes(std::string const& str) {
    std::vector<int> bytes;
    for (char const &c: str) {
        bytes.push_back(int(std::byte(c)));
    }

    return bytes;
}

std::string bytesToString(const std::vector<int>& bytes) {
    return std::string(bytes.begin(), bytes.end());
}

using byte_pair = std::pair<int, int>;
using Unordered_map = std::unordered_map<byte_pair, int, pair_hash>;

Unordered_map getStats(const std::vector<int>& bytes) {
    Unordered_map stats;

    for (int i = 0; i + 1 < bytes.size(); ++i) {
        ++stats[std::make_pair(bytes[i], bytes[i + 1])];
    }

    return stats;
}


std::unordered_map<int, byte_pair> train(std::string const& str, int num_merges) {
    std::vector<int> bytes = stringToBytes(str);
    std::unordered_map<int, byte_pair> merges;
    
    int id = 256;
    for (int j = 0; j < num_merges; ++j) {
        auto stats = getStats(bytes);
        if (stats.empty()) { break; }

        auto [top_pair, count] = *std::max_element(stats.begin(), stats.end(),
                [](const auto& a, const auto& b) {
                    if (a.second != b.second) { return a.second < b.second; }
                    return a.first > b.first;
                }); 
        if (count < 2) { break; }

        for (int i = 0; i + 1 < bytes.size(); ++i) {
            if ((bytes[i] == top_pair.first) && (bytes[i + 1] == top_pair.second)) {
                bytes[i] = id;
                bytes.erase(bytes.begin() + i + 1);
            }
        }
        merges[id] = top_pair;
        ++id;
    }

    return merges;
}


std::vector<int> encode(std::string const& str, const std::unordered_map<int, byte_pair>& merges) {
    std::vector<int> tokens = stringToBytes(str);
    for (int id = 256; id < 256 + merges.size(); ++id) {
        const auto& [first, second] = merges.at(id);
        for (int i = 0; i + 1 < tokens.size(); ++i) {
            if (tokens[i] == first && tokens[i + 1] == second) {
                tokens[i] = id;
                tokens.erase(tokens.begin() + i + 1);
            }
        }
    }

    return tokens;
}

std::vector<int> decode(const std::vector<int>& tokens, const std::unordered_map<int, byte_pair>& merges) {
    std::vector<int> bytes(tokens.begin(), tokens.end());
    for (int i = 0; i < bytes.size(); ++i) {
        auto it = merges.find(bytes[i]);
        if (it != merges.end()) {
            bytes[i] = it->second.first;
            bytes.insert(bytes.begin() + i + 1, 1, it->second.second);
            --i;
        }
    }

    return bytes;
}


int main() {
    std::string str = "HELLO HELLO";

    int num_merges = 10;
    auto merges = train(str, num_merges);

    std::vector<int> tokens = encode(str, merges);
    std::vector<int> bytes  = decode(tokens, merges);

    std::string(out) = bytesToString(bytes);
    std::cout << out << "\n";

    return 0;
}
