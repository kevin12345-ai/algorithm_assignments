#include "terminal.hpp"

// <iostream> 的 cout 用于输出终端控制序列和画面字符。
#include <iostream>
// <termios.h> 保存并修改 Linux 终端属性，可关闭行缓冲和输入回显。
#include <termios.h>
// <unistd.h> 提供 read、isatty 和 STDIN_FILENO 等 POSIX 终端接口。
#include <unistd.h>
// <sys/select.h> 提供 select，可在读取前检查键盘是否已有输入。
#include <sys/select.h>

namespace {
termios originalSettings;
bool settingsSaved = false;
bool rawModeEnabled = false;
}

void initializeTerminal() {
    // TODO 第 2 步：用 tcgetattr 保存设置，再用 tcsetattr 关闭 ICANON 和 ECHO。
    // ICANON 代表按行缓冲，ECHO 代表把输入字符显示出来。
    if (isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &originalSettings) == 0) {
        settingsSaved = true;
    }
}

void restoreTerminal() {
    // TODO 第 2 步：如果已保存原始设置，用 tcsetattr 在退出时恢复。
    if (settingsSaved && rawModeEnabled) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &originalSettings);
        rawModeEnabled = false;
    }
}

int readKey() {
    // TODO 第 2 步：用 select 设置短 timeout，无输入时返回 KEY_NONE。
    // 有输入时用 read 读取一个字节，并把 ESC [ A/B/C/D 解析成方向键。
    return KEY_NONE;
}

void clearScreen() {
    // ANSI 转义序列由终端解释，不是图形库调用。
    std::cout << "\033[2J\033[H" << std::flush;
}

void moveCursorHome() {
    // TODO 第 3 步：每帧重绘时移动光标，减少清屏带来的闪烁。
    std::cout << "\033[H";
}

void setTextColor(int ansiColor) {
    // TODO 第 3 步：根据球和砖块的类型传入 ANSI 颜色编号。
    std::cout << "\033[" << ansiColor << 'm';
}

void resetTextColor() {
    std::cout << "\033[0m";
}
