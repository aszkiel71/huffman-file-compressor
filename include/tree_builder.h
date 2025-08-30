#pragma once

#include <queue>
#include <unordered_map>
#include <vector>
#include <memory>
#include <algorithm>

#include "huffman_tree.h"

struct CompareNodes {
    bool operator()(const std::unique_ptr<HuffmanTree>& left, const std::unique_ptr<HuffmanTree>& right) const {
        return left->getFrequency() > right->getFrequency();
    }
};

class TreeBuilder {
    public:
        TreeBuilder() = default;
        HuffmanTree* buildTree(const std::unordered_map<unsigned char, long long>& freqMap);
};