#ifndef RECORD_H
#define RECORD_H

#include <iostream>

// ============================================================
// 模块 3：玩家战绩与排行榜（对应对象数组排序、>> 和 << 运算符重载）
// ============================================================

struct PlayerRecord {
    char name[24];  // 玩家昵称（不含空格）
    int score;      // 最终得分
    int level;      // 到达关卡
    int coins;      // 获得金币
};

// [任务 3.1 - 运算符重载进阶关]
// 比较两条记录的排名高低（优先比 score，同分比 level）
bool operator>(const PlayerRecord& a, const PlayerRecord& b);

// [任务 3.2 - 运算符重载进阶关]
// 输出重载：支持直接用 std::cout << record 打印一条战绩
std::ostream& operator<<(std::ostream& out, const PlayerRecord& r);

// [任务 3.3 - 运算符重载进阶关]
// 输入重载：支持直接用 std::cin >> record 录入一条战绩
std::istream& operator>>(std::istream& in, PlayerRecord& r);

// [任务 3.4 - 排序算法]
// 用冒泡排序把 records[0..count-1] 按分数从高到低排序（直接用上面重载好的 >）
void sortRecords(PlayerRecord records[], int count);

// 打印完整排行榜
void showLeaderboard(const PlayerRecord records[], int count);

#endif
