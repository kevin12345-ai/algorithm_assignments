#ifndef ROGUE_PADDLE_DATA_STRUCTURES_HPP
#define ROGUE_PADDLE_DATA_STRUCTURES_HPP

#include <stddef.h>

/* A fixed-capacity sequential list used to manage the bricks in a level. */
template <typename T, int Capacity>
struct SequentialList {
    T items[Capacity];
    int size;

    void init() { size = 0; }

    bool insert(int index, const T& value) {
        if (size >= Capacity || index < 0 || index > size) return false;
        for (int i = size; i > index; --i) items[i] = items[i - 1];
        items[index] = value;
        ++size;
        return true;
    }

    bool pushBack(const T& value) { return insert(size, value); }

    bool erase(int index) {
        if (index < 0 || index >= size) return false;
        for (int i = index; i < size - 1; ++i) items[i] = items[i + 1];
        --size;
        return true;
    }

    int findByKey(int key) const {
        for (int i = 0; i < size; ++i) {
            if (items[i].key == key) return i;
        }
        return -1;
    }
};

/* A ring-buffer queue used to schedule balls created by skills and bricks. */
template <typename T, int Capacity>
struct CircularQueue {
    T items[Capacity];
    int front;
    int rear;
    int size;

    void init() { front = rear = size = 0; }
    bool empty() const { return size == 0; }
    bool full() const { return size == Capacity; }

    bool enqueue(const T& value) {
        if (full()) return false;
        items[rear] = value;
        rear = (rear + 1) % Capacity;
        ++size;
        return true;
    }

    bool dequeue(T& value) {
        if (empty()) return false;
        value = items[front];
        front = (front + 1) % Capacity;
        --size;
        return true;
    }
};

/* A stack of collision effects, processed in reverse insertion order. */
template <typename T, int Capacity>
struct EffectStack {
    T items[Capacity];
    int top;

    void init() { top = 0; }
    bool empty() const { return top == 0; }
    bool push(const T& value) {
        if (top == Capacity) return false;
        items[top++] = value;
        return true;
    }
    bool pop(T& value) {
        if (empty()) return false;
        value = items[--top];
        return true;
    }
};

#endif
