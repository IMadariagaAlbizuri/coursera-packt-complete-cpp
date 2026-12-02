# Basic characteristics of C++

## Deprecated & removed features

Features deprecated in C++11/14 that were **removed** in C++17.

- `register` → a storage class that hinted the compiler to keep the variable in a CPU register. Modern compilers optimize better than us, so it had no effect. Using it is now an error.
- `operator++` on `bool` → no longer allowed (decrement never was).
- **Trigraphs** → three-character sequences that replaced symbols missing on old keyboards (`??-` was `~`). They are not needed now, so they were removed.
- **Exception specifications** → `throw(int)` after a function declaration. Few compilers implemented them. Replaced by `noexcept`.
- `std::auto_ptr` → copying it **transferred the ownership**, which caused bugs. Replaced by `unique_ptr` and `shared_ptr`.
- **Old library functions** → `random_shuffle` (use `shuffle`), `unary_function` and `ptr_fun` (use `std::function` or a lambda), `bind1st` and `bind2nd` (use `std::bind` or a lambda).

```cpp
void Old(int a) throw(int);       // removed
void New(int a) noexcept;         // replacement
```

The full list of removed things: https://isocpp.org/files/papers/p0636r0.html

## Feature changes

### Direct list initialization

With `auto`, it deduces the type when the list has **one** element, and it is an error with several. With `=` it is always `std::initializer_list`.

```cpp
auto a{1};       // int
auto b{1, 2};    // error
auto c = {1};    // std::initializer_list<int>
auto d = {1, 2}; // std::initializer_list<int>
```

### Range-based for

It expands to a loop with iterators. Until C++14, `begin` and `end` had to be the **same type**. Since C++17 they can be different types, as long as they can be compared with `!=`.

```cpp
std::array<int, 5> values{1, 2, 3, 4, 5};
for (auto v : values) { }

// equivalent to:
auto &&range = values;
auto begin = std::begin(range);
auto end = std::end(range);            // can be another type
for (; begin != end; ++begin) {
    auto v = *begin;
}
```

### static_assert

Since C++17 the message is **optional**.

```cpp
template<typename T>
void CheckPointer(T arg) {
    static_assert(std::is_pointer_v<T>);                              // no message
    static_assert(std::is_pointer_v<T>, "Only pointer types");
}

int x{};
CheckPointer(&x);    // ok
CheckPointer(x);     // compile error
```

### Attributes

Extra information for the compiler, used for checks or optimization. Before C++11 each compiler had its own (`__declspec` in MSVC, `__attribute__` in GCC), so the code was not portable.

C++11 standardized them with `[[ ]]`, and C++14/17 added more. We **cannot create** custom ones, only use the built-in.

```cpp
[[nodiscard]] int Compute();      // warns if the result is ignored
[[maybe_unused]] int unused;      // no warning for unused variable
[[deprecated("use New")]] void Old();
[[noreturn]] void Fail();
[[fallthrough]];                  // in a switch, a case without break on purpose
```

## Feature test macros

`__has_include` checks if a header is available. It only works in `#if` and `#elif`.

It is useful to use the standard `<filesystem>` when it exists, and fall back to the experimental one in older compilers.

```cpp
#if __has_include(<filesystem>)
#   include <filesystem>
    namespace fs = std::filesystem;
#else
#   include <experimental/filesystem>
    namespace fs = std::experimental::filesystem;
#endif

fs::path p{"C:"};
```

The code does not change when the compiler gets C++17: it picks the right header.

## if / switch with initialization

A variable can be declared in the statement itself. Its scope is only that `if`/`switch`.

```cpp
if (auto it = m.find(key); it != m.end()) {
    std::cout << it->second;
}

switch (std::ofstream out{"file.txt"}; errorCode) {
    case 0: out << "Invalid parameter\n"; break;
    case 1: out << "Could not read from file\n"; break;
    default: break;
}
```

## Inline variables

A global name must be defined **once** (one definition rule). Before, a global variable in a header gave a linker error when included in several `.cpp`, so it was defined in one file and declared with `extern` in the rest.

```cpp
extern int number;     // before: declaration in the header, definition in one .cpp
```

With C++17, `inline` allows the definition in the header: all the copies are the same variable. It also works with static members.

```cpp
inline int number{};
struct Config {
    inline static int m_Data{50};     // defined in the class
};
```

## Nested namespaces

```cpp
namespace A { namespace B { namespace C { } } }   // before
namespace A::B::C {                               // C++17
    void Foo() { }
}

A::B::C::Foo();
using A::B::C::Foo;
using namespace A::B::C;
```

## noexcept

In C++98 a function declared the exceptions it could throw (`void Foo() throw(int, float)`). Now it only says whether it throws or not.

```cpp
void Foo() noexcept { }
```

Since C++17, `noexcept` is part of the **type** of the function.

## constexpr lambda & capture `*this`

Since C++17, a lambda is `constexpr` automatically if it can be, so it can be used at compile time.

```cpp
auto square = [](int x) { return x * x; };
static_assert(square(4) == 16);
```

`[*this]` captures the object **by value**: the lambda has its own copy. The class must be copyable.

```cpp
auto Product::GetDescription() {
    return [*this](const std::string &header) {
        std::ostringstream ost;
        ost << header << "\nName: " << name << "\nPrice: " << price;
        return ost.str();
    };
}

Product *p = new Product{"Watch", 500};
auto desc = p->GetDescription();
delete p;                         // ok: the lambda has a copy
std::cout << desc("###");
```

> [!WARNING]
> With `[this]` (the pointer), the lambda would use a deleted object after the `delete`.

## Structured bindings

Initialize several variables at once from the members of an object, with a name for each.

```cpp
auto [variables] = object;      // copies
auto &[variables] = object;     // references
```

It works with arrays, structs/classes and `std::pair`/`std::tuple`.

```cpp
struct Point { int x; int y; };
Point p{1, 2};
auto [a, b] = p;                // a = 1, b = 2

for (const auto &[key, value] : myMap) {
    std::cout << key << ": " << value;
}
```

- The class members must be **public**.
- The number of variables must match the number of members.
- The compiler creates a hidden object (a copy with `auto`) and the names point to its members. We cannot access that object directly.
- The code is more readable: each value has a meaningful name.

## Expression evaluation order

Before C++17 the order of evaluation of sub-expressions was unspecified, and they could be interleaved. If one threw an exception in the middle, it could leak memory.

```cpp
std::cout << a() << b() << c();
```

Since C++17 this one is evaluated **left to right**: `a`, then `b`, then `c`. For function arguments, the order is still not specified, but they cannot be interleaved: each one finishes before the next starts.

## Mandatory copy elision

Copy elision avoids copies and moves: the object is built directly where it is needed. Before C++17 it was an optimization that compilers did, and the class still needed an accessible copy or move constructor.

Since C++17 it is **guaranteed** when the object is a temporary (prvalue): in an initialization, when passing by value or when returning by value. The class does not need copy or move operations.

```cpp
struct NoCopy {
    NoCopy() = default;
    NoCopy(const NoCopy &) = delete;
    NoCopy(NoCopy &&) = delete;
};

NoCopy Make() { return NoCopy{}; }   // ok in C++17
NoCopy obj = Make();                 // built directly in obj
```

> [!WARNING]
> It is guaranteed only for temporaries. If we return a **named** local variable (`NoCopy x; return x;`) it is not mandatory, so the class still needs the operations.

It lets us return expensive objects by value instead of using output parameters, and factory functions work with classes that cannot be copied.