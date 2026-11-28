#ifndef SUDOKUGAME_STACK_H
#define SUDOKUGAME_STACK_H

template<typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        Node(T val) : data(val), next(nullptr) {}
    };

    Node* top;
    int size;

public:
    Stack() : top(nullptr), size(0) {}

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(T value) {
        Node* newNode = new Node(value);
        newNode->next = top;
        top = newNode;
        size++;
    }

    void pop() {
        if (isEmpty()) return;
        Node* temp = top;
        top = top->next;
        delete temp;
        size--;
    }

    T peek() {
        return top->data;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    int getSize() { return size; }
};

#endif //SUDOKUGAME_STACK_H