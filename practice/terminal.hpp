#ifndef TERMINAL_H
#define TERMINAL_H

// ============================================================
// 模块 4：Linux 终端实时输入与彩色绘制控制
// ============================================================

enum KeyCode {
    KEY_NONE = 0,
    KEY_LEFT = 1001,
    KEY_RIGHT,
    KEY_UP,
    KEY_DOWN,
    KEY_ESCAPE
};

void initTerminal();
void restoreTerminal();
int readKey();
void clearScreen();
void moveCursorHome();
void hideCursor();
void showCursor();
void setTextColor(int ansiColor);
void resetTextColor();

#endif
