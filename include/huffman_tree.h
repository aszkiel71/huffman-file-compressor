#pragma once

#include <memory>

class HuffmanTree {
    public:
        HuffmanTree(char node_in, unsigned int freq_in);
        HuffmanTree(std::unique_ptr<HuffmanTree> left_in, std::unique_ptr<HuffmanTree> right_in);
        ~HuffmanTree() = default;

        char getData() const;
        unsigned int getFrequency() const;
        HuffmanTree* getLeft() const;
        HuffmanTree* getRight() const;
        bool isLeaf() const;

    private:
        char data;
        unsigned int freq;  
        std::unique_ptr<HuffmanTree> left;
        std::unique_ptr<HuffmanTree> right;
};