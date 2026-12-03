#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

/**
 * @brief Interactive Windows console UI helper for the Calculator app.
 *
 * Uses only C-strings and `int` flags (`1` / `0`) — no `std::string` or `bool`.
 */
class ConsoleUI {
private:
    void* consoleHandle;

public:
    enum Color {
        CLR_DEFAULT = 7,
        CLR_MUTED = 8,
        CLR_SUCCESS = 10,
        CLR_HEADER = 11,
        CLR_ERROR = 12,
        CLR_INPUT = 14,
        CLR_HIGHLIGHT = 31
    };

    ConsoleUI();

    void clearScreen() const;
    void gotoxy(int x, int y) const;
    void setColor(int color) const;
    void resetColor() const;
    void setCursorVisible(int visible) const;

    void drawBanner(const char* title, const char* subtitle = nullptr) const;
    void drawDivider(int y, int width = 66) const;
    void showMessage(int y, const char* msg, int isError = 0) const;
    void waitForKey(const char* prompt = "Press any key to continue...") const;
    void waitForEsc(const char* prompt = "Press ESC to return...") const;

    int showMenu(const char* title, const char* subtitle,
                 const char* items[], int count) const;

    int readLine(int x, int y, int maxLen, char* outBuf, int bufSize,
                 const char* initialValue = nullptr, int numericOnly = 0,
                 int statusY = -1) const;

    int readDouble(int x, int y, int maxLen, double* outValue,
                   int hasDefault = 0, double defaultVal = 0.0, int statusY = -1) const;
};

#endif
