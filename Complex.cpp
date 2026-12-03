#include <iostream>
#include <cmath>
#include <cstdio>
#include "Complex.h"

using namespace std;

// --- Constructors ---

Complex::Complex(double real, double imag) {
    this->real = real;
    this->imag = imag;
}

// --- Getters & Setters ---

double Complex::getReal() const {
    return this->real;
}

double Complex::getImag() const {
    return this->imag;
}

void Complex::setReal(double r) {
    this->real = r;
}

void Complex::setImag(double i) {
    this->imag = i;
}

void Complex::set(double r, double i) {
    this->real = r;
    this->imag = i;
}

// --- Arithmetic & Comparison Operators ---

Complex Complex::operator+(const Complex& other) const {
    return Complex(this->real + other.real, this->imag + other.imag);
}

Complex Complex::operator-(const Complex& other) const {
    return Complex(this->real - other.real, this->imag - other.imag);
}

// (a + bi)(c + di) = (ac - bd) + (ad + bc)i
Complex Complex::operator*(const Complex& other) const {
    double r = (this->real * other.real) - (this->imag * other.imag);
    double i = (this->real * other.imag) + (this->imag * other.real);
    return Complex(r, i);
}

Complex Complex::divide(const Complex& other, int* ok) const {
    double denom = (other.real * other.real) + (other.imag * other.imag);
    if (denom == 0.0) {
        if (ok != nullptr) *ok = 0;
        return Complex(0.0, 0.0);
    }
    if (ok != nullptr) *ok = 1;
    double r = ((this->real * other.real) + (this->imag * other.imag)) / denom;
    double i = ((this->imag * other.real) - (this->real * other.imag)) / denom;
    return Complex(r, i);
}

Complex Complex::operator/(const Complex& other) const {
    int ok = 0;
    return divide(other, &ok);
}

int Complex::operator==(const Complex& other) const {
    const double eps = 1e-9;
    return (fabs(this->real - other.real) < eps &&
            fabs(this->imag - other.imag) < eps) ? 1 : 0;
}

int Complex::operator!=(const Complex& other) const {
    return (*this == other) ? 0 : 1;
}

// --- Complex Operations & Formatting ---

Complex Complex::conjugate() const {
    return Complex(this->real, -this->imag);
}

double Complex::magnitude() const {
    return sqrt((this->real * this->real) + (this->imag * this->imag));
}

void Complex::format(char* outBuf, int bufSize) const {
    if (outBuf == nullptr || bufSize <= 1) return;

    const double eps = 1e-9;
    double r = (fabs(this->real) < eps) ? 0.0 : this->real;
    double im = (fabs(this->imag) < eps) ? 0.0 : this->imag;

    if (im == 0.0) {
        snprintf(outBuf, bufSize, "%.6g", r);
    } else if (r == 0.0) {
        snprintf(outBuf, bufSize, "%.6gi", im);
    } else if (im > 0.0) {
        snprintf(outBuf, bufSize, "%.6g + %.6gi", r, im);
    } else {
        snprintf(outBuf, bufSize, "%.6g - %.6gi", r, -im);
    }
}

void Complex::print() const {
    char buf[64];
    format(buf, static_cast<int>(sizeof(buf)));
    cout << buf;
}
