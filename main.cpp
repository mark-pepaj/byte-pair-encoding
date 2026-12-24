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
        if (count <= 2) { break; }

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
    std::string str = "So she was considering in her own mind (as well as she could, for the hot day made her feel very sleepy and stupid), whether the pleasure of making a daisy-chain would be worth the trouble of getting up and picking the daisies, when suddenly a White Rabbit with pink eyes ran close by her. There was nothing so _very_ remarkable in that; nor did Alice think it so _very_ much out of the way to hear the Rabbit say to itself, “Oh dear! Oh dear! I shall be late!” (when she thought it over afterwards, it occurred to her that she ought to have wondered at this, but at the time it all seemed quite natural); but when the Rabbit actually _took a watch out of its waistcoat-pocket_, and looked at it, and then hurried on, Alice started to her feet, for it flashed across her mind that she had never before seen a rabbit with either a waistcoat-pocket, or a watch to take out of it, and burning with curiosity, she ran across the field after it, and fortunately was just in time to see it pop down a large rabbit-hole under the hedge.";

    int num_merges = 500;
    auto merges = train(str, num_merges);

    std::vector<int> tokens = encode(str, merges);
    std::vector<int> bytes  = decode(tokens, merges);
    
    std::cout << tokens.size() << " tokens.\n";

    std::string(out) = bytesToString(bytes);
    std::cout << (out == str) << "\n";

    return 0;
}
