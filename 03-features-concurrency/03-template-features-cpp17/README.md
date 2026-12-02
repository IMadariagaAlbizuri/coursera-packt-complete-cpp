# C++17 template features

## Class template argument deduction (CTAD)

Until C++14 the compiler deduced the template arguments only for **functions**. For classes we had to write them, or use a `make_` function (`std::make_pair`) that deduces them for us.

Since C++17 it also works with **class templates**.

```cpp
std::pair<int, double> p1{1, 2.5};   // before
std::pair p2{1, 2.5};                // C++17: pair<int, double>
std::vector v{1, 2, 3};              // vector<int>
auto *p3 = new std::pair{1, 2.5};    // also on the heap
```

It works with direct and copy initialization.

There are two kinds of deduction:

- **Compiler generated** → the compiler deduces from the constructors. It is enough most of the time.
- **User defined** → a **deduction guide**, when we want to customize the deduction.

```cpp
template<typename T>
struct Wrapper {
    Wrapper(T v) { }
};

Wrapper(const char *) -> Wrapper<std::string>;   // deduction guide

Wrapper w1{5};        // Wrapper<int>
Wrapper w2{"text"};   // Wrapper<std::string>, not <const char*>
```

## Folding

Applies a binary operator to a list of values, combining the results one by one until we get a single value. It is also called **reduce** or **accumulate**.

In C++11 we did it with variadic templates, and it needed an overload for the base case and recursion to unpack the parameters.

```cpp
int Sum() { return 0; }                                  // base case

template<typename T, typename... Args>
auto Sum(T first, Args... rest) {
    return first + Sum(rest...);                         // recursion
}
```

## Fold expressions

C++17 does the same in one line: a **fold expression** reduces a parameter pack with a binary operator.

```cpp
template<typename... Args>
auto Sum(Args... args) {
    return (args + ...);
}

Sum(1, 2, 3, 4);    // 10
```

There are four forms (`pack` is the parameter pack, `op` the operator, `init` the initial value):

- `(pack op ...)` → unary right fold: `(a + (b + c))`.
- `(... op pack)` → unary left fold: `((a + b) + c)`.
- `(pack op ... op init)` → binary right fold: `(a + (b + (c + init)))`.
- `(init op ... op pack)` → binary left fold: `(((init + a) + b) + c)`.

The `init` is the **identity element** of the operator (`0` for `+`, `1` for `*`). It also gives a result when the pack is empty.

```cpp
template<typename... Args>
auto Sum(Args... args) {
    return (0 + ... + args);     // Sum() returns 0
}

template<typename... Args>
void Print(Args... args) {
    (std::cout << ... << args);  // binary left fold with <<
}
```

> [!WARNING]
> With an **empty** pack, a unary fold only works for `&&` (gives `true`), `||` (gives `false`) and `,` (gives `void()`). With any other operator it is a compile error, so we use the binary form with `init`.

Operators allowed: `+ - * / % & | ^ << >> == != < > <= >= && ||`, the assignments (`=`, `+=`...), `,`, `.*` and `->*`.

## if constexpr

A compile-time `if`: the condition is evaluated at **compile time**, and the branches that are not taken are **discarded**. They do not exist in the final executable.

```cpp
template<typename T>
auto GetValue(T t) {
    if constexpr (std::is_pointer_v<T>) {
        return *t;           // only for pointers
    }
    else {
        return t;
    }
}

int x{5};
GetValue(x);      // the pointer branch is discarded
GetValue(&x);     // the else branch is discarded
```

Without `constexpr`, `*t` would not compile for `int`, because both branches would be generated.

- The condition must be a constant expression.
- It works in template and non-template functions, and it accepts an initialization (`if constexpr (init; cond)`).
- It can only be used **inside functions**, not at global scope.
- It is not a replacement for `#if`: the discarded code must still be syntactically valid and it is still parsed.

> [!NOTE]
> Inside a template, the discarded branch is not instantiated, so code that depends on `T` and would be invalid for that type is not a problem. Outside a template, the discarded branch is still fully checked.