#include <iostream>
#include <string>
#include <fstream>
using namespace std;
//  Node Struct
struct Node {
    char character;
    int frequency;

    Node* next;

    Node(char ch, int freq) {
        character = ch;
        frequency = freq;
        next = nullptr;
    }
};

// Frequency Table

int frequencyTable[256] = { 0 };

bool calculateFrequency(string filename) {

    ifstream file(filename, ios::binary);

    if (!file.is_open()) {
        cout << "Error: Cannot open file!" << endl;
        return false;
    }

    char ch;
    bool isEmpty = true;

    while (file.get(ch)) {
        frequencyTable[(unsigned char)ch]++;
        isEmpty = false;
    }

    file.close();

    if (isEmpty) {
        cout << "The file is empty!" << endl;
        return false;
    }

    return true;
}

#include <iostream>
#include <string>
#include <fstream>
using namespace std;
//  Node Struct
struct Node {
    char character;
    int frequency;

    Node* next;

    Node(char ch, int freq) {
        character = ch;
        frequency = freq;
        next = nullptr;
    }
};

// Frequency Table

int frequencyTable[256] = { 0 };

bool calculateFrequency(string filename) {

    ifstream file(filename, ios::binary);

    if (!file.is_open()) {
        cout << "Error: Cannot open file!" << endl;
        return false;
    }

    char ch;
    bool isEmpty = true;

    while (file.get(ch)) {
        frequencyTable[(unsigned char)ch]++;
        isEmpty = false;
    }

    file.close();

    if (isEmpty) {
        cout << "The file is empty!" << endl;
        return false;
    }

    return true;
}
