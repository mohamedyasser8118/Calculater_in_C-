# Interactive OOP Calculator — C++

An interactive Windows terminal **Scientific & Complex Number Calculator** built with C++ Object-Oriented Programming (Abstraction, Inheritance, Polymorphism, Operator Overloading, and Rule of Three).  
Designed with strict low-level C++ discipline: C-strings (`char*` / `const char*`) and `int` (`1` / `0`) only — **no `std::string` and no `bool`**.

---

## Progress & Stages

| Stage | GitHub Snapshot | Focus |
|---|---|---|
| **Stage 1** | [View `stage-1`](https://github.com/mohamedyasser8118/Calculater_in_C-/tree/stage-1) | Separate standalone operation files (`Add_OP`, `Abstract_op`, `Multiply_OP`, `Divaid_OP`) |
| **Stage 2** | [View `stage-2`](https://github.com/mohamedyasser8118/Calculater_in_C-/tree/stage-2) | Full Interactive OOP Calculator (`Operation`, `Calculator`, `ConsoleUI`, `Ans`, Memory & History) |
| **Stage 3** | [View `stage-3`](https://github.com/mohamedyasser8118/Calculater_in_C-/tree/stage-3) | Complex / Imaginary Numbers (`a + bi`), `.vscode` cleanup, and expanded test suite |

---

## Architecture & Project Structure

| File | Role | Key OOP Concepts |
|---|---|---|
| `Operation.h` / `Operation.cpp` | Abstract `Operation` base + `AddOp`, `SubtractOp`, `MultiplyOp`, `DivideOp`, `ModuloOp`, `PowerOp`, `SqrtOp` | Abstraction, Inheritance, Polymorphism (`execute`, `isUnary`) |
| `Complex.h` / `Complex.cpp` | `Complex` class for imaginary numbers (`a + bi`) | Encapsulation, Operator Overloading (`+`, `-`, `*`, `/`, `==`, `!=`), `conjugate()`, `magnitude()` |
| `Calculator.h` / `Calculator.cpp` | Stateful engine tracking real `Ans`, complex `zAns`, `Memory`, and dynamic `char**` history | Rule of Three (copy ctor, `operator=`, `~Calculator()`), Polymorphic Dispatch |
| `ConsoleUI.h` / `ConsoleUI.cpp` | Interactive Windows console renderer (`showMenu`, `readLine`, `readDouble`, colors, cursor control) | Separation of Concerns (UI decoupled from math logic) |
| `main.cpp` | Interactive terminal dashboard + `<cassert>` unit test suite (`--test`) | End-to-end integration & verification |
| `.gitignore` | Excludes compiled binaries (`*.exe`, `*.o`, `*.out`) and editor folders (`.vscode/`) | Clean repository hygiene |

---

## Features & Controls

### 1. Real Number Operations
- **Binary:** Addition (`+`), Subtraction (`-`), Multiplication (`*`), Division (`/`, protected against zero), Modulo (`%`, protected against zero), Power (`^`, domain-checked).
- **Unary:** Square Root (`sqrt`, protected against negative inputs).
- **`Ans` Chaining:** Pre-fills the previous real result (`Ans`) as the first operand—press `Enter` to chain immediately or edit it.

### 2. Complex / Imaginary Numbers (`a + bi`)
- **Arithmetic:** `(a + bi) + (c + di)`, `-`, `*`, and `/` (protected against division by `0 + 0i`).
- **Properties:** Complex Conjugate (`a - bi`) and Magnitude (`sqrt(a^2 + b^2)`).
- **`zAns` Chaining & Formatting:** Pre-fills `zAns` and formats results cleanly (`3 + 4i`, `1 - 2i`, `-5i`).

### 3. Memory, History & Navigation
- **Memory:** `M+` (add `Ans`), `M-` (subtract `Ans`), `MC` (clear), live `Mem` status in the header.
- **History:** Dynamic log recording both real and complex expressions.
- **Keyboard Controls:** `Up`/`Down`/`Home`/`End` to move, `1`–`9` for quick menu pick, `Insert` to toggle Insert/Overwrite while typing numbers, `Enter` to confirm, `ESC` to cancel/go back.

---

## How to Build & Run

Compile all `.cpp` files together using `g++`:

```powershell
g++ -Wall -Wextra main.cpp Operation.cpp Calculator.cpp Complex.cpp ConsoleUI.cpp -o main.exe
.\main.exe
```

To run the automated `<cassert>` unit tests directly without launching the interactive menu:

```powershell
.\main.exe --test
```
