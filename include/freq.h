#pragma once

#include <string>
#include <fstream>     
#include <unordered_map>
#include <iostream>

class Freq {
    public:
        Freq() = default;
        
        bool processFile(const std::string& filePath);
        void processStream(std::istream& stream);
        std::unordered_map<unsigned char, long long> getFrequencyMap() const;
        void clear();

    private:
        std::unordered_map<unsigned char, long long> frequencyMap;
};
