#include <iostream>
#include <cstring>
#include <cassert>
#include <cmath>
#include <cstdio>
#include "Operation.h"
#include "Complex.h"
#include "Calculator.h"
#include "ConsoleUI.h"

using namespace std;

/**
 * @brief Automated <cassert> unit tests for Operation, Complex, and Calculator.
 */
static int run_all_tests() {
    cout << "=== 1. Polymorphic Operations Tests ===" << endl;
    AddOp addOp;
    SubtractOp subOp;
    MultiplyOp mulOp;
    DivideOp divOp;
    ModuloOp modOp;
    PowerOp powOp;
    SqrtOp sqrtOp;

    Operation* ops[] = { &addOp, &subOp, &mulOp, &divOp, &modOp, &powOp, &sqrtOp };
    assert(strcmp(ops[0]->getSymbol(), "+") == 0);
    assert(strcmp(ops[3]->getSymbol(), "/") == 0);
    assert(ops[6]->isUnary() == 1);
    assert(ops[0]->isUnary() == 0);

    int ok = 0;
    assert(fabs(ops[0]->execute(10.0, 5.0, &ok) - 15.0) < 1e-6 && ok == 1);
    assert(fabs(ops[1]->execute(10.0, 5.0, &ok) - 5.0) < 1e-6 && ok == 1);
    assert(fabs(ops[2]->execute(10.0, 5.0, &ok) - 50.0) < 1e-6 && ok == 1);
    assert(fabs(ops[3]->execute(10.0, 4.0, &ok) - 2.5) < 1e-6 && ok == 1);
    assert(fabs(ops[4]->execute(10.0, 3.0, &ok) - 1.0) < 1e-6 && ok == 1);
    assert(fabs(ops[5]->execute(2.0, 8.0, &ok) - 256.0) < 1e-6 && ok == 1);
    assert(fabs(ops[6]->execute(81.0, 0.0, &ok) - 9.0) < 1e-6 && ok == 1);

    // Error / domain checks
    divOp.execute(10.0, 0.0, &ok);
    assert(ok == 0);
    modOp.execute(10.0, 0.0, &ok);
    assert(ok == 0);
    sqrtOp.execute(-4.0, 0.0, &ok);
    assert(ok == 0);
    powOp.execute(0.0, -1.0, &ok);
    assert(ok == 0);
    cout << "All Operation subclasses & error guards passed." << endl;

    cout << "\n=== 2. Calculator State, Memory, History & Rule of Three ===" << endl;
    Calculator calc;
    double res = 0.0;

    assert(calc.hasAnswer() == 0);
    assert(calc.performBinary(addOp, 12.0, 8.0, &res) == 1);
    assert(fabs(res - 20.0) < 1e-6);
    assert(calc.hasAnswer() == 1);
    assert(fabs(calc.getAns() - 20.0) < 1e-6);

    assert(calc.performBinary(mulOp, calc.getAns(), 3.0, &res) == 1);
    assert(fabs(res - 60.0) < 1e-6);

    int countBefore = calc.getHistoryCount();
    assert(calc.performBinary(divOp, 60.0, 0.0, &res) == 0);
    assert(fabs(calc.getAns() - 60.0) < 1e-6);
    assert(calc.getHistoryCount() == countBefore);

    calc.memoryAdd(15.0);
    calc.memoryAdd(10.0);
    assert(fabs(calc.memoryRecall() - 25.0) < 1e-6);
    calc.memorySub(5.0);
    assert(fabs(calc.memoryRecall() - 20.0) < 1e-6);
    calc.memoryClear();
    assert(fabs(calc.memoryRecall() - 0.0) < 1e-6);

    for (int i = 0; i < 10; ++i) {
        assert(calc.performBinary(addOp, static_cast<double>(i), 1.0, &res) == 1);
    }
    assert(calc.getHistoryCount() == 12);
    assert(strcmp(calc.getHistoryEntry(99), "") == 0);

    Calculator copyCalc(calc);
    Calculator assignCalc;
    assignCalc = calc;
    assignCalc = assignCalc;
    copyCalc.clearAll();
    assert(copyCalc.getHistoryCount() == 0);
    assert(calc.getHistoryCount() == 12);
    assert(assignCalc.getHistoryCount() == 12);
    cout << "Calculator Ans, Memory, History & Rule of Three passed." << endl;

    cout << "\n=== 3. Complex / Imaginary Numbers Tests ===" << endl;
    Complex z1(3.0, 4.0);
    Complex z2(1.0, -2.0);
    Complex zZero(0.0, 0.0);

    assert((z1 + z2) == Complex(4.0, 2.0));
    assert((z1 - z2) == Complex(2.0, 6.0));
    assert((z1 * z2) == Complex(11.0, -2.0));

    Complex zDiv = z1.divide(z2, &ok);
    assert(ok == 1);
    assert(zDiv == Complex(-1.0, 2.0));
    z1.divide(zZero, &ok);
    assert(ok == 0);

    assert(z1.conjugate() == Complex(3.0, -4.0));
    assert(fabs(z1.magnitude() - 5.0) < 1e-6);
    assert((z1 != z2) == 1);

    char fmtBuf[48];
    z1.format(fmtBuf, static_cast<int>(sizeof(fmtBuf)));
    assert(strcmp(fmtBuf, "3 + 4i") == 0);
    z2.format(fmtBuf, static_cast<int>(sizeof(fmtBuf)));
    assert(strcmp(fmtBuf, "1 - 2i") == 0);
    Complex(0.0, -5.0).format(fmtBuf, static_cast<int>(sizeof(fmtBuf)));
    assert(strcmp(fmtBuf, "-5i") == 0);

    Complex cOut;
    assert(calc.hasComplexAnswer() == 0);
    assert(calc.performComplexOp('*', z1, z2, &cOut) == 1);
    assert(cOut == Complex(11.0, -2.0));
    assert(calc.hasComplexAnswer() == 1);
    assert(calc.getComplexAns() == Complex(11.0, -2.0));
    assert(calc.performComplexOp('/', z1, zZero, &cOut) == 0);
    calc.performComplexConjugate(z1, &cOut);
    assert(cOut == Complex(3.0, -4.0));

    Calculator cCopy(calc);
    assert(cCopy.getComplexAns() == Complex(3.0, -4.0));
    cout << "Complex arithmetic, conjugate, magnitude & formatting passed." << endl;

    cout << "\nAll Calculator & Complex tests passed!" << endl;
    return 0;
}

