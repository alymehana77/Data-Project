
#include "compression.h"
#include <iostream>
#include <fstream>
#include <cstdint>
#include <vector>

using namespace std;

struct DecodeNode {
    DecodeNode* child[2];
    int character;

    DecodeNode() {
        child[0] = nullptr;
        child[1] = nullptr;
        character = -1;
    }
};

void deleteDecodeTree(DecodeNode* root) {
    if (!root) return;

    deleteDecodeTree(root->child[0]);
    deleteDecodeTree(root->child[1]);

    delete root;
}

bool compressFile(
    const string& inputFile,
    const string& outputFile,
    const string codes[256]
) {
    ifstream input(inputFile, ios::binary);

    if (!input.is_open()) {
        cout << "Cannot open input file!" << endl;
        return false;
    }

    input.seekg(0, ios::end);
    streampos position = input.tellg();

    if (position < 0) {
        cout << "Cannot determine file size!" << endl;
        return false;
    }

    uint64_t originalSize = static_cast<uint64_t>(position);
    input.seekg(0, ios::beg);

    ofstream output(outputFile, ios::binary);

    if (!output.is_open()) {
        cout << "Cannot create compressed file!" << endl;
        return false;
    }

    // File signature
    output.write("HF01", 4);

    // Count characters
    uint16_t count = 0;

    for (int i = 0; i < 256; i++) {
        if (!codes[i].empty())
            count++;
    }

    output.write(reinterpret_cast<char*>(&count), sizeof(count));

    // Save Huffman Codes
    for (int i = 0; i < 256; i++) {

        if (codes[i].empty())
            continue;

        unsigned char ch = static_cast<unsigned char>(i);
        uint16_t length = static_cast<uint16_t>(codes[i].size());

        output.write(reinterpret_cast<char*>(&ch), sizeof(ch));
        output.write(reinterpret_cast<char*>(&length), sizeof(length));

        output.write(codes[i].data(), length);
    }

    // Save original file size
    output.write(
        reinterpret_cast<char*>(&originalSize),
        sizeof(originalSize)
    );

    // Encode and pack bits
    unsigned char buffer = 0;
    int bitCount = 0;

    char ch;

    while (input.get(ch)) {

        unsigned char index = static_cast<unsigned char>(ch);

        for (char bit : codes[index]) {

            buffer = (buffer << 1) | (bit == '1');
            bitCount++;

            if (bitCount == 8) {
                output.put(static_cast<char>(buffer));
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    // Write remaining bits
    if (bitCount > 0) {
        buffer <<= (8 - bitCount);
        output.put(static_cast<char>(buffer));
    }

    bool success = input.eof() && output.good();

    input.close();
    output.close();

    if (!success) {
        cout << "Compression failed!" << endl;
        return false;
    }

    cout << "\nCompression completed successfully!" << endl;
    cout << "Compressed file: " << outputFile << endl;

    return true;
}

// ======================================
// DECOMPRESSION
// ======================================

bool decompressFile(
    const string& inputFile,
    const string& outputFile
) {
    ifstream input(inputFile, ios::binary);

    if (!input.is_open()) {
        cout << "Cannot open compressed file!" << endl;
        return false;
    }

    char signature[4];

    input.read(signature, 4);

    if (!input || string(signature, 4) != "HF01") {
        cout << "Invalid compressed file!" << endl;
        return false;
    }

    uint16_t count;

    input.read(reinterpret_cast<char*>(&count), sizeof(count));

    if (!input || count > 256) {
        cout << "Invalid Huffman table!" << endl;
        return false;
    }

    DecodeNode* root = new DecodeNode();

    bool valid = true;

    // Rebuild decoding tree
    for (int i = 0; i < count && valid; i++) {

        unsigned char ch;
        uint16_t length;

        input.read(reinterpret_cast<char*>(&ch), sizeof(ch));
        input.read(reinterpret_cast<char*>(&length), sizeof(length));

        if (!input || length == 0 || length > 255) {
            valid = false;
            break;
        }

        string code(length, '\0');

        input.read(&code[0], length);

        if (!input) {
            valid = false;
            break;
        }

        DecodeNode* current = root;

        for (char bit : code) {

            if (current->character != -1) {
                valid = false;
                break;
            }

            if (bit != '0' && bit != '1') {
                valid = false;
                break;
            }

            int direction = bit - '0';

            if (current->child[direction] == nullptr)
                current->child[direction] = new DecodeNode();

            current = current->child[direction];
        }

        if (!valid || current->character != -1 ||
            current->child[0] != nullptr ||
            current->child[1] != nullptr) {

            valid = false;
            break;
        }

        current->character = ch;
    }

    uint64_t originalSize = 0;

    if (valid) {
        input.read(
            reinterpret_cast<char*>(&originalSize),
            sizeof(originalSize)
        );

        if (!input)
            valid = false;
    }

    if (!valid) {
        cout << "Invalid Huffman data!" << endl;
        deleteDecodeTree(root);
        return false;
    }

    ofstream output(outputFile, ios::binary);

    if (!output.is_open()) {
        cout << "Cannot create output file!" << endl;
        deleteDecodeTree(root);
        return false;
    }

    DecodeNode* current = root;
    uint64_t decodedCount = 0;

    unsigned char byte;

    while (decodedCount < originalSize && input.read(
        reinterpret_cast<char*>(&byte), 1
    )) {

        for (int i = 7; i >= 0 && decodedCount < originalSize; i--) {

            int bit = (byte >> i) & 1;

            current = current->child[bit];

            if (current == nullptr) {
                valid = false;
                break;
            }

            if (current->character != -1) {

                output.put(static_cast<char>(current->character));

                decodedCount++;
                current = root;
            }
        }

        if (!valid)
            break;
    }

    if (decodedCount != originalSize)
        valid = false;

    output.close();
    input.close();

    deleteDecodeTree(root);

    if (!valid) {
        cout << "Decompression failed!" << endl;
        return false;
    }

    cout << "\nDecompression completed successfully!" << endl;
    cout << "Output file: " << outputFile << endl;

    return true;
}
