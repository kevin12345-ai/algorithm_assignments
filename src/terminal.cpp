#include "terminal.hpp"

#include <cstdlib>
#include <iostream>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

namespace {
termios savedSettings;
bool settingsSaved = false;

bool keyAvailable(int milliseconds) {
    fd_set inputSet;
    FD_ZERO(&inputSet);
    FD_SET(STDIN_FILENO, &inputSet);
    timeval timeout;
    timeout.tv_sec = milliseconds / 1000;
    timeout.tv_usec = (milliseconds % 1000) * 1000;
    return select(STDIN_FILENO + 1, &inputSet, nullptr, nullptr, &timeout) > 0;
}
}

Terminal::Terminal() : active(false), colors(std::getenv("NO_COLOR") == nullptr) {
    // TODO 第 2 步：先理解 termios 如何让输入不需要回车，再考虑 Windows 兼容。
    if (isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &savedSettings) == 0) {
        settingsSaved = true;
        termios raw = savedSettings;
        raw.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
        raw.c_iflag &= static_cast<tcflag_t>(~(IXON | ICRNL));
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == 0) active = true;
    }
    hideCursor();
}

Terminal::~Terminal() {
    restore();
    showCursor();
    resetColor();
    std::cout << '\n';
}

void Terminal::restore() {
    if (active && settingsSaved) tcsetattr(STDIN_FILENO, TCSAFLUSH, &savedSettings);
    active = false;
}

void Terminal::beginLineInput() {
    restore();
    showCursor();
}

void Terminal::endLineInput() {
    if (settingsSaved && !active) {
        termios raw = savedSettings;
        raw.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
        raw.c_iflag &= static_cast<tcflag_t>(~(IXON | ICRNL));
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == 0) active = true;
    }
    hideCursor();
}

int Terminal::readKey() {
    // TODO 第 2 步：如果要增加暂停、技能或菜单快捷键，在这里增加按键映射。
    unsigned char ch = 0;
    if (!keyAvailable(0) || read(STDIN_FILENO, &ch, 1) != 1) return KEY_NONE;
    if (ch == 27) {
        unsigned char next[2] = {0, 0};
        if (!keyAvailable(20) || read(STDIN_FILENO, &next[0], 1) != 1) return KEY_ESCAPE;
        if (next[0] != '[' || !keyAvailable(20) || read(STDIN_FILENO, &next[1], 1) != 1) return KEY_NONE;
        if (next[1] == 'D') return KEY_LEFT;
        if (next[1] == 'C') return KEY_RIGHT;
        return KEY_NONE;
    }
    if (ch == 'a' || ch == 'A') return KEY_LEFT;
    if (ch == 'd' || ch == 'D') return KEY_RIGHT;
    if (ch == ' ') return ' ';
    if (ch == 'p' || ch == 'P') return 'p';
    if (ch == 'q' || ch == 'Q') return 'q';
    return ch;
}

void Terminal::hideCursor() const { std::cout << "\033[?25l"; }
void Terminal::showCursor() const { std::cout << "\033[?25h"; }
void Terminal::clear() const { std::cout << "\033[2J\033[H"; }
void Terminal::moveHome() const { std::cout << "\033[H"; }
void Terminal::resetColor() const { if (colors) std::cout << "\033[0m"; }
void Terminal::setColor(int color) const {
    if (colors) std::cout << "\033[" << color << 'm';
}