// --- Interactive Screens ---

static void runOperationScreen(Calculator& calc, const ConsoleUI& ui, const Operation& op) {
    char subtitle[96];
    snprintf(subtitle, sizeof(subtitle), "Ans: %.6g | Memory: %.6g",
             calc.getAns(), calc.memoryRecall());
    ui.drawBanner(op.getName(), subtitle);

    double a = 0.0;
    double b = 0.0;
    double result = 0.0;

    if (op.isUnary() != 0) {
        ui.gotoxy(4, 5);
        cout << "Enter Number (" << op.getSymbol() << ") :";
        if (ui.readDouble(26, 5, 18, &a, calc.hasAnswer(), calc.getAns(), 8) == 0) {
            ui.showMessage(10, "Cancelled or invalid number.", 1);
            ui.waitForKey();
            return;
        }
        if (calc.performUnary(op, a, &result) != 0) {
            char msg[96];
            snprintf(msg, sizeof(msg), "Result: %s(%.6g) = %.6g", op.getSymbol(), a, result);
            ui.showMessage(10, msg, 0);
        } else {
            ui.showMessage(10, "Math Error: invalid input for this operation!", 1);
        }
    } else {
        ui.gotoxy(4, 5);
        cout << "First Number      :";
        ui.gotoxy(4, 6);
        cout << "Second Number (" << op.getSymbol() << ") :";

        if (ui.readDouble(26, 5, 18, &a, calc.hasAnswer(), calc.getAns(), 9) == 0) {
            ui.showMessage(11, "Cancelled or invalid number.", 1);
            ui.waitForKey();
            return;
        }
        if (ui.readDouble(26, 6, 18, &b, 0, 0.0, 9) == 0) {
            ui.showMessage(11, "Cancelled or invalid number.", 1);
            ui.waitForKey();
            return;
        }
        if (calc.performBinary(op, a, b, &result) != 0) {
            char msg[96];
            snprintf(msg, sizeof(msg), "Result: %.6g %s %.6g = %.6g", a, op.getSymbol(), b, result);
            ui.showMessage(11, msg, 0);
        } else {
            ui.showMessage(11, "Math Error: cannot divide/modulo by zero or invalid domain!", 1);
        }
    }
    ui.waitForKey();
}

