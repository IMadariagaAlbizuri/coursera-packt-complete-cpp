# Files input & output

C++ provides three classes in the header `<fstream>` to work with files:

- `std::ofstream` → writes to a file (output).
- `std::ifstream` → reads from a file (input).
- `std::fstream` → reads and writes.

All of them work with text and binary data. The file is opened when the object is created (or later with `open()`), and closed with `close()` or automatically when the object is destroyed.

```cpp
std::ofstream out{"data.txt"};
out << "Hello World" << std::endl;
out << 10 << std::endl;
out.close();
```

## Opening modes

They decide how the file is opened. They are constants of `std::ios` and can be combined with `|`.

- `in` → open for reading (default of `ifstream`).
- `out` → open for writing (default of `ofstream`).
- `app` → seek to the end before **each** write.
- `ate` → seek to the end **once**, right after opening.
- `trunc` → discard the previous content.
- `binary` → binary mode.

```cpp
std::ofstream log{"log.txt", std::ios::out | std::ios::app};   // adds to the end
```

> [!NOTE]
> `ofstream` creates the file if it does not exist. `fstream` does not: we have to create it first (for example with an `ofstream`).

## Reading a text file

`>>` reads a word and stops at whitespace. `std::getline` reads a whole line.

```cpp
std::ifstream in{"data.txt"};
if (!in.is_open()) {
    std::cout << "Could not open the file" << std::endl;
    return;
}
std::string message;
int value{};
std::getline(in, message);   // "Hello World"
in >> value;                 // 10
```

To read everything line by line, use the `getline` call as the loop condition:

```cpp
std::string line;
while (std::getline(in, line)) {
    std::cout << line << std::endl;
}
```

## Error handling

`is_open()` tells us if the file was opened. For the rest, the stream has state flags:

- `good()` → no error (`goodbit`).
- `bad()` → irrecoverable stream error (`badbit`).
- `fail()` → the I/O operation failed (`failbit`).
- `eof()` → end of file reached while reading (`eofbit`).

A stream can also be used directly as a condition: `if (!in)` is true when it failed.

> [!WARNING]
> Do not use `while (!in.eof())` to read. The flag is only set **after** a read fails, so the loop runs once more than it should. Use the read operation as the condition, as above.

## Binary I/O

A number written as text takes one byte per digit. Written as binary it takes always `sizeof(int)` bytes, so it is more compact. The file is not human readable.

We use `write` and `read`, which work with raw bytes: a `char*` and a size.

```cpp
int num{12345678};

std::ofstream out{"binary", std::ios::binary | std::ios::out};
out.write(reinterpret_cast<const char*>(&num), sizeof(num));
out.close();

std::ifstream in{"binary", std::ios::binary | std::ios::in};
in.read(reinterpret_cast<char*>(&num), sizeof(num));
```

The same works with a whole `struct`:

```cpp
struct Record {
    int id;
    char name[10];
};

Record r{1001, "Umar"};
out.write(reinterpret_cast<const char*>(&r), sizeof(Record));
```

> [!WARNING]
> To read a binary file we must know its exact structure. Also, this only makes sense for simple types: a struct with pointers or `std::string` would save the addresses, not the data.

## File position

Each stream has an internal pointer with the position of the next operation. By default it starts at the beginning of the file.

- Input stream → **get** pointer → `tellg()` / `seekg()`.
- Output stream → **put** pointer → `tellp()` / `seekp()`.

`tell` returns the current position (`-1` on failure). `seek` takes an offset and the point it starts from: `std::ios::beg`, `std::ios::cur` or `std::ios::end`.

```cpp
std::ifstream in{"test.txt"};
std::cout << in.tellg() << std::endl;   // 0
in.seekg(5, std::ios::cur);             // skip 5 characters

char ch{};
while (in.get(ch)) {
    std::cout << ch;
}
```

`put(ch)` and `get(ch)` write and read a single character.

## Copying a text file

```cpp
std::ifstream in{"source.txt"};
std::ofstream out{"copy.txt"};

std::string line;
while (std::getline(in, line)) {
    out << line << std::endl;
}
```

This only works for **text** files. To copy any kind of file we must open both in `binary` mode.

## Raw string literals

Inside a normal string, `\` starts an escape sequence (`\n`, `\t`). A raw string ignores them, which is useful for paths, HTML, XML or regular expressions.

```cpp
std::string path1{"C:\\temp\\newfile.txt"};   // normal: we escape every \
std::string path2{R"(C:\temp\newfile.txt)"};  // raw: written as it is
```

If the text contains `)"`, we add our own delimiter (up to 16 characters, no spaces, parentheses or backslashes):

```cpp
std::string msg{R"MSG(C++17 introduced the "filesystem" library)MSG"};
```

## Filesystem library (C++17)

Header `<filesystem>`, namespace `std::filesystem`. Before C++17 it was `<experimental/filesystem>`.

`path` represents a path and lets us inspect it.

```cpp
namespace fs = std::filesystem;

fs::path p{R"(e:/temp/file.txt)"};
if (p.has_filename()) {
    std::cout << p.filename() << std::endl;   // file.txt
}
for (const auto &part : p) {                  // each component of the path
    std::cout << part << std::endl;
}
```

> [!WARNING]
> `path` does not check that the file or directory exists. It is just a string with extra functions. Use `fs::exists(p)` for that.

`directory_iterator` goes through the content of a directory.

```cpp
for (const auto &entry : fs::directory_iterator{"e:/temp"}) {
    std::cout << entry.path() << std::endl;
}
```

`/` joins paths, and `current_path()` is the working directory:

```cpp
fs::path source = fs::current_path() / "io_copy.cpp";
```