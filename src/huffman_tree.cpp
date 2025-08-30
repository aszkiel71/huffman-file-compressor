#include "huffman_tree.h"

HuffmanTree::HuffmanTree(char node_in, unsigned int freq_in)
    : data(node_in), freq(freq_in), left(nullptr), right(nullptr) {}

HuffmanTree::HuffmanTree(std::unique_ptr<HuffmanTree> left_in, std::unique_ptr<HuffmanTree> right_in)
    : data('\0'), 
      freq(left_in->freq + right_in->freq), 
      left(std::move(left_in)), 
      right(std::move(right_in)) {}

char HuffmanTree::getData() const { 
    return data; 
}

unsigned int HuffmanTree::getFrequency() const { 
    return freq; 
}

HuffmanTree* HuffmanTree::getLeft() const { 
    return left.get(); 
}

HuffmanTree* HuffmanTree::getRight() const { 
    return right.get(); 
}

bool HuffmanTree::isLeaf() const {
    return left == nullptr && right == nullptr;
}