static int readComplexInputs(const ConsoleUI& ui, int startY, const char* label,
                             Complex* outZ, int hasDefault, const Complex& defZ, int statusY) {
    double r = 0.0;
    double im = 0.0;
    ui.gotoxy(4, startY);     cout << label << " Real (a) :";
    ui.gotoxy(4, startY + 1); cout << label << " Imag (b) :";

    if (ui.readDouble(28, startY, 16, &r, hasDefault, defZ.getReal(), statusY) == 0) return 0;
    if (ui.readDouble(28, startY + 1, 16, &im, hasDefault, defZ.getImag(), statusY) == 0) return 0;
    outZ->set(r, im);
    return 1;
}

static void screenComplexCalculator(Calculator& calc, const ConsoleUI& ui) {
    const char* items[] = {
        "Add Complex        (z1 + z2)",
        "Subtract Complex   (z1 - z2)",
        "Multiply Complex   (z1 * z2)",
        "Divide Complex     (z1 / z2)",
        "Conjugate          (conj(z))",
        "Magnitude          (|z|)",
        "Back to Main Menu"
    };

    while (1) {
        char cAnsBuf[48];
        if (calc.hasComplexAnswer() != 0) {
            calc.getComplexAns().format(cAnsBuf, static_cast<int>(sizeof(cAnsBuf)));
        } else {
            strcpy(cAnsBuf, "(none)");
        }
        char sub[96];
        snprintf(sub, sizeof(sub), "Complex Ans: %s | History: %d", cAnsBuf, calc.getHistoryCount());

        int ch = ui.showMenu("COMPLEX / IMAGINARY CALCULATOR (a + bi)", sub, items, 7);
        if (ch < 0 || ch == 6) break;

        ui.drawBanner(items[ch], sub);
        Complex z1, z2, res;

        if (ch <= 3) {
            const char symbols[] = { '+', '-', '*', '/' };
            if (readComplexInputs(ui, 5, "z1", &z1, calc.hasComplexAnswer(), calc.getComplexAns(), 10) == 0 ||
                readComplexInputs(ui, 7, "z2", &z2, 0, Complex(0.0, 0.0), 10) == 0) {
                ui.showMessage(12, "Cancelled or invalid number.", 1);
                ui.waitForKey();
                continue;
            }
            if (calc.performComplexOp(symbols[ch], z1, z2, &res) != 0) {
                char bufA[40], bufB[40], bufR[40], msg[160];
                z1.format(bufA, sizeof(bufA));
                z2.format(bufB, sizeof(bufB));
                res.format(bufR, sizeof(bufR));
                snprintf(msg, sizeof(msg), "Result: (%s) %c (%s) = %s", bufA, symbols[ch], bufB, bufR);
                ui.showMessage(12, msg, 0);
            } else {
                ui.showMessage(12, "Math Error: cannot divide by (0 + 0i)!", 1);
            }
        } else if (ch == 4) {
            if (readComplexInputs(ui, 5, "z ", &z1, calc.hasComplexAnswer(), calc.getComplexAns(), 8) == 0) {
                ui.showMessage(10, "Cancelled or invalid number.", 1);
                ui.waitForKey();
                continue;
            }
            calc.performComplexConjugate(z1, &res);
            char bufR[48], msg[96];
            res.format(bufR, sizeof(bufR));
            snprintf(msg, sizeof(msg), "Conjugate: %s", bufR);
            ui.showMessage(10, msg, 0);
        } else if (ch == 5) {
            if (readComplexInputs(ui, 5, "z ", &z1, calc.hasComplexAnswer(), calc.getComplexAns(), 8) == 0) {
                ui.showMessage(10, "Cancelled or invalid number.", 1);
                ui.waitForKey();
                continue;
            }
            char bufA[48], msg[112];
            z1.format(bufA, sizeof(bufA));
            snprintf(msg, sizeof(msg), "|%s| = %.6g", bufA, z1.magnitude());
            ui.showMessage(10, msg, 0);
        }
        ui.waitForKey();
    }
}

