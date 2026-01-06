// ConsoleApplication2.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include <iostream>
using namespace std;

//  hash table size
int tableSize = 10;
// hash table for probing
int hashTable[10];
// tables for chaining
int chainTable[10][10];
int chainCount[10];

// value used to mark deleted slot
int DELETED = -2;

// hash function
int hash1(int key) {
    return key % tableSize;
}

// sec hash function
int hash2(int key) {
    return 7 - (key % 7);
}

// initialize hash table
void initializeTable() {
    for (int i = 0; i < tableSize; i++) {
        //empty
        hashTable[i] = -1;
        chainCount[i] = 0;
    }
}

//display 
void displayTable() {

    cout << "\nHash Table (Probing):\n";
    for (int i = 0; i < tableSize; i++) {
        cout << i << " : ";
        if (hashTable[i] == -1)
            cout << "EMPTY";
        else if (hashTable[i] == DELETED)
            cout << "DELETED";
        else
            cout << hashTable[i];
        cout << endl;
    }

    cout << "\nHash Table (Chaining):\n";
    for (int i = 0; i < tableSize; i++) {
        cout << i << " : ";
        for (int j = 0; j < chainCount[i]; j++) {
            cout << chainTable[i][j] << " ";
        }
        cout << endl;
    }
}

//  chaining
void insertChaining(int key) {

    int index = hash1(key);

    // check duplicate
    for (int i = 0; i < chainCount[index]; i++) {
        if (chainTable[index][i] == key) {
            cout << "Duplicate key not allowed.\n";
            return;
        }
    }

    chainTable[index][chainCount[index]] = key;
    chainCount[index]++;
    cout << "Inserted using chaining.\n";
}

//   linear probing

void insertLinear(int key) {
    int index = hash1(key);
    for (int i = 0; i < tableSize; i++) {
        int pos = (index + i) % tableSize;
        if (hashTable[pos] == key) {
            cout << "Duplicate key not allowed.\n";
            return;
        }
        if (hashTable[pos] == -1 || hashTable[pos] == DELETED) {
            hashTable[pos] = key;
            cout << "Inserted using linear probing.\n";
            return;
        }
    }
    cout << "Hash table is full.\n";
}

//  quadratic probing
void insertQuadratic(int key) {
    int index = hash1(key);
    for (int i = 0; i < tableSize; i++) {
        int pos = (index + i * i) % tableSize;
        if (hashTable[pos] == key) {
            cout << "Duplicate key not allowed.\n";
            return;
        }
        if (hashTable[pos] == -1 || hashTable[pos] == DELETED) {
            hashTable[pos] = key;
            cout << "Inserted using quadratic probing.\n";
            return;
        }
    }
    cout << "Hash table is full.\n";
}

// double hashing
void insertDoubleHash(int key) {
    int index1 = hash1(key);
    int index2 = hash2(key);
    for (int i = 0; i < tableSize; i++) {
        int pos = (index1 + i * index2) % tableSize;

        if (hashTable[pos] == key) {
            cout << "Duplicate key not allowed.\n";
            return;
        }
        if (hashTable[pos] == -1 || hashTable[pos] == DELETED) {
            hashTable[pos] = key;
            cout << "Inserted using double hashing.\n";
            return;
        }
    }
    cout << "Hash table is full.\n";
}

// search key  
void searchKey(int key) {
    int index = hash1(key);

    for (int i = 0; i < tableSize; i++) {
        int pos = (index + i) % tableSize;
        if (hashTable[pos] == -1)
            break;
        if (hashTable[pos] == key) {
            cout << "Key found at index " << pos << endl;
            return;
        }
    }
    cout << "Key not found.\n";
}

//delete key 
void deleteKey(int key) {

    int index = hash1(key);

    for (int i = 0; i < tableSize; i++) {
        int pos = (index + i) % tableSize;
        if (hashTable[pos] == -1)
            break;
        if (hashTable[pos] == key) {
            hashTable[pos] = DELETED;
            cout << "Key deleted successfully.\n";
            return;
        }
    }
    cout << "Key not found.\n";
}
int main() {
    initializeTable();
    int choice, key, ch;

    do {
        cout << "\n HASH TABLE MENU \n";
        cout << "1. Insert Key\n";
        cout << "2. Search Key\n";
        cout << "3. Delete Key\n";
        cout << "4. Display Hash Table\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter key: ";
            cin >> key;
            cout << "\nChoose collision method:\n";
            cout << "1. Chaining\n";
            cout << "2. Linear Probing\n";
            cout << "3. Quadratic Probing\n";
            cout << "4. Double Hashing\n";
            cout << "Enter choice:";
            cin >> ch;

            if (ch == 1)
                insertChaining(key);
            else if (ch == 2)
                insertLinear(key);
            else if (ch == 3)
                insertQuadratic(key);
            else if (ch == 4)
                insertDoubleHash(key);
            else
                cout << "Invalid choice.\n";
            break;

        case 2:
            cout << "Enter key to search: ";
            cin >> key;
            searchKey(key);
            break;

        case 3:
            cout << "Enter key to delete: ";
            cin >> key;
            deleteKey(key);
            break;

        case 4:
            displayTable();
            break;

        case 5:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}

