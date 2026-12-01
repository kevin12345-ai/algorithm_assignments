#ifndef ROGUE_PADDLE_PRACTICE_DATA_STRUCTURES_HPP
#define ROGUE_PADDLE_PRACTICE_DATA_STRUCTURES_HPP

/*
 * TODO 第 5 步：用固定数组实现砖块顺序表。
 * 原理：有效数据放在 items[0..size-1]，删除时将后续元素向左搬移。
 * T 是元素类型，Capacity 是编译期容量，不需要动态内存和 vector。
 */
template <typename T, int Capacity>
struct SequentialList {
    T items[Capacity];
    int size;

    void initialize() { size = 0; }
    bool insert(int index, const T& value) {
        // TODO：检查容量和位置，从尾到头搬移元素，再写入 value。
        (void)index;
        (void)value;
        return false;
    }
    bool erase(int index) {
        // TODO：检查位置，把 index 后面的元素向左搬一格。
        (void)index;
        return false;
    }
    int findByKey(int key) const {
        // TODO：从头到尾线性查找，找到后返回下标，未找到返回 -1。
        (void)key;
        return -1;
    }
};

/*
 * TODO 第 6 步：用循环队列保存等待生成的球。
 * 原理：front 指队头，rear 指下一个写入位置，更新下标时对 Capacity 取模。
 * 队列按先进先出 FIFO 工作，size 用来区分空队列和满队列。
 */
template <typename T, int Capacity>
struct CircularQueue {
    T items[Capacity];
    int front;
    int rear;
    int size;

    void initialize() { front = rear = size = 0; }
    bool empty() const { return size == 0; }
    bool full() const { return size == Capacity; }
    bool enqueue(const T& value) {
        // TODO：满队列拒绝入队，否则保存数据、推进 rear 并增加 size。
        (void)value;
        return false;
    }
    bool dequeue(T* value) {
        // TODO：空队列拒绝出队，否则取出 front、推进 front 并减少 size。
        (void)value;
        return false;
    }
};

/*
 * TODO 第 7 步：用栈暂存砖块触发效果。
 * 原理：top 表示下一个空位置，push 入栈，pop 弹栈，后进先出 LIFO。
 */
template <typename T, int Capacity>
struct EffectStack {
    T items[Capacity];
    int top;

    void initialize() { top = 0; }
    bool empty() const { return top == 0; }
    bool push(const T& value) {
        // TODO：栈满时返回 false，否则写入 items[top] 并增加 top。
        (void)value;
        return false;
    }
    bool pop(T* value) {
        // TODO：栈空时返回 false，否则先减少 top 再取出栈顶元素。
        (void)value;
        return false;
    }
};

#endif
