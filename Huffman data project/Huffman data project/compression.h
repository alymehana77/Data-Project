

#pragma once

#include <string>
using namespace std;

bool compressFile(
    const string& inputFile,
    const string& outputFile,
    const string codes[256]
);

bool decompressFile(
    const string& inputFile,
    const string& outputFile
);

