#include <iostream>
#include <string>
#include <fstream>
using namespace std;
//  Node Struct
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

// Linked List
class LinkedList {

public:

    Node* head;

    LinkedList() {
        head = nullptr;
    }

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

//  Create Nodes

LinkedList createNodes() {

    LinkedList list;

    for (int i = 0; i < 256; i++) {

        if (frequencyTable[i] > 0) {
            list.insert((char)i, frequencyTable[i]);
        }
    }

    return list;
}

//  Min Heap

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

    void insert(Node* newNode) {

        if (heapSize == capacity)
            return;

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
// Build Huffman Tree
Node* buildHuffmanTree(MinHeap& heap) {

    while (!heap.isEmpty()) {

        // Extract the two minimum nodes
        Node* leftNode = heap.extractMin();

        if (heap.isEmpty()) {
            return leftNode;
        }

        Node* rightNode = heap.extractMin();

        // Create a new parent node
        Node* parent = new Node(
            '\0',
            leftNode->frequency + rightNode->frequency
        );

        // Connect the children
        parent->left = leftNode;
        parent->right = rightNode;

        // Insert the parent back into Min Heap
        heap.insert(parent);
    }

    return nullptr;
}
// Generate Huffman Codes
void generateCodes(Node* root, string code, string codes[256]) {

    // Check if the tree is empty
    if (root == nullptr) {
        return;
    }

    // Check if the current node is a leaf
    if (root->left == nullptr && root->right == nullptr) {

        unsigned char ch = (unsigned char)root->character;

        // Handle the case of only one unique character
        if (code == "") {
            code = "0";
        }

        codes[ch] = code;

        return;
    }

    // Traverse left with 0
    generateCodes(root->left, code + "0", codes);

    // Traverse right with 1
    generateCodes(root->right, code + "1", codes);
}
//  Main

int main() {

    string filename;

    cout << "Enter file name: ";
    cin >> filename;

    // Calculate Frequencies
    if (!calculateFrequency(filename)) {
        return 0;
    }

    // Create Linked List
    LinkedList nodes = createNodes();

    cout << "\n========== Frequency Table ==========\n";

    nodes.display();

    // Count unique characters
    int uniqueCharacters = 0;

    for (int i = 0; i < 256; i++) {
        if (frequencyTable[i] > 0) {
            uniqueCharacters++;
        }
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

    // Generate Huffman Codes
    string codes[256];

    generateCodes(root, "", codes);

    // Display Huffman Codes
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

    return 0;
}

