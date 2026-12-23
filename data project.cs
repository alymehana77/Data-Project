#include "compression_io.h"

#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>

using namespace std;
template <typename T>
bool writeLE(ofstream& out, T value) {

    for (size_t i = 0; i < sizeof(T); i++) {

        unsigned char byte =
            static_cast<unsigned char>((value >> (i * 8)) & 0xFF);

        out.put(static_cast<char>(byte));

        if (!out)
            return false;
    }

    return true;
}

template <typename T>
bool readLE(ifstream& in, T& value) {

    value = 0;

    for (size_t i = 0; i < sizeof(T); i++) {

        int byte = in.get();

        if (byte == EOF)
            return false;

        value |=
            static_cast<T>(static_cast<unsigned char>(byte))
            << (i * 8);
    }

    return true;
}

string getFileName(const string& path) {

    size_t position = path.find_last_of("/\\");

    if (position == string::npos)
        return path;

    return path.substr(position + 1);
}

string getDirectory(const string& path) {

    size_t position = path.find_last_of("/\\");

    if (position == string::npos)
        return "";

    return path.substr(0, position + 1);

bool encodeAndWriteComFile(
    const string& inputPath,
    const string& comPath,
    const string codes[256]
) {

    ifstream input(inputPath, ios::binary);

    if (!input) {
        cout << "Error opening input file.\n";
        return false;
    }

    ofstream output(comPath, ios::binary);

    if (!output) {
        cout << "Error creating COM file.\n";
        return false;
    }

    unsigned char buffer = 0;
    int bitCount = 0;

    char ch;

    while (input.get(ch)) {

        unsigned char symbol =
            static_cast<unsigned char>(ch);

        const string& code = codes[symbol];

        if (code.empty()) {
            cout << "Error: Missing Huffman code.\n";
            return false;
        }

        for (char bit : code) {

            if (bit != '0' && bit != '1') {
                cout << "Invalid Huffman code.\n";
                return false;
            }

            buffer <<= 1;

            if (bit == '1')
                buffer |= 1;

            bitCount++;

            if (bitCount == 8) {

                output.put(static_cast<char>(buffer));

                if (!output)
                    return false;

                buffer = 0;
                bitCount = 0;
            }
        }
    }

    if (bitCount > 0) {

        buffer <<= (8 - bitCount);

        output.put(static_cast<char>(buffer));
    }

    return input.eof() && output.good();
}

bool writeCodFile(
    const string& inputPath,
    const string& codPath,
    const string codes[256]
) {

    ifstream input(inputPath, ios::binary);

    if (!input) {
        cout << "Error opening original file.\n";
        return false;
    }

    uint64_t totalBytes = 0;
    uint16_t uniqueCount = 0;

    bool used[256] = { false };

    char ch;

    while (input.get(ch)) {

        unsigned char symbol =
            static_cast<unsigned char>(ch);

        totalBytes++;

        if (!used[symbol]) {

            used[symbol] = true;
            uniqueCount++;
        }
    }

    if (!input.eof()) {
        cout << "Error reading original file.\n";
        return false;
    }

      for (int i = 0; i < 256; i++) {

        if (used[i] && codes[i].empty()) {
            cout << "Missing Huffman code.\n";
            return false;
        }
    }

    string originalName = getFileName(inputPath);

    if (originalName.empty() || originalName.size() > 65535)
        return false;

    ofstream output(codPath, ios::binary);

    if (!output) {
        cout << "Error creating COD file.\n";
        return false;
    }

    output.write("HUF2", 4);

    if (!writeLE<uint16_t>(
        output,
        static_cast<uint16_t>(originalName.size())
    ))
        return false;

    output.write(
        originalName.data(),
        originalName.size()
    );

    if (!writeLE<uint64_t>(output, totalBytes))
        return false;

    if (!writeLE<uint16_t>(output, uniqueCount))
        return false;

    for (int i = 0; i < 256; i++) {

        if (!used[i])
            continue;

        const string& code = codes[i];

        if (code.empty() || code.size() > 255)
            return false;

        output.put(static_cast<char>(i));

        if (!writeLE<uint16_t>(
            output,
            static_cast<uint16_t>(code.size())
        ))
            return false;

        unsigned char buffer = 0;
        int bitCount = 0;

        for (char bit : code) {

            if (bit != '0' && bit != '1')
                return false;

            buffer <<= 1;

            if (bit == '1')
                buffer |= 1;

            bitCount++;

            if (bitCount == 8) {

                output.put(static_cast<char>(buffer));

                buffer = 0;
                bitCount = 0;
            }
        }

        if (bitCount > 0) {

            buffer <<= (8 - bitCount);

            output.put(static_cast<char>(buffer));
        }

        if (!output)
            return false;
    }

    return output.good();
}

bool readCodFile(
    const string& codPath,
    CodHeaderData& meta
) {

    ifstream input(codPath, ios::binary);

    if (!input) {
        cout << "Error opening COD file.\n";
        return false;
    }

    meta = CodHeaderData();

    char magic[4];

    input.read(magic, 4);

    if (!input || string(magic, 4) != "HUF2") {
        cout << "Invalid COD file.\n";
        return false;
    }

    uint16_t nameLength;

    if (!readLE<uint16_t>(input, nameLength))
        return false;

    if (nameLength == 0)
        return false;

    meta.originalName.resize(nameLength);

    input.read(&meta.originalName[0], nameLength);

    if (!input)
        return false;

    if (!readLE<uint64_t>(input, meta.totalBytes))
        return false;

    if (!readLE<uint16_t>(input, meta.uniqueCount))
        return false;

    if (meta.uniqueCount > 256)
        return false;

    bool used[256] = { false };

    for (int i = 0; i < meta.uniqueCount; i++) {

        int symbol = input.get();

        if (symbol == EOF)
            return false;

        unsigned char ch =
            static_cast<unsigned char>(symbol);

        if (used[ch])
            return false;

        used[ch] = true;

        uint16_t codeLength;

        if (!readLE<uint16_t>(input, codeLength))
            return false;

        if (codeLength == 0 || codeLength > 255)
            return false;

        string code;

        for (int j = 0; j < codeLength; j += 8) {

            int byte = input.get();

            if (byte == EOF)
                return false;

            unsigned char value =
                static_cast<unsigned char>(byte);

            int bitsToRead =
                (codeLength - j >= 8) ? 8 : codeLength - j;

            for (int k = 7; k >= 8 - bitsToRead; k--) {

                code += ((value >> k) & 1) ? '1' : '0';
            }
        }

        meta.codes[ch] = code;
    }

    if (input.peek() != EOF)
        return false;

    if ((meta.totalBytes == 0) != (meta.uniqueCount == 0))
        return false;

    return true;
}

struct DecodeNode {

    int symbol;

    DecodeNode* left;
    DecodeNode* right;

    DecodeNode() {

        symbol = -1;

        left = nullptr;
        right = nullptr;
    }
};


void deleteDecodeTree(DecodeNode* root) {

    if (root == nullptr)
        return;

    deleteDecodeTree(root->left);
    deleteDecodeTree(root->right);

    delete root;
}
bool buildDecodeTree(
    DecodeNode* root,
    const string codes[256],
    const CodHeaderData& meta
) {

    for (int i = 0; i < 256; i++) {

        if (codes[i].empty())
            continue;

        DecodeNode* current = root;

        for (size_t j = 0; j < codes[i].size(); j++) {

           if (current->symbol != -1)
                return false;

            if (codes[i][j] == '0') {

                if (current->left == nullptr)
                    current->left = new DecodeNode();

                current = current->left;
            }

            else if (codes[i][j] == '1') {

                if (current->right == nullptr)
                    current->right = new DecodeNode();

                current = current->right;
            }

            else {
                return false;
            }
        }

        if (current->symbol != -1 ||
            current->left != nullptr ||
            current->right != nullptr)
            return false;

        current->symbol = i;
    }

    return true;
}

bool decodeAndRestoreFile(
    const string& comPath,
    const CodHeaderData& meta
) {

    ifstream input(comPath, ios::binary);

    if (!input) {
        cout << "Error opening COM file.\n";
        return false;
    }

    string outputPath =
        getDirectory(comPath) + meta.originalName;

    ofstream output(outputPath, ios::binary);

    if (!output) {
        cout << "Error creating restored file.\n";
        return false;
    }

   if (meta.totalBytes == 0) {

        if (meta.uniqueCount != 0)
            return false;

        return true;
    }

    if (meta.uniqueCount == 0)
        return false;

    DecodeNode* root = new DecodeNode();

    if (!buildDecodeTree(root, meta.codes, meta)) {

        deleteDecodeTree(root);

        cout << "Invalid Huffman codes.\n";
        return false;
    }

    DecodeNode* current = root;

    uint64_t decodedBytes = 0;

    char byte;

    while (decodedBytes < meta.totalBytes &&
           input.get(byte)) {

        unsigned char value =
            static_cast<unsigned char>(byte);
        for (int i = 7; i >= 0; i--) {

            bool bit = (value >> i) & 1;

            if (bit)
                current = current->right;
            else
                current = current->left;

            if (current == nullptr) {

                deleteDecodeTree(root);

                cout << "Decoding error.\n";
                return false;
            }

            if (current->symbol != -1) {

                output.put(
                    static_cast<char>(current->symbol)
                );

                if (!output) {

                    deleteDecodeTree(root);
                    return false;
                }

                decodedBytes++;

                current = root;

                if (decodedBytes == meta.totalBytes)
                    break;
            }
        }
    }

    bool success =
        decodedBytes == meta.totalBytes &&
        output.good();

    deleteDecodeTree(root);

    if (!success) {
        cout << "Decompression failed.\n";
        return false;
    }

    cout << "File restored successfully!\n";
    cout << "Output: " << outputPath << endl;

    return true;
}