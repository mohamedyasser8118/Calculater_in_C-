#include <windows.h>
#include <conio.h>
#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <cstdio>
#include "ConsoleUI.h"

using namespace std;

// --- Internal helpers ---

static void redrawEditorField(const ConsoleUI& ui, int x, int y, const char* line, int len) {
    ui.gotoxy(x, y);
    ui.setColor(ConsoleUI::CLR_INPUT);
    for (int i = 0; i < len; ++i) {
        cout << line[i];
    }
    ui.resetColor();
}

static void drawEditorModeStatus(const ConsoleUI& ui, int statusY, int insertMode) {
    if (statusY < 0) return;
    ui.gotoxy(2, statusY);
    ui.setColor(ConsoleUI::CLR_MUTED);
    if (insertMode != 0) {
        cout << "Mode: INSERT    | [Insert] Toggle  [Enter] Confirm  [ESC] Cancel   ";
    } else {
        cout << "Mode: OVERWRITE | [Insert] Toggle  [Enter] Confirm  [ESC] Cancel   ";
    }
    ui.resetColor();
}

static void drawMenuRow(const ConsoleUI& ui, int row, int index, const char* label, int selected) {
    ui.gotoxy(4, row);
    if (selected != 0) {
        ui.setColor(ConsoleUI::CLR_HIGHLIGHT);
        cout << " > " << (index + 1) << ". " << label;
    } else {
        ui.setColor(ConsoleUI::CLR_DEFAULT);
        cout << "   " << (index + 1) << ". " << label;
    }
    int len = static_cast<int>(strlen(label));
    for (int s = len; s < 48; ++s) {
        cout << ' ';
    }
    ui.resetColor();
}

// --- ConsoleUI Implementation ---

ConsoleUI::ConsoleUI() {
    this->consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
}

void ConsoleUI::clearScreen() const {
    system("cls");
}

void ConsoleUI::gotoxy(int x, int y) const {
    COORD c;
    c.X = static_cast<SHORT>(x);
    c.Y = static_cast<SHORT>(y);
    SetConsoleCursorPosition(static_cast<HANDLE>(this->consoleHandle), c);
}

void ConsoleUI::setColor(int color) const {
    SetConsoleTextAttribute(static_cast<HANDLE>(this->consoleHandle), static_cast<WORD>(color));
}

void ConsoleUI::resetColor() const {
    setColor(CLR_DEFAULT);
}

void ConsoleUI::setCursorVisible(int visible) const {
    CONSOLE_CURSOR_INFO info;
    HANDLE h = static_cast<HANDLE>(this->consoleHandle);
    if (GetConsoleCursorInfo(h, &info)) {
        info.bVisible = (visible != 0) ? TRUE : FALSE;
        SetConsoleCursorInfo(h, &info);
    }
}

void ConsoleUI::drawBanner(const char* title, const char* subtitle) const {
    clearScreen();
    setColor(CLR_HEADER);
    gotoxy(2, 0);
    cout << "==================================================================";
    gotoxy(4, 1);
    cout << (title != nullptr ? title : "");
    if (subtitle != nullptr && subtitle[0] != '\0') {
        setColor(CLR_MUTED);
        gotoxy(4, 2);
        cout << subtitle;
    }
    setColor(CLR_HEADER);
    gotoxy(2, 3);
    cout << "==================================================================";
    resetColor();
}

void ConsoleUI::drawDivider(int y, int width) const {
    gotoxy(2, y);
    setColor(CLR_MUTED);
    for (int i = 0; i < width; ++i) {
        cout << '-';
    }
    resetColor();
}

void ConsoleUI::showMessage(int y, const char* msg, int isError) const {
    gotoxy(2, y);
    cout << "                                                                  ";
    gotoxy(2, y);
    setColor(isError != 0 ? CLR_ERROR : CLR_SUCCESS);
    cout << (msg != nullptr ? msg : "");
    resetColor();
}

void ConsoleUI::waitForKey(const char* prompt) const {
    setCursorVisible(0);
    cout << endl;
    setColor(CLR_MUTED);
    cout << "  " << (prompt != nullptr ? prompt : "Press any key to continue...");
    resetColor();
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        _getch();
    }
    setCursorVisible(1);
}

void ConsoleUI::waitForEsc(const char* prompt) const {
    setCursorVisible(0);
    cout << endl;
    setColor(CLR_MUTED);
    cout << "  " << (prompt != nullptr ? prompt : "Press ESC to return...");
    resetColor();
    while (1) {
        int ch = _getch();
        if (ch == 27) break;
        if (ch == 0 || ch == 224) {
            _getch();
        }
    }
    setCursorVisible(1);
}

int ConsoleUI::showMenu(const char* title, const char* subtitle,
                        const char* items[], int count) const {
    if (count <= 0 || items == nullptr) return -1;

    setCursorVisible(0);
    drawBanner(title, subtitle);

    int startY = 5;
    int selected = 0;
    for (int i = 0; i < count; ++i) {
        drawMenuRow(*this, startY + i, i, items[i], (i == selected) ? 1 : 0);
    }

    drawDivider(startY + count + 1);
    gotoxy(2, startY + count + 2);
    setColor(CLR_MUTED);
    cout << "[Up/Down] Move   [1-" << (count <= 9 ? count : 9)
         << "] Quick Pick   [Enter] Select   [ESC] Back/Exit";
    resetColor();

    while (1) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            int ext = _getch();
            int prev = selected;
            if (ext == 72) {
                selected = (selected - 1 + count) % count;
            } else if (ext == 80) {
                selected = (selected + 1) % count;
            } else if (ext == 71) {
                selected = 0;
            } else if (ext == 79) {
                selected = count - 1;
            }
            if (prev != selected) {
                drawMenuRow(*this, startY + prev, prev, items[prev], 0);
                drawMenuRow(*this, startY + selected, selected, items[selected], 1);
            }
        } else if (ch == 13) {
            setCursorVisible(1);
            return selected;
        } else if (ch == 27) {
            setCursorVisible(1);
            return -1;
        } else if (ch >= '1' && ch <= '9') {
            int idx = ch - '1';
            if (idx < count) {
                setCursorVisible(1);
                return idx;
            }
        }
    }
}

