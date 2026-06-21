# Media Library

A library catalog holding `Book`, `Audiobook`, and `Film` items. Shared behavior (checkout,
return, overdue tracking) lives in an abstract base `MediaItem`; behavior that differs by
type (late-fee policy, display format) is virtual. Search by title substring.

## Features

- **Three media types** — `Book` (title, author, pages), `Audiobook` (title, narrator, minutes), `Film` (title, director, minutes)
- **Checkout / return** — items track their due day; double-checkout throws; returning early is free
- **Overdue fees** — computed as days-late × a per-type daily rate (Book: 50¢, Audiobook: 100¢, Film: 200¢)
- **Case-insensitive title search** — `Library::search` returns non-owning pointers to all matching items
- **Polymorphic display** — `print` / `operator<<` dispatch to each type's override without any type checks
- **Input validation** — empty titles throw `std::invalid_argument`; operations on wrong state throw `std::runtime_error`

## Build

Requires CMake 3.16+ and a C++17 compiler.

```bash
cmake -B build
cmake --build build
```

### Run the demo

```bash
./build/media_library
```

### Run the tests

```bash
cmake --build build && ctest --test-dir build --output-on-failure
```
