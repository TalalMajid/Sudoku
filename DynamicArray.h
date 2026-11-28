#ifndef SUDOKUGAME_DYNAMICARRAY_H
#define SUDOKUGAME_DYNAMICARRAY_H

template<typename T>
class DynamicArray {
private:
    T* data;
    int capacity;
    int size;

    void resize() {
        capacity *= 2;
        T* newData = new T[capacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    DynamicArray() : capacity(10), size(0) {
        data = new T[capacity];
    }

    DynamicArray(int initialSize, T defaultValue = T()) : capacity(initialSize * 2), size(initialSize) {
        data = new T[capacity];
        for (int i = 0; i < size; i++) {
            data[i] = defaultValue;
        }
    }

    ~DynamicArray() {
        delete[] data;
    }

    void push_back(const T& value) {
        if (size >= capacity) resize();
        data[size++] = value;
    }

    void pop_back() {
        if (size > 0) size--;
    }

    T& operator[](int index) {              // read and write (non-const)
        return data[index];
    }

    const T& operator[](int index) const {  // read only (for const array)
        return data[index];
    }

    int getSize() const { return size; }
    bool empty() const { return size == 0; }
    void clear() { size = 0; }
};

#endif //SUDOKUGAME_DYNAMICARRAY_H