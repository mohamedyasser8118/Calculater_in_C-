#ifndef OPERATION_H
#define OPERATION_H

/**
 * @brief Abstract base class for all calculator operations (Abstraction & Polymorphism).
 *
 * Derived classes implement `execute`, `getName`, and `getSymbol`.
 * Uses `int` (`1`/`0`) for status flags — no `std::string` or `bool`.
 */
class Operation {
public:
    virtual ~Operation();

    // Executes the operation; sets *ok = 1 on success or *ok = 0 on math/domain error.
    virtual double execute(double a, double b, int* ok) const = 0;
    virtual const char* getName() const = 0;
    virtual const char* getSymbol() const = 0;

    // Returns 1 if operation takes a single operand (e.g. sqrt), 0 for binary operations.
    virtual int isUnary() const;
};

class AddOp : public Operation {
public:
    double execute(double a, double b, int* ok) const override;
    const char* getName() const override;
    const char* getSymbol() const override;
};

class SubtractOp : public Operation {
public:
    double execute(double a, double b, int* ok) const override;
    const char* getName() const override;
    const char* getSymbol() const override;
};

class MultiplyOp : public Operation {
public:
    double execute(double a, double b, int* ok) const override;
    const char* getName() const override;
    const char* getSymbol() const override;
};

class DivideOp : public Operation {
public:
    double execute(double a, double b, int* ok) const override;
    const char* getName() const override;
    const char* getSymbol() const override;
};

class ModuloOp : public Operation {
public:
    double execute(double a, double b, int* ok) const override;
    const char* getName() const override;
    const char* getSymbol() const override;
};

class PowerOp : public Operation {
public:
    double execute(double a, double b, int* ok) const override;
    const char* getName() const override;
    const char* getSymbol() const override;
};

class SqrtOp : public Operation {
public:
    double execute(double a, double b, int* ok) const override;
    const char* getName() const override;
    const char* getSymbol() const override;
    int isUnary() const override;
};

#endif
