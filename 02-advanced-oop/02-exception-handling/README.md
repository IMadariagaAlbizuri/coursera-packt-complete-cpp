# Exception handling

A mechanism to handle the errors that occur at runtime, called exceptions. They are outside the normal flow of the program, and they require immediate handling: if nobody catches them, the program crashes. Unlike the error codes of C, they cannot be ignored.

It makes the code more robust and easier to maintain, because it forces the caller to deal with the error.

## Mechanism

Three keywords:

- `try` → a block with the code that can fail: statements, function calls or other `try` blocks.
- `throw` → throws the exception, which is an object built in the same statement. The control never returns to that point, it jumps straight to a `catch`.
- `catch` → the handler. It goes right after the `try` block, receives the exception object, and decides what to do.

```cpp
try {
    if (b == 0) {
        throw std::runtime_error("Division by zero");
    }
    result = a / b;
}
catch (const std::exception &ex) {
    std::cout << ex.what() << std::endl;
}
```

We can write several `catch` blocks, because the same code can throw different kinds of exceptions.

```cpp
try { Process(); }
catch (const std::out_of_range &ex) { }    // the most specific first
catch (const std::exception &ex) { }       // then the general ones
catch (...) { }                            // anything else
```

> [!WARNING]
> The order matters: the first `catch` that matches wins. If `std::exception` goes first, the specific ones after it never run.

We catch by `const` reference, so the exception object is not copied.

## Stack unwinding

When an exception is thrown, the program leaves the functions one by one until it finds a `catch`, and the **local objects** of every function are destroyed on the way. That is called stack unwinding.

It does not work with raw pointers: the pointer is destroyed, but the memory it points to is not.

```cpp
void Run() {
    Test t;                                // destroyed, its destructor runs
    Test *p = new Test();                  // leak: nobody calls delete
    std::unique_ptr<Test> u(new Test());   // destroyed, it releases the memory

    throw std::runtime_error("error");
}
```

That is why smart pointers and containers are recommended over managing the memory manually.

## Nested handling

An inner `catch` can re-throw the exception when it cannot handle it, or only under some conditions. We can also modify the exception object before.

```cpp
try {
    try { Process(); }
    catch (std::exception &ex) {
        std::cout << "Inner: " << ex.what() << std::endl;
        throw;                   // re-throws the same exception to the outer one
    }
}
catch (std::exception &ex) {
    std::cout << "Outer" << std::endl;
}
```

`throw;` alone re-throws the original object. Writing `throw ex;` would make a copy of it.

## noexcept

A specifier that tells the compiler that the function **does not throw**. It goes in the declaration and in the definition.

```cpp
void Swap(Integer &a, Integer &b) noexcept;
```

The compiler may generate more optimal code, because it does not need the stack unwinding code.

> [!WARNING]
> If a `noexcept` function throws anyway, the program terminates immediately with `std::terminate`, and it is not specified whether the stack is unwound.

Only use it on functions that give a strong guarantee that they do not throw. If a function calls a library function and we do not know whether it throws, it should **not** be `noexcept`: it is exception neutral, it lets the exceptions pass through without handling them.