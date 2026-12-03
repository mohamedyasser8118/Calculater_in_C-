#include <cstdio>
#include <cstring>
#include "Calculator.h"

// --- Internal helper ---

static char* dup_calc_cstr(const char* src) {
    if (src == nullptr) {
        char* empty = new char[1];
        empty[0] = '\0';
        return empty;
    }
    char* dst = new char[strlen(src) + 1];
    strcpy(dst, src);
    return dst;
}

// --- Private helpers ---

void Calculator::resizeHistory(int newCap) {
    if (newCap <= this->historyCapacity) return;

    char** next = new char*[newCap];
    for (int i = 0; i < this->historyCount; ++i) {
        next[i] = this->history[i];
    }
    delete[] this->history;
    this->history = next;
    this->historyCapacity = newCap;
}

void Calculator::appendHistory(const char* entry) {
    if (this->historyCount >= this->historyCapacity) {
        int nextCap = (this->historyCapacity > 0) ? (this->historyCapacity * 2) : 8;
        resizeHistory(nextCap);
    }
    this->history[this->historyCount] = dup_calc_cstr(entry);
    ++this->historyCount;
}

// --- Constructors & Destructor (Rule of Three) ---

Calculator::Calculator() {
    this->ans = 0.0;
    this->hasAns = 0;
    this->complexAns = Complex(0.0, 0.0);
    this->hasComplexAns = 0;
    this->memory = 0.0;
    this->historyCapacity = 8;
    this->historyCount = 0;
    this->history = new char*[this->historyCapacity];
}

Calculator::Calculator(const Calculator& other) {
    this->ans = other.ans;
    this->hasAns = other.hasAns;
    this->complexAns = other.complexAns;
    this->hasComplexAns = other.hasComplexAns;
    this->memory = other.memory;
    this->historyCount = other.historyCount;
    this->historyCapacity = (other.historyCapacity > 0) ? other.historyCapacity : 8;
    this->history = new char*[this->historyCapacity];
    for (int i = 0; i < this->historyCount; ++i) {
        this->history[i] = dup_calc_cstr(other.history[i]);
    }
}

Calculator& Calculator::operator=(const Calculator& other) {
    if (this == &other) return *this;

    int newCap = (other.historyCapacity > 0) ? other.historyCapacity : 8;
    char** newHist = new char*[newCap];
    for (int i = 0; i < other.historyCount; ++i) {
        newHist[i] = dup_calc_cstr(other.history[i]);
    }

    for (int i = 0; i < this->historyCount; ++i) {
        delete[] this->history[i];
    }
    delete[] this->history;

    this->ans = other.ans;
    this->hasAns = other.hasAns;
    this->complexAns = other.complexAns;
    this->hasComplexAns = other.hasComplexAns;
    this->memory = other.memory;
    this->history = newHist;
    this->historyCount = other.historyCount;
    this->historyCapacity = newCap;
    return *this;
}

Calculator::~Calculator() {
    for (int i = 0; i < this->historyCount; ++i) {
        delete[] this->history[i];
    }
    delete[] this->history;
    this->history = nullptr;
    this->historyCount = 0;
    this->historyCapacity = 0;
}

// --- Real Calculation Execution ---

int Calculator::performBinary(const Operation& op, double a, double b, double* outResult) {
    int ok = 0;
    double res = op.execute(a, b, &ok);
    if (ok == 0) return 0;

    this->ans = res;
    this->hasAns = 1;
    if (outResult != nullptr) *outResult = res;

    char logBuf[128];
    snprintf(logBuf, sizeof(logBuf), "%.6g %s %.6g = %.6g", a, op.getSymbol(), b, res);
    appendHistory(logBuf);
    return 1;
}

int Calculator::performUnary(const Operation& op, double a, double* outResult) {
    int ok = 0;
    double res = op.execute(a, 0.0, &ok);
    if (ok == 0) return 0;

    this->ans = res;
    this->hasAns = 1;
    if (outResult != nullptr) *outResult = res;

    char logBuf[128];
    snprintf(logBuf, sizeof(logBuf), "%s(%.6g) = %.6g", op.getSymbol(), a, res);
    appendHistory(logBuf);
    return 1;
}

// --- Complex / Imaginary Calculation Execution ---

int Calculator::performComplexOp(char opSymbol, const Complex& a, const Complex& b, Complex* outResult) {
    Complex res;
    int ok = 1;

    switch (opSymbol) {
        case '+': res = a + b; break;
        case '-': res = a - b; break;
        case '*': res = a * b; break;
        case '/': res = a.divide(b, &ok); break;
        default: return 0;
    }
    if (ok == 0) return 0;

    this->complexAns = res;
    this->hasComplexAns = 1;
    if (outResult != nullptr) *outResult = res;

    char bufA[48], bufB[48], bufR[48];
    a.format(bufA, static_cast<int>(sizeof(bufA)));
    b.format(bufB, static_cast<int>(sizeof(bufB)));
    res.format(bufR, static_cast<int>(sizeof(bufR)));

    char logBuf[192];
    snprintf(logBuf, sizeof(logBuf), "(%s) %c (%s) = %s", bufA, opSymbol, bufB, bufR);
    appendHistory(logBuf);
    return 1;
}

void Calculator::performComplexConjugate(const Complex& a, Complex* outResult) {
    Complex res = a.conjugate();
    this->complexAns = res;
    this->hasComplexAns = 1;
    if (outResult != nullptr) *outResult = res;

    char bufA[48], bufR[48];
    a.format(bufA, static_cast<int>(sizeof(bufA)));
    res.format(bufR, static_cast<int>(sizeof(bufR)));

    char logBuf[160];
    snprintf(logBuf, sizeof(logBuf), "conj(%s) = %s", bufA, bufR);
    appendHistory(logBuf);
}

// --- Ans & Memory Operations ---

double Calculator::getAns() const {
    return this->ans;
}

int Calculator::hasAnswer() const {
    return this->hasAns;
}

void Calculator::clearAns() {
    this->ans = 0.0;
    this->hasAns = 0;
}

Complex Calculator::getComplexAns() const {
    return this->complexAns;
}

int Calculator::hasComplexAnswer() const {
    return this->hasComplexAns;
}

void Calculator::clearComplexAns() {
    this->complexAns = Complex(0.0, 0.0);
    this->hasComplexAns = 0;
}

double Calculator::memoryRecall() const {
    return this->memory;
}

void Calculator::memoryAdd(double val) {
    this->memory += val;
}

void Calculator::memorySub(double val) {
    this->memory -= val;
}

void Calculator::memoryClear() {
    this->memory = 0.0;
}

// --- History Management ---

int Calculator::getHistoryCount() const {
    return this->historyCount;
}

const char* Calculator::getHistoryEntry(int index) const {
    if (this->history == nullptr || index < 0 || index >= this->historyCount) return "";
    return this->history[index];
}

void Calculator::clearHistory() {
    for (int i = 0; i < this->historyCount; ++i) {
        delete[] this->history[i];
        this->history[i] = nullptr;
    }
    this->historyCount = 0;
}

void Calculator::clearAll() {
    clearAns();
    clearComplexAns();
    memoryClear();
    clearHistory();
}
