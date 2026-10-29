# More about C++

## Enumerators

An enum defines a restricted set of values, called enumerators. They are represented internally as integers, starting at 0 by default.

```cpp
enum Color { Red, Green, Blue };         // 0, 1, 2
enum Level { Low = 5, Mid, High };       // 5, 6, 7

Color c = Red;
int x = Green;                           // 1, enum → int is implicit
c = 1;                                   // error, int → enum is not
c = static_cast<Color>(1);               // fine
```

The enumerators are visible in the scope where the enum is defined.

## Strings

`std::string` wraps a raw string and gives us functions to manipulate it. It needs `#include <string>`.

```cpp
std::string s{"Hello"};

s[0] = 'W';                      // access a character
s.length();                      // size
std::getline(std::cin, s);       // reads the whole line, `cin >> s` stops at a space

s = s1 + s2;                     // concatenate
s += s1;
s.insert(6, "World");            // insert at a position
if (s1 != s2) { }                // compare

s.erase(0, 5);                   // erase the first 5 characters
s.clear();                       // erase everything

auto pos = s.find("World", 0);   // second argument is the offset
if (pos != std::string::npos) {
    // found
}
```

To get the raw C string, for example for `printf`: `s.c_str()`.

### String streams

A string cannot be built with `"Sum of " + a + " is " + sum` when `a` and `sum` are numbers. For that we use a string stream, which needs `#include <sstream>`.

| Class | Operators |
|---|---|
| `std::stringstream` | insertion `<<` and extraction `>>` |
| `std::ostringstream` | only insertion |
| `std::istringstream` | only extraction |

```cpp
std::stringstream ss;
ss << "Sum of " << a << " & " << b << " is " << sum;
std::string s = ss.str();            // content of the buffer

std::string text = std::to_string(sum);   // number → string
int n = std::stoi("54");                  // string → number

std::stringstream mm{"12 89 21"};    // extract numbers one by one
int l;
while (mm >> l) {
    std::cout << l << std::endl;
}
```

## User-defined literals

A literal is a constant value written directly in the code. Some can be modified with a suffix: `14u`, `621l`, `9.2f`.

Since C++11 we can define our own suffixes. They make the code clearer and safer.

```cpp
Temperature temp{82.5};      // Fahrenheit or Celsius?
Temperature temp{82.5_F};    // clear
```

syntax: `<return type> operator"" _<name>(<argument>)`

```cpp
Temperature operator"" _F(long double value) {
    return Temperature{static_cast<double>(value)};
}
```

The argument depends on the literal we suffix:

| Literal | Argument |
|---|---|
| Integer | `unsigned long long` |
| Floating point | `long double` |
| Character | `char` |
| String | `const char *, size_t` |

Rules:

- The name always starts with `_`. The ones without it are reserved for the standard library.
- They cannot redefine the built-in suffixes.
- They are always global functions, never members.

## constexpr

It marks an expression that can be evaluated at compile time. It applies to variables and functions, and it can improve performance because the computation is done before running.

```cpp
constexpr int Add(int x, int y) {
    return x + y;
}

constexpr int sum = Add(3, 5);   // computed at compile time
int sum2 = Add(a, b);            // a and b are not constants: normal function at runtime

constexpr int size = 5;
int arr[size];                   // the size must be known at compile time
```

A `constexpr` function can only take and return literal types: `void`, scalars (`int`, `float`, `char`), references... In C++11 its body can only be a single `return`.

> [!NOTE]
> `constexpr int m = GetNumber();` does not compile if `GetNumber` is not `constexpr`, because the value is not known at compile time.

## std::initializer_list

A lightweight object that represents an array of elements. It is built automatically from a braced list, and it needs `#include <initializer_list>`.

```cpp
void Print(std::initializer_list<int> values) {
    for (auto v : values) {
        std::cout << v << " ";
    }
}

Print({1, 2, 3});
auto list = {1, 2, 3};    // deduced as initializer_list<int>
```

It is used with `auto`, range-based for loops, constructors and functions.

It is not a real container, but it behaves like one: it gives access to its elements through iterators.

## std::vector

An array that can grow dynamically. It needs `#include <vector>`. It is much easier to use than a dynamic array with `new[]`.

```cpp
std::vector<int> data{1, 2, 3};

data.push_back(4);           // add at the end
data[0] = 100;               // access
data.size();                 // number of elements

for (auto x : data) {
    std::cout << x << " ";
}
```

With iterators:

```cpp
auto it = data.begin();
std::cout << *it;            // the first element
++it;                        // move to the next

data.erase(data.begin());          // remove the first one
data.insert(data.begin(), 100);    // insert at the beginning
```

## Unions

A union stores all its members in the **same memory**. In a struct each member has its own memory, in a union they share it, so the size is the one of the biggest member.

```cpp
union Data {
    int i;
    float f;
    char c;
};

Data d;
d.i = 5;
d.f = 1.5f;     // overwrites i
```

It saves space, but it has disadvantages:

1. There is no way to know which type it currently holds.
2. If a member has a non-default constructor, the default constructor and the destructor of the union are deleted, so we have to write them.
3. A member of a user-defined type cannot be initialized or assigned directly, we need `placement new`. Its destructor has to be called manually.
4. It cannot have a base class, it cannot be inherited and it cannot have virtual functions.