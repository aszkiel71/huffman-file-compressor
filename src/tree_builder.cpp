#include "tree_builder.h"

HuffmanTree* TreeBuilder::buildTree(const std::unordered_map<unsigned char, long long>& freqMap) {
    if (freqMap.empty()) { 
        return nullptr; 
    }
    
    std::vector<std::pair<unsigned char, long long>> freqVec(freqMap.begin(), freqMap.end());
    std::sort(freqVec.begin(), freqVec.end());
    
    std::priority_queue<std::unique_ptr<HuffmanTree>, std::vector<std::unique_ptr<HuffmanTree>>, CompareNodes> pq;

    for(const auto& pair : freqVec) {
        pq.push(std::make_unique<HuffmanTree>(pair.first, pair.second));
    }

    while(pq.size() > 1) {
        auto right = std::move(const_cast<std::unique_ptr<HuffmanTree>&>(pq.top()));
        pq.pop();
        auto left = std::move(const_cast<std::unique_ptr<HuffmanTree>&>(pq.top()));
        pq.pop();

        auto parent = std::make_unique<HuffmanTree>(std::move(left), std::move(right));
        pq.push(std::move(parent));
    }
    
    return const_cast<std::unique_ptr<HuffmanTree>&>(pq.top()).release();
}