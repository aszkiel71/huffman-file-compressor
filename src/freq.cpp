#include "freq.h"

bool Freq::processFile(const std::string& filePath) {
    std::ifstream fileStream(filePath, std::ios::binary);
    if (!fileStream.is_open()) {
        std::cerr << "Error: Could not open file " << filePath << std::endl;
        return false;
    }
    processStream(fileStream);
    return true;
}

void Freq::processStream(std::istream& stream) {
    char character;
    while (stream.get(character)) {
        frequencyMap[static_cast<unsigned char>(character)]++;
    }
}

std::unordered_map<unsigned char, long long> Freq::getFrequencyMap() const {
    return frequencyMap;
}

void Freq::clear() {
    frequencyMap.clear();
}