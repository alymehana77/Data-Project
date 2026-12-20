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
//  Linked List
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