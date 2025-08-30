#include "decompress.h"
#include "tree_builder.h"
#include "huffman_tree.h"

#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <memory>

void Decompressor::decompress(const std::string& inputPath) {
    std::ifstream in(inputPath, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Error: Cannot open file " << inputPath << std::endl;
        return;
    }

    std::unordered_map<unsigned char, long long> freqMap;
    size_t mapSize = 0;
    in.read(reinterpret_cast<char*>(&mapSize), sizeof(mapSize));
    
    if (in.gcount() == 0 || mapSize == 0) {
        std::string emptyPath = (inputPath.find_last_of(".") != std::string::npos) ? inputPath.substr(0, inputPath.find_last_of(".")) : inputPath;
        std::ofstream(emptyPath + "_decompressed.txt").close();
        return;
    }

    long long totalCharCount = 0;
    for (size_t i = 0; i < mapSize; ++i) {
        unsigned char character;
        long long freq;
        in.read(reinterpret_cast<char*>(&character), sizeof(character));
        in.read(reinterpret_cast<char*>(&freq), sizeof(freq));
        freqMap[character] = freq;
        totalCharCount += freq;
    }

    std::vector<unsigned char> compressedData(
        (std::istreambuf_iterator<char>(in)),
        (std::istreambuf_iterator<char>())
    );

    TreeBuilder builder;
    HuffmanTree* root = builder.buildTree(freqMap);
    
    std::string outputPath = (inputPath.find_last_of(".") != std::string::npos) ? inputPath.substr(0, inputPath.find_last_of(".")) : inputPath;
    outputPath += "_decompressed.txt";
    std::ofstream out(outputPath, std::ios::binary);

    const HuffmanTree* currentNode = root;
    long long decodedCount = 0;

    for (unsigned char byte : compressedData) {
        for (int i = 7; i >= 0 && decodedCount < totalCharCount; --i) {
            int bit = (byte >> i) & 1;
            
            if (bit == 0) {
                currentNode = currentNode->getLeft();
            } else {
                currentNode = currentNode->getRight();
            }


            if (currentNode->isLeaf()) {
                out.put(currentNode->getData());
                decodedCount++;
                currentNode = root;
            }
        }
    }

    std::cout << "Decompression completed. File saved as: " << outputPath << std::endl;
    delete root;
}