int ConsoleUI::readLine(int x, int y, int maxLen, char* outBuf, int bufSize,
                        const char* initialValue, int numericOnly, int statusY) const {
    if (maxLen <= 0 || outBuf == nullptr || bufSize <= 1) return 0;

    char* line = new char[maxLen];
    for (int i = 0; i < maxLen; ++i) {
        line[i] = ' ';
    }

    int cursorOffset = 0;
    if (initialValue != nullptr) {
        int initLen = static_cast<int>(strlen(initialValue));
        int copyCount = (initLen < maxLen) ? initLen : maxLen;
        for (int i = 0; i < copyCount; ++i) {
            line[i] = initialValue[i];
        }
        cursorOffset = (copyCount < maxLen) ? copyCount : (maxLen - 1);
    }

    int insertMode = 0;
    setCursorVisible(1);
    drawEditorModeStatus(*this, statusY, insertMode);
    redrawEditorField(*this, x, y, line, maxLen);
    gotoxy(x + cursorOffset, y);

    while (1) {
        int ch = _getch();

        if (ch == 0 || ch == 224) {
            int ext = _getch();

            if (ext == 77) {
                if (cursorOffset < maxLen - 1) {
                    ++cursorOffset;
                    gotoxy(x + cursorOffset, y);
                }
            } else if (ext == 75) {
                if (cursorOffset > 0) {
                    --cursorOffset;
                    gotoxy(x + cursorOffset, y);
                }
            } else if (ext == 71) {
                cursorOffset = 0;
                gotoxy(x + cursorOffset, y);
            } else if (ext == 79) {
                int last = maxLen - 1;
                while (last >= 0 && line[last] == ' ') {
                    --last;
                }
                cursorOffset = (last + 1 < maxLen) ? (last + 1) : (maxLen - 1);
                gotoxy(x + cursorOffset, y);
            } else if (ext == 82) {
                insertMode = (insertMode == 0) ? 1 : 0;
                drawEditorModeStatus(*this, statusY, insertMode);
                gotoxy(x + cursorOffset, y);
            } else if (ext == 83) {
                if (insertMode != 0) {
                    for (int i = cursorOffset; i < maxLen - 1; ++i) {
                        line[i] = line[i + 1];
                    }
                    line[maxLen - 1] = ' ';
                } else {
                    line[cursorOffset] = ' ';
                }
                redrawEditorField(*this, x, y, line, maxLen);
                gotoxy(x + cursorOffset, y);
            }
        } else if (ch == 27) {
            delete[] line;
            resetColor();
            return 0;
        } else if (ch == 13) {
            int last = maxLen - 1;
            while (last >= 0 && line[last] == ' ') {
                --last;
            }
            int len = last + 1;
            if (len >= bufSize) {
                len = bufSize - 1;
            }
            for (int i = 0; i < len; ++i) {
                outBuf[i] = line[i];
            }
            outBuf[len] = '\0';
            delete[] line;
            resetColor();
            return 1;
        } else if (ch == 8) {
            if (cursorOffset > 0) {
                --cursorOffset;
                if (insertMode != 0) {
                    for (int i = cursorOffset; i < maxLen - 1; ++i) {
                        line[i] = line[i + 1];
                    }
                    line[maxLen - 1] = ' ';
                } else {
                    line[cursorOffset] = ' ';
                }
                redrawEditorField(*this, x, y, line, maxLen);
                gotoxy(x + cursorOffset, y);
            }
        } else if (isprint(static_cast<unsigned char>(ch))) {
            if (numericOnly != 0) {
                int validChar = isdigit(static_cast<unsigned char>(ch)) || ch == '.' || ch == '-';
                if (!validChar) continue;
            }
            if (insertMode != 0) {
                for (int i = maxLen - 1; i > cursorOffset; --i) {
                    line[i] = line[i - 1];
                }
            }
            line[cursorOffset] = static_cast<char>(ch);
            redrawEditorField(*this, x, y, line, maxLen);
            if (cursorOffset < maxLen - 1) {
                ++cursorOffset;
            }
            gotoxy(x + cursorOffset, y);
        }
    }
}

int ConsoleUI::readDouble(int x, int y, int maxLen, double* outValue,
                          int hasDefault, double defaultVal, int statusY) const {
    if (outValue == nullptr) return 0;

    char initBuf[40];
    const char* initPtr = nullptr;
    if (hasDefault != 0) {
        snprintf(initBuf, sizeof(initBuf), "%.6g", defaultVal);
        initPtr = initBuf;
    }

    char buf[40];
    if (readLine(x, y, maxLen, buf, static_cast<int>(sizeof(buf)), initPtr, 1, statusY) == 0) {
        return 0;
    }
    if (buf[0] == '\0') {
        return 0;
    }

    char* endPtr = nullptr;
    double parsed = strtod(buf, &endPtr);
    if (endPtr == buf || *endPtr != '\0') {
        return 0;
    }

    *outValue = parsed;
    return 1;
}
