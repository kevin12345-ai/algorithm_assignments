#include "terminal.hpp"

#include <iostream>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

static termios g_oldTermios;
static bool g_saved = false;
static bool g_rawMode = false;

void initTerminal() {
    // [任务 4.1] 关闭终端行缓冲(ICANON)和回显(ECHO)，让按键不用按回车就能立即读取
    // 思路：
    //   1) 用 isatty(STDIN_FILENO) 确认当前是终端，用 tcgetattr(STDIN_FILENO, &g_oldTermios) 保存原配置。
    //   2) 拷贝一份 termios raw = g_oldTermios;
    //   3) 关闭标志位：raw.c_lflag &= ~(ICANON | ECHO);
    //   4) 调用 tcsetattr(STDIN_FILENO, TCSANOW, &raw); 并置 g_rawMode = true;
    // 坑点提醒：退出游戏时一定要调用 restoreTerminal()，否则终端会变成看不到输入字符的状态（遇到时盲打 reset 回车恢复）。
    if (isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &g_oldTermios) == 0) {
        g_saved = true;
    }
}

void restoreTerminal() {
    if (g_saved && g_rawMode) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &g_oldTermios);
        g_rawMode = false;
    }
    showCursor();
}

int readKey() {
    // [任务 4.2] 非阻塞读取一个按键
    // 思路：
    //   1) 用 select() 等待 STDIN_FILENO，超时时间设短一点（例如 tv_sec = 0, tv_usec = 5000）。
    //      如果 select 返回 <= 0，说明当前没按键，直接返回 KEY_NONE。
    //   2) 用 read(STDIN_FILENO, &ch, 1) 读出 1 个字节。
    //   3) 普通按键（如 'a', 'd', ' ', 'q', 'p'）直接返回 (unsigned char)ch。
    //   4) 进阶：如果读到 27 (ESC)，再非阻塞探测后面 2 个字节：
    //      如果是 '[' + 'D' 返回 KEY_LEFT，'[' + 'C' 返回 KEY_RIGHT，否则返回 KEY_ESCAPE。
    return KEY_NONE;
}

void clearScreen() {
    std::cout << "\033[2J\033[H" << std::flush;
}

void moveCursorHome() {
    // 每帧重绘时只把光标移回左上角，比清屏更少闪烁
    std::cout << "\033[H";
}

void hideCursor() {
    std::cout << "\033[?25l" << std::flush;
}

void showCursor() {
    std::cout << "\033[?25h" << std::flush;
}

void setTextColor(int ansiColor) {
    // 常用颜色码：31红 32绿 33黄 34蓝 35紫 36青 37白
    std::cout << "\033[" << ansiColor << 'm';
}

void resetTextColor() {
    std::cout << "\033[0m";
}
