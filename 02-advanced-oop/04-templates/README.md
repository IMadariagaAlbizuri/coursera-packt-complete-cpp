# Templates

A mechanism for generic programming: we write functions and classes without fixing the data type, and the compiler generates the version for each type we use.

The code is generated at **compile time**, so there is no runtime cost. The result is as fast as if we had written each version by hand.

```cpp
template<typename T>
T Max(T a, T b) {
    return a > b ? a : b;
}

Max(3, 5);        // T = int
Max(2.5, 1.0);    // T = double
```

## Template argument deduction

The compiler looks at each function argument and deduces `T` from it. If it deduces the same type in all of them, the template is instantiated.

- No conversions are performed during the deduction.
- If two arguments deduce different types for `T`, it is a compile error.

```cpp
Max(3, 5.5);      // error: T is int and double
```

We can override the deduction by writing the type ourselves. Then the normal conversions do apply.

```cpp
Max<double>(3, 5.5);   // 3 is converted to double
```

## Template instantiation

A template is only a **blueprint**. The compiler uses it to generate real code after the deduction. This happens implicitly when:

- we call a function template.
- we take the address of a function template.
- we use an explicit instantiation or specialization.

> [!WARNING]
> The compiler needs to see the full definition of the template to instantiate it. That is why templates are written **in the header file**, not split into declaration (`.h`) and definition (`.cpp`).

## Explicit specialization

A new definition of a template for one specific type. We use it when:

- the generic algorithm gives wrong results for that type.
- we can implement it in a more optimal way for that type.

```cpp
template<typename T>
T Max(T a, T b) { return a > b ? a : b; }

template<>
const char *Max<const char *>(const char *a, const char *b) {
    return std::strcmp(a, b) > 0 ? a : b;   // the generic one would compare addresses
}
```

> [!NOTE]
> The specialization is a normal function, not a template. Its definition goes in a `.cpp` file (the header only keeps the declaration), or it is marked `inline` if it stays in the header. Otherwise we break the one definition rule.

## Non-type template arguments

An argument of the template that is a **value**, not a type. It must be a constant expression known at compile time: integral values, enums, `nullptr`, pointers and references.

```cpp
template<typename T, int N>
int Size(T (&)[N]) {
    return N;
}

int arr[5];
Size(arr);   // 5, deduced by the compiler
```

If the argument is an address or a reference, the object must be static (a global or a `static` variable), because its address has to be known at compile time.

## Perfect forwarding

Pass an argument to another function keeping its **value category**: an lvalue stays an lvalue, an rvalue stays an rvalue, with no extra copies.

The problem: a parameter has a name, so inside the function it is always an lvalue. Without help, the rvalue overload is never called.

The solution: a **forwarding reference** (`T &&` with `T` deduced, it accepts both) plus `std::forward<T>`, which restores the original category.

```cpp
void Process(int &)  { std::cout << "lvalue"; }
void Process(int &&) { std::cout << "rvalue"; }

template<typename T>
void Wrapper(T &&arg) {
    Process(std::forward<T>(arg));
}

int x{10};
Wrapper(x);     // lvalue → T = int&
Wrapper(10);    // rvalue → T = int
```

> [!WARNING]
> Without `std::forward` the move is lost. It is used in `std::make_unique`, `emplace_back`, etc.

## Variadic templates

Templates that accept an arbitrary number of arguments, using a **parameter pack** (`...`). They are type safe, unlike the C style `va_list` functions.

```cpp
void Print() { }                         // base case

template<typename T, typename... Args>
void Print(T first, Args... rest) {
    std::cout << first << std::endl;
    Print(rest...);                      // recursion with the remaining ones
}

Print(1, "two", 3.0);
```

`sizeof...(rest)` gives the number of arguments in the pack.

## Class templates

The same idea applied to a class: the compiler generates one class for each combination of arguments.

```cpp
template<typename T, int Size>
class Stack {
    T m_Buffer[Size];
    int m_Top{-1};
public:
    void Push(const T &item) { m_Buffer[++m_Top] = item; }
};

Stack<int, 10> a;       // one class
Stack<double, 5> b;     // a different class
```

- The type is written explicitly (`Stack<int, 10>`). It is not deduced, except in some cases since C++17.
- Only the member functions we call are generated.
- Everything goes in the header, as with function templates.
- Members defined outside need the template header: `template<typename T, int Size> void Stack<T, Size>::Push(...)`.

## Class template explicit specialization

A different version of the **whole class** for one specific type. It is a new class: it shares nothing with the generic one.

```cpp
template<typename T>
class Printer {
public:
    void Print(const T &v) { std::cout << v; }
};

template<>
class Printer<bool> {                 // only for bool
public:
    void Print(bool v) { std::cout << (v ? "true" : "false"); }
};
```

## Class template partial specialization

We fix only **some** arguments, or restrict them to a pattern (pointer, reference...). The free arguments stay in the `template<>`.

It exists only for classes. For functions we use overloading.

```cpp
template<typename T, typename U>
class Pair { };                // generic

template<typename T>
class Pair<T, int> { };        // the second one is int

template<typename T>
class Pair<T *, T *> { };      // both are pointers to the same type
```

> [!NOTE]
> If several versions match, the compiler picks the most specialized: explicit → partial → generic.

## typedef

Introduces a new name for an existing type. It does **not** create a new type, only a synonym.

It gives a shorter or more meaningful name, simplifies hard declarations (function pointers, templates) and hides the real type: we can change it without touching the client code.

```cpp
typedef unsigned int UINT;
typedef std::vector<std::list<Employee>> Teams;
typedef const char *(*ErrorFn)(int);      // function pointer

Teams::iterator it = teams.begin();
ErrorFn pfn = GetErrorMessage;
```

## Type alias

The same as `typedef` but with `using`. It is easier to read, because the name goes on the left.

```cpp
using UINT = unsigned int;
using Teams = std::vector<std::list<Employee>>;
using ErrorFn = const char *(*)(int);     // function pointer
```

It also can be a template, which `typedef` cannot:

```cpp
template<typename T>
using Teams = std::vector<std::list<T>>;

Teams<Employee> teams;
```

## Type traits

Introduced in C++11, in `<type_traits>`. They let us **inspect** the characteristics of a type at compile time, or transform it.

They are the base of template metaprogramming: the compiler generates code depending on the types, so the result is highly optimized.

A trait returns a `bool` (`::value`) or a type (`::type`). Most are implemented as templates, but some need support from the compiler (compiler intrinsics).

- `is_void` → is `void`.
- `is_null_pointer` → is `std::nullptr_t`.
- `is_integral` → is an integral type.
- `is_floating_point` → is a floating-point type.
- `is_array` → is an array.
- `is_enum` → is an enum.
- `is_union` → is a union.
- `is_class` → is a class (not a union).
- `is_function` → is a function.
- `is_pointer` → is a pointer.

```cpp
std::is_integral<int>::value;       // true
std::is_pointer<double>::value;     // false
```

## static_assert

C has the `assert` macro, which checks an expression **at runtime** and calls `abort` if it is false.

`static_assert` (C++11) checks it **at compile time**, with a message. If the expression is false, the compilation fails and the message is shown.

```cpp
static_assert(sizeof(int) == 4, "int must be 4 bytes");
```

It is very common together with type traits, to restrict the types a template accepts:

```cpp
template<typename T>
T Add(T a, T b) {
    static_assert(std::is_integral<T>::value, "Only integral types");
    return a + b;
}
```