#ifndef SUDOKUGAME_PRIORITYQUEUE_H
#define SUDOKUGAME_PRIORITYQUEUE_H

#include "GameStructures.h"  // For Hint

class PriorityQueue {
private:
    Hint* heap;
    int capacity;
    int size;

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[index].priority < heap[parent].priority) {
                Hint temp = heap[index];
                heap[index] = heap[parent];
                heap[parent] = temp;
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int smallest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < size && heap[left].priority < heap[smallest].priority) {
                smallest = left;
            }
            if (right < size && heap[right].priority < heap[smallest].priority) {
                smallest = right;
            }

            if (smallest != index) {
                Hint temp = heap[index];
                heap[index] = heap[smallest];
                heap[smallest] = temp;
                index = smallest;
            }
            else {
                break;
            }
        }
    }

public:
    PriorityQueue() : capacity(100), size(0) {
        heap = new Hint[capacity];
    }

    ~PriorityQueue() {
        delete[] heap;
    }

    void push(Hint h) {
        if (size >= capacity) return;
        heap[size] = h;
        heapifyUp(size);
        size++;
    }

    Hint pop() {
        if (size == 0) return Hint();
        Hint top = heap[0];
        heap[0] = heap[size - 1];
        size--;
        heapifyDown(0);
        return top;
    }

    bool isEmpty() { return size == 0; }
    void clear() { size = 0; }
};

#endif //SUDOKUGAME_PRIORITYQUEUE_H