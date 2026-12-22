#include "compression_io.h"
#include <cstring>
#include <fstream>
#include <iostream>

namespace {
    std::string getDirectoryPrefix(const std::string& path) {
        size_t pos = path.find_last_of("/\\");
        if (pos == std::string::npos) return "";
        return path.substr(0, pos + 1);
    }
}

bool encodeAndWriteComFile(
    const std::string& inputPath,
    const std::string& comPath,
    const CodeEntry codes[256]
) {
    std::ifstream in(inputPath, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Error: Cannot open input file: " << inputPath << "\n";
        return false;
    }

    std::ofstream comOut(comPath, std::ios::binary);
    if (!comOut.is_open()) {
        std::cerr << "Error: Cannot create .com file: " << comPath << "\n";
        return false;
    }

    uint8_t bitBuffer = 0;
    int bitCount = 0;
    char ch;

    while (in.get(ch)) {
        const CodeEntry& entry = codes[static_cast<unsigned char>(ch)];
        for (int i = 0; i < entry.length; ++i) {
            bitBuffer = static_cast<uint8_t>((bitBuffer << 1) | (entry.bits[i] & 1));
            ++bitCount;

            if (bitCount == 8) {
                comOut.write(reinterpret_cast<const char*>(&bitBuffer), 1);
                bitBuffer = 0;
                bitCount = 0;
            }
        }
    }
  if (bitCount > 0) {
        bitBuffer = static_cast<uint8_t>(bitBuffer << (8 - bitCount));
        comOut.write(reinterpret_cast<const char*>(&bitBuffer), 1);
    }

    return in.eof() && comOut.good();
}

bool readCodFile(const std::string& codPath, CodHeaderData& outData) {
    std::ifstream codIn(codPath, std::ios::binary);
    if (!codIn.is_open()) {
        std::cerr << "Error: Missing .cod file: " << codPath << "\n";
        return false;
    }

    char magic[4] = {0};
    codIn.read(magic, 4);
    if (std::memcmp(magic, "HUF1", 4) != 0) {
        std::cerr << "Error: Invalid .cod header.\n";
        return false;
    }

    