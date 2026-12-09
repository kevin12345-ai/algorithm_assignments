#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

// ============================================================
// 模块 2：核心数据结构（对应课本第二章：线性表，第四章：栈和队列）
// 说明：这里采用课本常见的定长数组结构体写法，不使用 STL 和复杂模板，方便理解与答辩讲解。
// 建议先在主菜单的“数据结构自测”里把这三个结构测通，再接入游戏循环。
// ============================================================

const int MAX_BRICKS = 100;
const int MAX_BALLS = 48;
const int MAX_EFFECTS = 64;

// 弹球结构体
struct Ball {
    double x;       // 球心横坐标
    double y;       // 球心纵坐标
    double vx;      // 横向速度（每帧位移）
    double vy;      // 纵向速度（每帧位移）
    int color;      // ANSI 颜色编号（如 32 绿、36 青、35 紫、37 白）
    bool launched;  // false 表示吸附在托盘上等待发射
};

// 砖块结构体
struct Brick {
    int key;        // 砖块唯一编号（顺序表按 key 查找用）
    int x;          // 左上角横坐标
    int y;          // 左上角纵坐标
    int width;      // 砖块宽度（占用的字符格数）
    int hp;         // 剩余耐久，归零后从顺序表删除
    int type;       // 砖块类型：0普通，1绿砖(分裂)，2青砖(减速)，3紫砖(充能)
};

// 碰撞触发的效果结构体
struct CollisionEffect {
    int type;       // 效果类型（对应砖块 type）
    int x;          // 触发位置横坐标
    int y;          // 触发位置纵坐标
};

// ------------------------------------------------------------
// 1. 顺序表（管理当前关卡的砖块）
// 逻辑结构：有效砖块连续存放在 data[0 .. size-1] 中
// ------------------------------------------------------------
struct BrickList {
    Brick data[MAX_BRICKS];
    int size;

    void init() {
        size = 0;
    }

    // [任务 2.1] 在指定下标 index 处插入一个砖块
    // 思路：
    //   1) 边界检查：如果表已满 (size >= MAX_BRICKS) 或位置非法 (index < 0 || index > size)，返回 false。
    //   2) 从后往前搬移元素：for (int i = size; i > index; --i) data[i] = data[i - 1];
    //   3) 写入 data[index] = value; 并让 size++，返回 true。
    bool insert(int index, const Brick& value) {
        if (size >= MAX_BRICKS || index < 0 || index > size) {
            return false;
        }
        for (int i = size; i > index; --i) {
            data[i] = data[i - 1];
        }
        data[index] = value;
        size++;
        return true;
    }

    // 尾插快捷函数（实现 insert 后它就自动可用）
    bool pushBack(const Brick& value) {
        return insert(size, value);
    }

    // [任务 2.2] 删除指定下标 index 处的砖块
    // 思路：
    //   1) 边界检查：如果 index < 0 || index >= size，返回 false。
    //   2) 从前往后把后面的元素左移一格：for (int i = index; i < size - 1; ++i) data[i] = data[i + 1];
    //   3) size--，返回 true。
    // 坑点提醒：以后在游戏里边遍历边删除砖块时，删除后要记得让外层循环下标退回一格（或倒序遍历），否则会跳过下一个砖块！
    bool erase(int index) {
        if (index < 0 || index >= size) {
            return false;
        }
        for (int i = index; i < size - 1; ++i) {
            data[i] = data[i + 1];
        }
        size--;
        return true;
    }

    // [任务 2.3] 按编号 key 线性查找砖块，找到返回下标，找不到返回 -1
    int findByKey(int key) const {
        for (int i = 0; i < size; ++i) {
            if (data[i].key == key) {
                return i;
            }
        }
        return -1;
    }
};

// ------------------------------------------------------------
// 2. 循环队列（管理等待生成到场上的弹球，先进先出 FIFO）
// 逻辑结构：front 指队头元素，rear 指下一个写入位置，size 区分队空与队满
// ------------------------------------------------------------
struct BallQueue {
    Ball data[MAX_BALLS];
    int front;
    int rear;
    int size;

    void init() {
        front = 0;
        rear = 0;
        size = 0;
    }

    bool isEmpty() const { return size == 0; }
    bool isFull() const { return size == MAX_BALLS; }

    // [任务 2.4] 入队
    // 思路：
    //   1) 如果 isFull()，返回 false。
    //   2) 把 value 放入 data[rear]。
    //   3) 队尾循环后移：rear = (rear + 1) % MAX_BALLS;
    //   4) size++，返回 true。
    bool enqueue(const Ball& value) {
        if (isFull()) {
            return false;
        }
        data[rear] = value;
        // 对队尾取余，使其循环回到数组开头，实现头尾相连
        rear = (rear + 1) % MAX_BALLS;
        size++;
        return true;
    }

    // [任务 2.5] 出队（取出的元素通过指针 out 传出）
    // 思路：
    //   1) 如果 isEmpty() 或 out == nullptr，返回 false。
    //   2) *out = data[front];
    //   3) 队头循环后移：front = (front + 1) % MAX_BALLS;
    //   4) size--，返回 true。
    bool dequeue(Ball* out) {
        if (isEmpty() || out == nullptr) {
            return false;
        }
        *out = data[front];
        front = (front + 1) % MAX_BALLS;
        size--;
        return true;
    }
};

// ------------------------------------------------------------
// 3. 顺序栈（暂存击碎特殊砖块触发的效果，后进先出 LIFO）
// 逻辑结构：top 指向下一个空闲位置，top == 0 表示空栈，top == MAX_EFFECTS 表示栈满
// ------------------------------------------------------------
struct EffectStack {
    CollisionEffect data[MAX_EFFECTS];
    int top;

    void init() {
        top = 0;
    }

    bool isEmpty() const { return top == 0; }
    bool isFull() const { return top == MAX_EFFECTS; }

    // [任务 2.6] 压栈
    // 思路：栈满返回 false；否则 data[top] = value; top++; 返回 true。
    bool push(const CollisionEffect& value) {
        if (isFull()) {
            return false;
        }
        data[top] = value;
        top++;
        return true;
    }

    // [任务 2.7] 弹栈（取出的元素通过指针 out 传出）
    // 思路：栈空或 out == nullptr 返回 false；否则先 top--，再 *out = data[top]; 返回 true。
    bool pop(CollisionEffect* out) {
        if (isEmpty() || out == nullptr) {
            return false;
        }
        top--;
        *out = data[top];
        return true;
    }
};

#endif
