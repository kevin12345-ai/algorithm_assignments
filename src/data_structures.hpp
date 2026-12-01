#ifndef ROGUE_PADDLE_DATA_STRUCTURES_HPP
#define ROGUE_PADDLE_DATA_STRUCTURES_HPP

#include <stddef.h>

/*
 * TODO 第 5 步：用顺序表管理一个关卡的砖块。
 * 先理解 size 表示有效元素个数，再实现插入、查找、遍历和删除。
 * 这个模板的写法只是为了复用代码，学习时可以先把 T 换成 Brick。
 */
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

/*
 * TODO 第 6 步：用循环队列管理等待生成的弹球。
 * front 指向队头，rear 指向下一个可入队位置，size 用于区分空和满。
 * 重点观察下标加一后如何通过取模回到数组开头。
 */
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

/*
 * TODO 第 7 步：用栈保存砖块碰撞效果。
 * top 指向下一个空位置，push 放入效果，pop 取出最近一次压入的效果。
 */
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
