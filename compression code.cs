#ifndef COMPRESSION_IO_H
#define COMPRESSION_IO_H

#include <string>
#include <cstdint>

using namespace std;

struct CodHeaderData {
    string originalName;
    uint64_t totalBytes;
    uint16_t uniqueCount;
    string codes[256];

    CodHeaderData() {
        totalBytes = 0;
        uniqueCount = 0;
    }
};

bool encodeAndWriteComFile(
    const string& inputPath,
    const string& comPath,
    const string codes[256]
);

bool writeCodFile(
    const string& inputPath,
    const string& codPath,
    const string codes[256]
);

bool readCodFile(
    const string& codPath,
    CodHeaderData& meta
);


bool decodeAndRestoreFile(
    const string& comPath,
    const CodHeaderData& meta
);

#endif