static void screenMemoryAndHistory(Calculator& calc, const ConsoleUI& ui) {
    const char* items[] = {
        "M+  (Add Ans to Memory)",
        "M-  (Subtract Ans from Memory)",
        "MC  (Clear Memory)",
        "View Calculation History",
        "Clear History & Ans",
        "Run Automated Unit Tests"
    };

    while (1) {
        char sub[96];
        snprintf(sub, sizeof(sub), "Ans: %.6g | Memory: %.6g | History Entries: %d",
                 calc.getAns(), calc.memoryRecall(), calc.getHistoryCount());
        int ch = ui.showMenu("MEMORY, HISTORY & TESTS", sub, items, 6);
        if (ch < 0) break;

        if (ch == 0) {
            calc.memoryAdd(calc.getAns());
            ui.drawBanner("MEMORY (M+)", sub);
            ui.showMessage(6, "Added Ans to Memory.", 0);
            ui.waitForKey();
        } else if (ch == 1) {
            calc.memorySub(calc.getAns());
            ui.drawBanner("MEMORY (M-)", sub);
            ui.showMessage(6, "Subtracted Ans from Memory.", 0);
            ui.waitForKey();
        } else if (ch == 2) {
            calc.memoryClear();
            ui.drawBanner("MEMORY (MC)", sub);
            ui.showMessage(6, "Memory cleared to 0.", 0);
            ui.waitForKey();
        } else if (ch == 3) {
            ui.drawBanner("CALCULATION HISTORY", sub);
            int n = calc.getHistoryCount();
            if (n == 0) {
                ui.showMessage(6, "No calculations recorded yet.", 1);
            } else {
                int start = (n > 15) ? (n - 15) : 0;
                for (int i = start; i < n; ++i) {
                    ui.gotoxy(4, 5 + (i - start));
                    cout << (i + 1) << ". " << calc.getHistoryEntry(i);
                }
            }
            ui.waitForEsc();
        } else if (ch == 4) {
            calc.clearAll();
            ui.drawBanner("RESET CALCULATOR", sub);
            ui.showMessage(6, "Ans, Complex Ans, Memory, and History cleared.", 0);
            ui.waitForKey();
        } else if (ch == 5) {
            ui.drawBanner("AUTOMATED UNIT TESTS", "Verifying Operation, Complex & Calculator");
            ui.gotoxy(0, 5);
            run_all_tests();
            ui.waitForEsc();
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        return run_all_tests();
    }

    ConsoleUI ui;
    Calculator calc;

    AddOp addOp;
    SubtractOp subOp;
    MultiplyOp mulOp;
    DivideOp divOp;
    ModuloOp modOp;
    PowerOp powOp;
    SqrtOp sqrtOp;

    const char* menuItems[] = {
        "Add            (+)",
        "Subtract       (-)",
        "Multiply       (*)",
        "Divide         (/)",
        "Modulo         (%)",
        "Power          (^)",
        "Square Root    (sqrt)",
        "Complex / Imaginary (a + bi)",
        "Memory, History & Tests",
        "Exit"
    };

    while (1) {
        char cAnsBuf[40];
        if (calc.hasComplexAnswer() != 0) {
            calc.getComplexAns().format(cAnsBuf, static_cast<int>(sizeof(cAnsBuf)));
        } else {
            strcpy(cAnsBuf, "none");
        }

        char subtitle[96];
        if (calc.hasAnswer() != 0) {
            snprintf(subtitle, sizeof(subtitle), "Ans: %.6g | zAns: %s | Mem: %.6g | Hist: %d",
                     calc.getAns(), cAnsBuf, calc.memoryRecall(), calc.getHistoryCount());
        } else {
            snprintf(subtitle, sizeof(subtitle), "Ans: none | zAns: %s | Mem: %.6g | Hist: %d",
                     cAnsBuf, calc.memoryRecall(), calc.getHistoryCount());
        }

        int choice = ui.showMenu("INTERACTIVE OOP CALCULATOR", subtitle, menuItems, 10);
        if (choice == -1 || choice == 9) {
            ui.drawBanner("GOODBYE", "Thanks for using Interactive OOP Calculator");
            ui.showMessage(5, "Exiting Calculator.", 0);
            ui.gotoxy(0, 8);
            break;
        }

        switch (choice) {
            case 0: runOperationScreen(calc, ui, addOp); break;
            case 1: runOperationScreen(calc, ui, subOp); break;
            case 2: runOperationScreen(calc, ui, mulOp); break;
            case 3: runOperationScreen(calc, ui, divOp); break;
            case 4: runOperationScreen(calc, ui, modOp); break;
            case 5: runOperationScreen(calc, ui, powOp); break;
            case 6: runOperationScreen(calc, ui, sqrtOp); break;
            case 7: screenComplexCalculator(calc, ui); break;
            case 8: screenMemoryAndHistory(calc, ui); break;
            default: break;
        }
    }

    return 0;
}
