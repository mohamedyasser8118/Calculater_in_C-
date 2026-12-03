# Interactive OOP Calculator — C++

An interactive Windows terminal **Calculator** built with C++ Object-Oriented Programming (Abstraction, Inheritance, Polymorphism, and Rule of Three), using strictly C-strings (`char*` / `const char*`) and `int` (`1` / `0`) with **no `std::string` and no `bool`**.

---

## Progress & Stages

| Stage | GitHub Snapshot | Focus |
|---|---|---|
| **Stage 1** | [View `stage-1`](https://github.com/mohamedyasser8118/Calculater_in_C-/tree/stage-1) | Separate standalone operation files (`Add_OP`, `Abstract_op`, `Multiply_OP`, `Divaid_OP`) |
| **Stage 2** | [View `stage-2`](https://github.com/mohamedyasser8118/Calculater_in_C-/tree/stage-2) | Full Interactive OOP Calculator (`Operation`, `Calculator`, `ConsoleUI`, `Ans`, Memory & History) |

---

## Project Structure

- `Operation.h` / `Operation.cpp` — Abstract `Operation` base class and derived operations (`AddOp`, `SubtractOp`, `MultiplyOp`, `DivideOp`, `ModuloOp`, `PowerOp`, `SqrtOp`)
- `Calculator.h` / `Calculator.cpp` — Stateful `Calculator` managing `Ans`, `Memory` (`M+` / `M-` / `MR` / `MC`), and dynamic calculation history (Rule of Three)
- `ConsoleUI.h` / `ConsoleUI.cpp` — Arrow-key menu and coordinate-based dynamic line/number editor (`ConsoleUI`)
- `main.cpp` — Interactive terminal calculator + `<cassert>` unit test suite (`--test`)
- `.gitignore` — Excludes compiled binaries (`*.exe`, `*.o`, `*.out`)

---

## Features

- **Operations:** Addition (`+`), Subtraction (`-`), Multiplication (`*`), Division (`/` with divide-by-zero protection), Modulo (`%`), Power (`^`), and Square Root (`sqrt` with negative-input protection).
- **`Ans` Chaining:** Automatically pre-fills the previous result (`Ans`) as the first operand for rapid chained calculations.
- **Memory & History:** `M+`, `M-`, `MR`, `MC`, and a scrollable/recent calculation history log.
- **Interactive Terminal UI:** Arrow-key navigation (`Up`/`Down`/`Home`/`End`), quick number keys (`1`–`9`), `Insert`/`Overwrite` editing, `ESC` cancel, and color-coded status messages.

---

## How to Build & Run

```powershell
g++ -Wall -Wextra main.cpp Operation.cpp Calculator.cpp ConsoleUI.cpp -o main.exe
.\main.exe
```

To run the automated `<cassert>` unit tests directly:

```powershell
.\main.exe --test
```
