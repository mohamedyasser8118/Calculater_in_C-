#ifndef CALCULATOR_H
#define CALCULATOR_H

#include "Operation.h"

/**
 * @brief Stateful Calculator managing `Ans`, `Memory` (M+/M-/MR/MC), and dynamic history.
 *
 * Implements the Rule of Three for its dynamic history array (`char** history`).
 * Uses only C-strings and `int` flags (`1`/`0`) — no `std::string` or `bool`.
 */
class Calculator {
private:
    double ans;
    int hasAns;
    double memory;
    char** history;
    int historyCount;
    int historyCapacity;

    void resizeHistory(int newCap);
    void appendHistory(const char* entry);

public:
    // --- Constructors & Destructor (Rule of Three) ---
    Calculator();
    Calculator(const Calculator& other);
    Calculator& operator=(const Calculator& other);
    ~Calculator();

    // --- Calculation Execution (polymorphic Operation dispatch) ---
    int performBinary(const Operation& op, double a, double b, double* outResult);
    int performUnary(const Operation& op, double a, double* outResult);

    // --- Ans & Memory Operations ---
    double getAns() const;
    int hasAnswer() const;
    void clearAns();

    double memoryRecall() const;
    void memoryAdd(double val);
    void memorySub(double val);
    void memoryClear();

    // --- History Management ---
    int getHistoryCount() const;
    const char* getHistoryEntry(int index) const;
    void clearHistory();
    void clearAll();
};

#endif
