#include <cmath>
#include "Operation.h"

Operation::~Operation() {
}

int Operation::isUnary() const {
    return 0;
}

// --- AddOp ---
double AddOp::execute(double a, double b, int* ok) const {
    if (ok != nullptr) *ok = 1;
    return a + b;
}
const char* AddOp::getName() const { return "Addition"; }
const char* AddOp::getSymbol() const { return "+"; }

// --- SubtractOp ---
double SubtractOp::execute(double a, double b, int* ok) const {
    if (ok != nullptr) *ok = 1;
    return a - b;
}
const char* SubtractOp::getName() const { return "Subtraction"; }
const char* SubtractOp::getSymbol() const { return "-"; }

// --- MultiplyOp ---
double MultiplyOp::execute(double a, double b, int* ok) const {
    if (ok != nullptr) *ok = 1;
    return a * b;
}
const char* MultiplyOp::getName() const { return "Multiplication"; }
const char* MultiplyOp::getSymbol() const { return "*"; }

// --- DivideOp ---
double DivideOp::execute(double a, double b, int* ok) const {
    if (b == 0.0) {
        if (ok != nullptr) *ok = 0;
        return 0.0;
    }
    if (ok != nullptr) *ok = 1;
    return a / b;
}
const char* DivideOp::getName() const { return "Division"; }
const char* DivideOp::getSymbol() const { return "/"; }

// --- ModuloOp ---
double ModuloOp::execute(double a, double b, int* ok) const {
    if (b == 0.0) {
        if (ok != nullptr) *ok = 0;
        return 0.0;
    }
    if (ok != nullptr) *ok = 1;
    return fmod(a, b);
}
const char* ModuloOp::getName() const { return "Modulo"; }
const char* ModuloOp::getSymbol() const { return "%"; }

// --- PowerOp ---
double PowerOp::execute(double a, double b, int* ok) const {
    double res = pow(a, b);
    if (std::isnan(res) || std::isinf(res)) {
        if (ok != nullptr) *ok = 0;
        return 0.0;
    }
    if (ok != nullptr) *ok = 1;
    return res;
}
const char* PowerOp::getName() const { return "Power"; }
const char* PowerOp::getSymbol() const { return "^"; }

// --- SqrtOp ---
double SqrtOp::execute(double a, double b, int* ok) const {
    (void)b; // Unary operation uses `a` only
    if (a < 0.0) {
        if (ok != nullptr) *ok = 0;
        return 0.0;
    }
    if (ok != nullptr) *ok = 1;
    return sqrt(a);
}
const char* SqrtOp::getName() const { return "Square Root"; }
const char* SqrtOp::getSymbol() const { return "sqrt"; }
int SqrtOp::isUnary() const { return 1; }
