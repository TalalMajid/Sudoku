#ifndef SUDOKUGAME_HASHSET_H
#define SUDOKUGAME_HASHSET_H

class HashSet {
private:
    struct Node {
        int key;
        Node* next;
        Node(int k) : key(k), next(nullptr) {}
    };

    Node** table;
    int capacity;
    int size;

    int hash(int key) {
        return abs(key) % capacity;
    }

public:
    HashSet(int cap = 20) : capacity(cap), size(0) {
        table = new Node*[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i] = nullptr;
        }
    }

    ~HashSet() {
        for (int i = 0; i < capacity; i++) {
            Node* current = table[i];
            while (current) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }

    void insert(int key) {
        int idx = hash(key);
        Node* current = table[idx];

        while (current) {
            if (current->key == key) return;    // don't add duplicate
            current = current->next;
        }

        Node* newNode = new Node(key);
        newNode->next = table[idx];    // add at head
        table[idx] = newNode;          // make newNode the head
        size++;
    }

    void remove(int key) {
        int idx = hash(key);
        Node* current = table[idx];
        Node* prev = nullptr;

        while (current) {
            if (current->key == key) {
                if (prev) {
                    prev->next = current->next;
                } else {
                    table[idx] = current->next;
                }
                delete current;
                size--;
                return;
            }
            prev = current;
            current = current->next;
        }
    }

    bool contains(int key) {
        int idx = hash(key);
        Node* current = table[idx];

        while (current) {
            if (current->key == key) return true;
            current = current->next;
        }
        return false;
    }

    void clear() {
        for (int i = 0; i < capacity; i++) {
            Node* current = table[i];
            while (current) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
            table[i] = nullptr;
        }
        size = 0;
    }

    int getSize() { return size; }
};

#endif //SUDOKUGAME_HASHSET_H