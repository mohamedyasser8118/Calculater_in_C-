#ifndef COMPLEX_H
#define COMPLEX_H

/**
 * @brief Represents a complex (imaginary) number of the form (a + bi).
 *
 * Supports arithmetic operator overloading (+, -, *, /), equality (==, !=),
 * conjugate, magnitude, and formatted C-string output.
 * Uses only C-strings and `int` flags (`1`/`0`) — no `std::string` or `bool`.
 */
class Complex {
private:
    double real;
    double imag;

public:
    // --- Constructors ---
    Complex(double real = 0.0, double imag = 0.0);

    // --- Getters & Setters ---
    double getReal() const;
    double getImag() const;
    void setReal(double r);
    void setImag(double i);
    void set(double r, double i);

    // --- Arithmetic & Comparison Operators ---
    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;
    Complex divide(const Complex& other, int* ok) const;

    int operator==(const Complex& other) const;
    int operator!=(const Complex& other) const;

    // --- Complex Operations & Formatting ---
    Complex conjugate() const;
    double magnitude() const;
    void format(char* outBuf, int bufSize) const;
    void print() const;
};

#endif
