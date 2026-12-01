#ifndef ROGUE_PADDLE_PRACTICE_TERMINAL_HPP
#define ROGUE_PADDLE_PRACTICE_TERMINAL_HPP

enum KeyCode {
    KEY_NONE = 0,
    KEY_LEFT = 1001,
    KEY_RIGHT,
    KEY_ESCAPE
};

/* TODO 第 2 步：把按键原始字符转为 KeyCode，游戏逻辑就不用处理转义序列。 */
void initializeTerminal();
void restoreTerminal();
int readKey();
void clearScreen();
void moveCursorHome();
void setTextColor(int ansiColor);
void resetTextColor();

#endif
