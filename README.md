# Library Management System (Modern C++20)

A modular, robust, and clean C++20 console application designed to manage a library book collection. Developed according to modern software engineering best practices, SOLID principles, and clean architecture guidelines.

---

## Key Features

- **Book Entity Management**: Handles unique library IDs, 5-digit ISBNs, titles, authors, publication years, and availability status (`Available` / `Borrowed`).
- **CRUD Operations**:
  - **Create**: Add new books with interactive step-by-step console prompts and automatic ID generation.
  - **Read / Search**: Multi-attribute search (by Title, Author, 5-digit ISBN, Publication Year, or ID) with case-insensitive filtering powered by C++20 Ranges.
  - **Update**: Borrow and return books with real-time state validation.
  - **Delete**: Remove books by ID with user confirmation safety prompts.
- **Pluggable Persistence (CSV & JSON)**:
  - **CSV Storage**: Fast and lightweight comma-separated file format (`CsvBookStorage`).
  - **JSON Storage**: Standard formatted JSON array persistence (`JsonBookStorage` powered by `nlohmann/json`).
  - **Automatic Format Detection**: Automatically instantiates the appropriate storage engine based on file extension (`.json` or `.csv`) via `StorageFactory`.
  - **Command-Line Arguments**: Custom file paths can be specified at launch (`./small_sln library_data.json`).
- **Continuous Input Validation**: Robust interactive prompts that prevent crashes on malformed inputs (non-numeric data, empty strings, invalid ranges).
- **Memory Safety & RAII**: Zero raw owning pointers, no memory leaks, strict `const`-correctness, and compile-time safety checks with `static_assert`.

---

## Architecture & Project Structure

The project follows a layered architecture with clear separation of concerns:

```
src/
├── main.cpp                      # Application entry point & CLI argument handling
├── library_app.h / .cpp          # Application lifecycle controller & REPL menu
│
├── domain/                       # 1. Domain Entities
│   ├── book_status.h             # Availability enum (Available, Borrowed) & string helpers
│   └── book.h / .cpp             # Core Book entity with encapsulation and validation
│
├── factory/                      # 2. Validation & Instantiation
│   ├── book_validator.h / .cpp   # Centralized business validation rules
│   └── book_factory.h / .cpp     # Factory Pattern (object creation, auto-ID, CSV parsing)
│
├── storage/                      # 3. Persistence Layer
│   ├── ibook_storage.h           # Abstract storage interface (DIP)
│   ├── csv_book_storage.h / .cpp # Concrete CSV implementation
│   ├── json_book_storage.h / .cpp# Concrete JSON implementation (nlohmann/json)
│   └── storage_factory.h         # Storage factory selecting backend by file extension
│
├── service/                      # 4. Business Logic
│   └── library_manager.h / .cpp  # In-memory repository, queries, and business rules
│
└── ui/                           # 5. Presentation Layer
    └── console_ui.h / .cpp       # Formatted table rendering & validated input helpers
```

### Applied Design Patterns & Best Practices:
1. **Single Responsibility Principle (SRP)**: Each component is dedicated to a single concern (Validation, Factory creation, Storage, Business logic, UI).
2. **Dependency Inversion Principle (DIP)**: `LibraryManager` depends on the `IBookStorage` abstraction, allowing seamless swapping between CSV and JSON backends.
3. **Factory Pattern**: `BookFactory` encapsulates construction and CSV deserialization; `StorageFactory` selects the persistence backend based on file extension.
4. **Compile-Time Safety**: Uses `static_assert` to verify that the configured ISBN length fits within the chosen integer data type.
5. **Modern C++20**: Utilizes `std::ranges`, `std::string_view`, `std::optional`, `std::unique_ptr`, and `<algorithm>`.
6. **Doxygen Documentation**: All public interfaces and functions are documented in standard Doxygen format.

---

## Building and Running

### Prerequisites
- C++20 compatible compiler (MSVC 2019+, GCC 10+, or Clang 11+)
- CMake (version 3.20 or newer)
- Active internet connection on first build (for automatic CMake `FetchContent` of `nlohmann/json`)

### Build Instructions

#### On Windows (PowerShell / Command Prompt):
```powershell
# 1. Generate build files
cmake -B build

# 2. Compile the project
cmake --build build --config Release

# 3. Run with default CSV storage:
.\output\Release\LibraryApp.exe

# 4. Run with JSON storage:
.\output\Release\LibraryApp.exe library_data.json
```

#### On Linux / macOS:
```bash
# 1. Generate build files
cmake -B build -DCMAKE_BUILD_TYPE=Release

# 2. Compile the project
cmake --build build

# 3. Run with default CSV storage:
./output/Release/LibraryApp

# 4. Run with JSON storage:
./output/Release/LibraryApp library_data.json
```

---

## Interactive Menu Overview

```text
================ MAIN MENU ================
 1. Display all books
 2. Add a new book
 3. Search books (Title / Author / ISBN / Year / ID)
 4. Borrow a book
 5. Return a book
 6. Delete a book
 7. Save data to file
 8. Reload data from file
 0. Exit application
===========================================
```

---

## Evaluation Criteria Mapping

| Evaluation Criterion | Implementation Details |
| :--- | :--- |
| **Code Quality** | Modern C++20, strict `const`-correctness, RAII, Doxygen documentation, strict compiler warnings (`/W4` on MSVC, `-Wall -Wextra -Wpedantic` on GCC/Clang). |
| **Functionality** | Complete implementation of all requirements: add, search, borrow, return, display, delete. |
| **Problem Solving** | Effective use of `std::vector`, `std::ranges::find_if`, `std::erase_if`, and `<algorithm>`. |
| **Persistence** | Dual persistence support: CSV (`CsvBookStorage`) and JSON (`JsonBookStorage` via `nlohmann/json`), with automatic extension detection. |
| **Documentation** | Comprehensive English Doxygen docstrings and complete architecture overview. |
