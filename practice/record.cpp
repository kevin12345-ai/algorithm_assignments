#include "record.hpp"

#include <iomanip>

bool operator>(const PlayerRecord& a, const PlayerRecord& b) {
    // [任务 3.1] 优先比较 score：如果 a.score != b.score，返回 a.score > b.score；
    // 如果分数相同，再比较 level（a.level > b.level）。
    (void)a;
    (void)b;
    return false;
}

std::ostream& operator<<(std::ostream& out, const PlayerRecord& r) {
    // [任务 3.2] 格式化输出玩家信息，例如：
    // out << std::left << std::setw(12) << r.name
    //     << " 分数:" << std::setw(6) << r.score
    //     << " 关卡:" << std::setw(3) << r.level
    //     << " 金币:" << r.coins;
    // 最后一定要 return out; 以支持链式输出（cout << r << "\n"）。
    (void)r;
    return out;
}

std::istream& operator>>(std::istream& in, PlayerRecord& r) {
    // [任务 3.3] 从输入流读取玩家昵称（注意不要越界，可用 std::setw(sizeof(r.name))）：
    // 例如：in >> std::setw(sizeof(r.name)) >> r.name;
    // 如果是手动录入演示记录，也可以依次读入 name、score、level、coins。
    // 最后记得 return in;
    (void)r;
    return in;
}

void sortRecords(PlayerRecord records[], int count) {
    // [任务 3.4] 使用冒泡排序实现降序排列（分数高的排在前面）：
    // 外层循环 i 从 0 到 count - 2：
    //   内层循环 j 从 0 到 count - 2 - i：
    //     如果 records[j + 1] > records[j]，就交换两者（用临时变量 PlayerRecord tmp）。
    (void)records;
    (void)count;
}

void showLeaderboard(const PlayerRecord records[], int count) {
    std::cout << "\n========== 排行榜 ==========\n";
    if (count <= 0) {
        std::cout << "暂无战绩记录。\n";
        return;
    }
    for (int i = 0; i < count; ++i) {
        std::cout << (i + 1) << ". " << records[i] << "\n";
    }
}
