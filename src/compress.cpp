#include "compress.h"

#include <fstream>
#include <iostream>
#include <vector>


template<typename T>
void writeBinary(std::ostream& out, const T& value) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(T));
}

void Compressor::compress(const std::string& inputPath){
    size_t dot_pos = inputPath.find_last_of(".");
    std::string outputPath;
    if (dot_pos != std::string::npos) {
        outputPath = inputPath.substr(0, dot_pos);
        } else {
            outputPath = inputPath;
        }
    outputPath += ".huff";
    
    Freq analyzer;
    if(!analyzer.processFile(inputPath)){
        return;
    }

    auto freqMap = analyzer.getFrequencyMap();
    
    TreeBuilder builder;
    HuffmanTree* root = builder.buildTree(freqMap);

    if(root->isLeaf()){
        codes[root->getData()] = "0";   // if just one unique character
    }
    else{
        generateCodes(root, "");
    }

    std::ifstream in(inputPath, std::ios::binary);
    std::ofstream out(outputPath, std::ios::binary);


    writeHeader(out, freqMap);
    writeData(in, out);
}

void Compressor::generateCodes(const HuffmanTree* node, std::string currentCode) {
    if (node == nullptr) {
        return;
    }
    if (node->isLeaf()) {
        codes[node->getData()] = currentCode;
        return;
    }
    generateCodes(node->getLeft(), currentCode + "0");
    generateCodes(node->getRight(), currentCode + "1");
}

void Compressor::writeHeader(std::ostream& out, const std::unordered_map<unsigned char, long long>& freqMap) {
    size_t mapSize = freqMap.size();
    writeBinary(out, mapSize);

    for (const auto& pair : freqMap) {
        writeBinary(out, pair.first);
        writeBinary(out, pair.second);
    }
}




void Compressor::writeData(std::istream& in, std::ostream& out) {
    unsigned char buffer = 0;
    int bitsInBuffer = 0;
    char character;
    in.clear();
    in.seekg(0);

    while (in.get(character)) {
        unsigned char u_char = static_cast<unsigned char>(character);
        const std::string& code = codes[u_char];
        for (char bit : code) {
            buffer <<= 1;
            if (bit == '1') {
                buffer |= 1;
            }
            bitsInBuffer++;
            if (bitsInBuffer == 8) {
                out.write(reinterpret_cast<const char*>(&buffer), 1);
                buffer = 0;
                bitsInBuffer = 0;
            }
        }
    }
    if (bitsInBuffer > 0) {
        buffer <<= (8 - bitsInBuffer);
        out.write(reinterpret_cast<const char*>(&buffer), 1);
    }
}
