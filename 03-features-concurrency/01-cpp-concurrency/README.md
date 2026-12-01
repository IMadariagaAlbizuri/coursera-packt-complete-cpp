# Concurrency

A property of an application where several operations can run at the same time. It makes an efficient use of the CPU and keeps the application responsive to the user.

It is achieved by creating multiple **threads of execution**. The threading library (`<thread>`, `<mutex>`, `<future>`) has the utilities to start and manage them.

## std::thread

Its constructor accepts a **callable** (function pointer, function object or lambda) and runs it in a new thread.

The constructor does not wait for the thread to start: it returns immediately.

```cpp
void Download() { /* ... */ }

std::thread th{Download};
th.join();                    // waits until the thread finishes
```

> [!WARNING]
> A `std::thread` must be `join()`ed (or `detach()`ed) before it is destroyed. Otherwise the program terminates.

## Thread synchronization

Threads share data (for example a global), and that causes a **race condition**: two threads access the same data at the same time and the result is unpredictable.

The solution is that only one thread accesses the data at a time. We use a `std::mutex`: only one thread can lock it. The rest that try to lock it wait.

```cpp
std::mutex g_Mutex;
std::vector<int> g_Data;

void Download() {
    for (int i = 0; i < SIZE; ++i) {
        g_Mutex.lock();
        g_Data.push_back(i);
        g_Mutex.unlock();
    }
}
```

> [!WARNING]
> If an exception is thrown or there is a `return` before `unlock()`, the mutex stays locked forever and the other threads wait for ever.

## std::lock_guard

Fixes that problem with RAII: a local object locks the mutex in its constructor and unlocks it in its destructor, so it is always unlocked when the scope ends.

```cpp
void Download() {
    for (int i = 0; i < SIZE; ++i) {
        std::lock_guard<std::mutex> lock{g_Mutex};
        g_Data.push_back(i);
    }                                  // unlocked here, even with an exception
}
```

> [!NOTE]
> A **deadlock** is a different problem: two threads wait for each other's mutex and none of them continues. A forgotten `unlock()` is not a deadlock, but it has the same effect.

## Thread functions

Members of `std::thread`:

- `get_id()` → unique ID of the thread (type `std::thread::id`).
- `native_handle()` → the thread type of the platform (`HANDLE` in Windows, `pthread_t` in Linux). We need it to call the native API.
- `hardware_concurrency()` → number of cores of the CPU. Ideally we create as many threads as cores. It can return `0` if it is unknown.

Namespace `std::this_thread`: functions for the current thread.

```cpp
std::this_thread::get_id();                              // ID of the current thread
std::this_thread::sleep_for(std::chrono::seconds(1));    // pauses it for 1 second
```

## Task-based concurrency

The previous ones are the **low level** concurrency: we control the threads. Most of the time we do not need it.

In the **high level** one we do not create threads. We write **tasks**: functions that C++ runs in another thread for us.

## std::async

Runs a callable in a separate thread and returns a `std::future` with its result. Header `<future>`.

```cpp
std::future<int> result = std::async(Compute, 5);
int value = result.get();      // waits until the task finishes
```

It has an overload with a **launch policy**:

```cpp
std::async(std::launch::async, Compute, 5);
```

- `std::launch::async` → a new thread, the task runs asynchronously.
- `std::launch::deferred` → it does not create a thread. The task runs lazily, in the thread that calls `get()` or `wait()`.

Without a policy, the implementation chooses, so a new thread is not guaranteed. To force it, we write `std::launch::async`. If the thread cannot be created, it throws `std::system_error`.

### Arguments and return values

- The arguments are passed **by value** by default. For a reference we use `std::ref`, and `std::cref` for a const reference.
- To return a value we just `return` it from the function. It is read with `get()` from the future. With `std::thread` this is not easy.

```cpp
void Increment(int &n) { ++n; }

int x{0};
auto f = std::async(std::launch::async, Increment, std::ref(x));
f.get();                       // x == 1
```

## std::future

An object to communicate between threads. It has a **shared state** that can be read from another thread.

- `get()` → returns the value and waits until it is ready. It can be called **only once**.
- `wait()` → waits until it is ready, without taking the value.

If the task throws an exception, `get()` throws it again in the calling thread.

The future is created from a `std::promise`. They are always a pair: the promise is the **input** channel and the future is the **output** one. `async` creates both and gives us the future.

When the task returns a value, it is stored in the promise, and the future is ready. The communication is thread-safe without explicit synchronization.

## std::promise

Stores a value (or an exception) in a shared state, to be read later in another thread through a future. They are the two ends of a channel.

```cpp
void Produce(std::promise<int> p) {
    p.set_value(42);                  // stores the value
}

std::promise<int> p;
std::future<int> f = p.get_future();
std::thread th{Produce, std::move(p)};

std::cout << f.get();                 // 42, waits until set_value is called
th.join();
```

> [!WARNING]
> A promise can be set only **once**: one value or one exception (`set_exception`). A second `set_value` throws.