#pragma once

#include <string>
#include <unordered_map>
#include "huffman_tree.h"
#include "freq.h"
#include "tree_builder.h"

class Compressor {
public:
    Compressor() = default;
    void compress(const std::string& inputPath);

private:

    std::unordered_map<unsigned char, std::string> codes;

    void generateCodes(const HuffmanTree* node, std::string currentCode);
    void writeHeader(std::ostream& out, const std::unordered_map<unsigned char, long long>& freqMap);
    void writeData(std::istream& in, std::ostream& out);
};