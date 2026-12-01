# Function objects
 
An object that has the function call operator `operator()` overloaded. It is also known as a **functor**.
 
Calling the object looks like calling a global function, so it can be used as a **callback** instead of a function pointer, with templates. It is usually written as a `struct`.
 
```cpp
struct Greater {
    bool operator()(int a, int b) const { return a > b; }
};
 
Greater g;
g(3, 2);                                  // true, like a function call
 
std::sort(v.begin(), v.end(), Greater{}); // as a callback
```
 
## Function pointers vs function objects
 
- **Function pointer**
  - Called through a pointer.
  - Dynamic: can be chosen at runtime.
  - Difficult to optimize, so it is slower.
  - Cannot store state.
- **Function object**
  - Called through an object.
  - Static: must be known at compile time.
  - Easy to optimize (the call can be inlined), so it is faster.
  - Can store state, in its members.
```cpp
struct Counter {
    int count{};
    void operator()() { ++count; }        // remembers the calls
};
```
 
# Lambda expressions
 
An **anonymous function object** written in place. It is a shortcut: we get a function object without writing the class or overloading `operator()`.
 
Internally the compiler generates a nameless class with `operator()` overloaded. It accepts parameters and returns values like any function, and it can be passed wherever a function object is expected.
 
```cpp
std::sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
```
 
To give it a name, we store it in a variable with `auto`:
 
```cpp
auto add = [](int a, int b) { return a + b; };
add(2, 3);   // 5
```
 
## Syntax
 
```cpp
[capture](args) mutable noexcept -> ReturnType { body }
```
 
- `[]` → lambda introducer (with the capture list).
- `(args)` → parameters. Optional.
- `mutable` → lets the body modify the captured copies. Optional.
- `noexcept` → exception specification. Optional.
- `-> ReturnType` → trailing return type. Optional, it is deduced if we omit it.
- `{}` → body, the behaviour of the lambda.
# Generalized capture
 
C++14 enhancement: we can **create new variables** in the capture list.
 
- The type is deduced from the initializer, so it **must be initialized**.
- If the initializer is a variable, the new one can have the same name or a different one.
- With `&` the new variable is a reference.
```cpp
[var = expression](args) { }     // by value
[&var = expression](args) { }    // by reference
```
 
```cpp
int x{10};
auto f = [y = x * 2]() { return y; };   // new variable y = 20
 
auto p = std::make_unique<int>(5);
auto g = [p = std::move(p)]() { return *p; };   // move into the lambda
```
 
> [!NOTE]
> It is the only way to capture a move-only object (like `unique_ptr`) in C++14, because the normal capture only copies or references.