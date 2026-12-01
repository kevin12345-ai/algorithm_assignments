#ifndef ROGUE_PADDLE_TERMINAL_HPP
#define ROGUE_PADDLE_TERMINAL_HPP

enum KeyCode {
    KEY_NONE = 0,
    KEY_LEFT = 1001,
    KEY_RIGHT,
    KEY_ESCAPE
};

class Terminal {
public:
    Terminal();
    ~Terminal();
    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;

    int readKey();
    bool colorsEnabled() const { return colors; }
    void hideCursor() const;
    void showCursor() const;
    void clear() const;
    void moveHome() const;
    void resetColor() const;
    void setColor(int color) const;
    void beginLineInput();
    void endLineInput();

private:
    bool active;
    bool colors;
    void restore();
};

#endif
