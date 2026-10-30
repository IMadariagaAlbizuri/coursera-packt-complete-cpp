# Modern C++ Course (Coursera / Packt)

Hi everyone! 👋

This is my repository for the [Complete Modern C++ (C++11/14/17)](https://www.coursera.org/specializations/packt-complete-modern-c-plus-plus) specialization by Packt on Coursera. I will be uploading all my notes, exercises, activities and anything else interesting I come across while doing the course.

So please, feel free to take this information, use it and review it however you like.

## What's inside

The specialization is made up of three courses, and this repository follows the same structure. The notes live right next to the code: each folder has its own `README.md`, so you can read everything straight from GitHub.

| # | Course | Topics |
|---|--------|--------|
| 1 | [Foundations of Modern C++](01-foundations/) | Types, initialization, control flow, pointers, memory, functions, file I/O |
| 2 | [Advanced Object-Oriented & Generic Programming](02-advanced-oop/) | Classes, operator overloading, inheritance, exceptions, templates, the STL |
| 3 | [Modern C++ Features & Concurrency](03-features-concurrency/) | Move semantics, smart pointers, lambdas, C++17 features, concurrency |

## How to compile and run the examples

### Requirements

You need a C++17-capable compiler. This repo uses `g++`:

| OS | How to get it |
|----|---------------|
| Windows | Install [MSYS2](https://www.msys2.org/), then run `pacman -S mingw-w64-ucrt-x86_64-gcc` in the MSYS2 UCRT64 terminal and add `C:\msys64\ucrt64\bin` to your `PATH` |
| Linux | `sudo apt install build-essential` (or your distro's equivalent) |
| macOS | `xcode-select --install` |

Check that it works (open a **new** terminal after changing the `PATH`):

```bash
g++ --version
```

### Single-file examples

Most examples in the notes are one `.cpp` file:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic example.cpp -o example
./example          # Linux / macOS
.\example.exe      # Windows (PowerShell)
```

### Multi-file exercises (`proposed_exercises/`)

Larger exercises are split into headers (`.h`) and implementation files (`.cpp`). Go to the exercise folder and pass **every `.cpp` file** of that exercise to the compiler. Headers are found automatically through `#include`, so they are not listed.

```bash
cd path/to/exercise
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp ClassA.cpp ClassB.cpp -o program
./program          # Linux / macOS
.\program.exe      # Windows (PowerShell)
```

To compile all `.cpp` files in the folder at once:

```bash
# Linux / macOS / Git Bash
g++ -std=c++17 -Wall -Wextra -pedantic *.cpp -o program

# Windows (PowerShell)
g++ -std=c++17 -Wall -Wextra -pedantic (Get-ChildItem *.cpp).Name -o program.exe
```

> If a folder contains several independent exercises (each with its own `main`),
> don't use the wildcard: list only the files of the exercise you want, because
> two `main` functions in one program won't link.

### Flags explained

| Flag | Meaning |
|------|---------|
| `-std=c++17` | Use the C++17 standard |
| `-Wall -Wextra -pedantic` | Enable extra warnings (good habit while learning) |
| `-o name` | Name of the executable to produce |

### Common problems

| Message | Cause and fix |
|---------|---------------|
| `g++ is not recognized` / `command not found` | Compiler not installed or not in the `PATH`. Reopen the terminal after installing |
| `undefined reference to 'Class::method()'` | A `.cpp` file is missing from the command. Add the file that defines that class |
| `multiple definition of 'main'` | Two `.cpp` files with a `main` were compiled together. Compile only one per program |
| `warning: ...` | The program still compiled and runs, but it is worth fixing the warning |
| `... is not recognized as the name of a cmdlet` when running | The `.exe` was not generated (the build failed), or in PowerShell you forgot the `.\` prefix |

> **Using Visual Studio?** Pressing `Ctrl+F5` builds every file of the project for you, but the `.exe` ends up in its own output folder (e.g. `x64\Debug`), not next to the source code.

## Found a mistake?

Very likely there are some! I'm learning as I go, so if you spot anything wrong, please open an [issue](../../issues) or drop me an email and I'll fix it as soon as possible.

## Official course resources

Also, Packt publishes the instructor's own source code and supporting files, so you can follow the course perfectly. If you want to take a look, go to: [PacktPublishing/Complete-Modern-C-Plus-Plus-11-14-17](https://github.com/PacktPublishing/Complete-Modern-C-Plus-Plus-11-14-17).

---
 
### I hope you find this repository helpful. 😉
---

<div align="center">
<br>

[![Email](https://img.shields.io/badge/Contact%20me-imadariaga__albizuri%40outlook.com-0078D4?style=for-the-badge&logo=maildotru&logoColor=white)](mailto:imadariaga_albizuri@outlook.com)

</div>