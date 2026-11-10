# Object oriented programming

## Composition

An object is built inside another one: an outer object and an inner object. The outer one uses the behaviour of the inner one to provide its own. It is a "has-a" or "part-of" relationship.

A car cannot move by itself, but it contains an engine, and it uses it to accelerate.

```cpp
class Car {
    Engine m_Engine;
public:
    void Accelerate() {
        m_Engine.Intake();   // the car reuses the engine
    }
};
```

## Inheritance

A relationship between classes: the child inherits the behaviour of the parent. It is an "is-a" relationship, and it promotes reuse.

An animal can eat, speak and run, so a dog, a sheep and a cow inherit it instead of implementing it again.

syntax: `class <child> : <access modifier> <base>`

```cpp
class Dog : public Animal { };
```

If the child re-implements a function of the base with the same name, the one of the child **hides** the one of the base.

### Access modifiers

| Modifier | Accessible from |
|---|---|
| `private` | only the class |
| `protected` | the class and its children |
| `public` | everywhere |

The modifier of the inheritance is optional. If we do not write it, it is `private` in a `class` and `public` in a `struct`, so we always write `public`.

### Constructors and destructors

The constructors run from base to child, and the destructors in reverse order.

```cpp
Dog d;   // Animal(), then Dog()
         // at the end: ~Dog(), then ~Animal()
```

## Polymorphism

Different forms of a function, where the one to invoke is decided at:

- **Compile time** (compile time binding): overloading, operator overloading and templates. The compiler has all the information.
- **Runtime** (dynamic binding): when we do not know until the program runs. It is implemented with `virtual`.

The compiler generates the code that chooses the function at runtime when the member function is marked `virtual`. It is called a polymorphic function.

```cpp
class Animal {
public:
    virtual void Speak() { }
    virtual ~Animal() { }
};

class Dog : public Animal {
public:
    void Speak() override { }
};

Animal *p = new Dog;
p->Speak();     // Dog::Speak, decided at runtime
delete p;
```

It only works through a **pointer or a reference** to the base. With a concrete object it does not.

> [!WARNING]
> The destructor of the base must be `virtual`. Otherwise `delete p` only calls `~Animal()`, the destructor of the child never runs and the memory leaks.

## Override and final

`override` tells the compiler that the function overrides a virtual one of the base. If the signature does not match, it is a compile error instead of a new function that silently never gets called.

```cpp
class Text : public Document {
public:
    void Serialize(float version) override { }
};
```

`final` prevents further changes:

```cpp
void Serialize(float version) override final { }   // children cannot override it
class Zip final { };                               // nobody can inherit from it
```

## Object slicing

When a child object is assigned to a concrete base object, or passed by value to a function that takes a base, the compiler **cuts off** the part that belongs to the child.

```cpp
Savings s;           // Account + m_Rate
Account a = s;       // sliced: m_Rate is lost

void Print(Account a);
Print(s);            // the same
```

> [!NOTE]
> To call the functions of the child through a base object it has to be a pointer or a reference.

## Casting in a hierarchy

```cpp
Checking ch("David", 100);

Account *pAcc = &ch;                            // upcasting, implicit and safe
Checking *pCh = static_cast<Checking*>(pAcc);   // downcasting, not checked
```

### typeid

It returns the real type of the object a pointer points to. It needs `#include <typeinfo>`, and the class must have a virtual function.

```cpp
if (typeid(*pAcc) == typeid(Checking)) {
    // pAcc points to a Checking
}
std::cout << typeid(*pAcc).name();
```

### dynamic_cast

It checks at runtime if the cast can be done.

```cpp
Checking *p = dynamic_cast<Checking*>(pAcc);   // nullptr if it fails
if (p != nullptr) { }

Checking &r = dynamic_cast<Checking&>(*pAcc);  // throws std::bad_cast if it fails
```

```cpp
try {
    Transact(&ch);
} catch (std::exception &ex) {
    std::cout << ex.what() << std::endl;
}
```

> [!WARNING]
> Avoid `typeid` and `dynamic_cast`: they need extra information at runtime, and `dynamic_cast` is the slowest. It is better to use polymorphism.

## Abstract classes

A class with at least one **pure virtual function**. It cannot be instantiated, but we can create pointers and references to it.

```cpp
class Document {
public:
    virtual void Serialize(float version) = 0;   // pure virtual
    virtual ~Document() { }
};

Document d;   // error
```

The children must implement the pure virtual functions, otherwise they are abstract too. It can also have data and normal functions.

They are used to create **interfaces**: a contract with the clients that guarantees the behaviour, so modules can work with different implementations.

## Multiple inheritance

A class can inherit from more than one class at the same time, to reuse behaviours that live in different classes.

```cpp
class IOStream : public OutputStream, public InputStream { };
```

It can lead to the **diamond problem**: both parents inherit from the same base, so the child would have two copies of it. It is solved with virtual inheritance in the middle classes.

```cpp
class OutputStream : virtual public Stream { };
class InputStream  : virtual public Stream { };
```