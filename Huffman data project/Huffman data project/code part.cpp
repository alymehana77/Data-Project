
#include <iostream>
#include <string>
#include <fstream>
#include "compression.h"
using namespace std;

// Node Struct
struct Node {
    char character;
    int frequency;

    Node* next;
    Node* left;
    Node* right;

    Node(char ch, int freq) {
        character = ch;
        frequency = freq;
        next = nullptr;
        left = nullptr;
        right = nullptr;
    }
};

// Frequency Table
int frequencyTable[256] = { 0 };

// Huffman Codes
string codes[256];

// Calculate Frequency
bool calculateFrequency(string filename) {

    for (int i = 0; i < 256; i++) {
        frequencyTable[i] = 0;
    }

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

// Linked List
class LinkedList {

public:

    Node* head;

    LinkedList() {
        head = nullptr;
    }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void insert(char ch, int freq) {

        Node* newNode = new Node(ch, freq);

        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node* temp = head;

        while (temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    void display() {

        Node* temp = head;

        while (temp != nullptr) {

            if (temp->character == ' ')
                cout << "[SPACE]";
            else if (temp->character == '\n')
                cout << "[NEW LINE]";
            else if (temp->character == '\t')
                cout << "[TAB]";
            else
                cout << temp->character;

            cout << " : " << temp->frequency << endl;

            temp = temp->next;
        }
    }

    ~LinkedList() {

        Node* temp = head;

        while (temp != nullptr) {

            Node* nextNode = temp->next;

            delete temp;

            temp = nextNode;
        }

        head = nullptr;
    }
};

// Create Nodes
void createNodes(LinkedList& list) {

    for (int i = 0; i < 256; i++) {

        if (frequencyTable[i] > 0) {
            list.insert((char)i, frequencyTable[i]);
        }
    }
}

// Min Heap
class MinHeap {

private:

    Node** heap;
    int capacity;
    int heapSize;

    void swapNodes(int i, int j) {

        Node* temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void heapifyUp(int index) {

        while (index > 0) {

            int parent = (index - 1) / 2;

            if (heap[parent]->frequency <= heap[index]->frequency)
                break;

            swapNodes(parent, index);

            index = parent;
        }
    }

    void heapifyDown(int index) {

        while (true) {

            int smallest = index;

            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < heapSize &&
                heap[left]->frequency < heap[smallest]->frequency) {

                smallest = left;
            }

            if (right < heapSize &&
                heap[right]->frequency < heap[smallest]->frequency) {

                smallest = right;
            }

            if (smallest == index)
                break;

            swapNodes(index, smallest);

            index = smallest;
        }
    }

public:

    MinHeap(int size) {

        capacity = size;
        heapSize = 0;

        heap = new Node * [capacity];
    }

    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    void insert(Node* newNode) {

        if (heapSize == capacity) {
            cout << "Error: Heap is full!" << endl;
            return;
        }

        heap[heapSize] = newNode;

        heapifyUp(heapSize);

        heapSize++;
    }

    Node* extractMin() {

        if (heapSize == 0)
            return nullptr;

        Node* minNode = heap[0];

        heapSize--;

        if (heapSize > 0) {

            heap[0] = heap[heapSize];

            heapifyDown(0);
        }

        return minNode;
    }

    bool isEmpty() {
        return heapSize == 0;
    }

    ~MinHeap() {
        delete[] heap;
    }
};

// ======================================
// PERSON 2 - HUFFMAN TREE
// ======================================

// Build Huffman Tree
Node* buildHuffmanTree(MinHeap& heap) {

    if (heap.isEmpty())
        return nullptr;

    while (true) {

        Node* left = heap.extractMin();

        if (heap.isEmpty()) {
            return left;
        }

        Node* right = heap.extractMin();

        Node* parent = new Node(
            '\0',
            left->frequency + right->frequency
        );

        parent->left = left;
        parent->right = right;

        heap.insert(parent);
    }
}

// Generate Huffman Codes
void generateCodes(Node* root, string code) {

    if (root == nullptr)
        return;

    // Leaf Node
    if (root->left == nullptr && root->right == nullptr) {

        unsigned char ch = (unsigned char)root->character;

        if (code.empty())
            code = "0";

        codes[ch] = code;

        return;
    }

    generateCodes(root->left, code + "0");

    generateCodes(root->right, code + "1");
}

// Delete Huffman Tree
void deleteHuffmanTree(Node* root) {

    if (root == nullptr)
        return;

    deleteHuffmanTree(root->left);

    deleteHuffmanTree(root->right);

    delete root;
}

// Display Huffman Codes
void displayCodes() {

    cout << "\n========== Huffman Codes ==========\n";

    for (int i = 0; i < 256; i++) {

        if (frequencyTable[i] > 0) {

            if (i == ' ')
                cout << "[SPACE]";
            else if (i == '\n')
                cout << "[NEW LINE]";
            else if (i == '\t')
                cout << "[TAB]";
            else
                cout << (char)i;

            cout << " : " << codes[i] << endl;
        }
    }
}

// MAIN


int main() {

    string filename;

    cout << "Enter file name: ";

    cin >> filename;

    // Calculate Frequencies
    if (!calculateFrequency(filename)) {
        return 0;
    }

    // Create Linked List
    LinkedList nodes;

    createNodes(nodes);

    cout << "\n========== Frequency Table ==========\n";

    nodes.display();

    // Count Unique Characters
    int uniqueCharacters = 0;

    for (int i = 0; i < 256; i++) {

        if (frequencyTable[i] > 0)
            uniqueCharacters++;
    }

    // Create Min Heap
    MinHeap heap(uniqueCharacters);

    Node* temp = nodes.head;

    while (temp != nullptr) {

        Node* newNode = new Node(
            temp->character,
            temp->frequency
        );

        heap.insert(newNode);

        temp = temp->next;
    }

    // Build Huffman Tree
    Node* root = buildHuffmanTree(heap);

    cout << "\n========== Huffman Tree ==========\n";

    cout << "Huffman Tree built successfully!" << endl;

    // Generate Codes
    generateCodes(root, "");

    // Display Codes
    displayCodes();

    
    string compressedFile = filename + ".huff";

    if (compressFile(filename, compressedFile, codes)) {

        // DECOMPRESSION
        string decompressedFile = filename + ".decompressed";

        decompressFile(compressedFile, decompressedFile);
    }

    // Delete Tree
    deleteHuffmanTree(root);

    cout << "\nProgram finished successfully!" << endl;

    return 0;
}