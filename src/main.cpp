/**
 * @file main.cpp
 * @brief Application entry point for the Library Management System.
 * 
 * Demonstrates clean architecture in Modern C++ (C++20) following
 * SOLID principles, RAII, and modular separation of concerns.
 */

#include "library_app.h"
#include <string>

int main(int argc, char* argv[]) {
    // Default storage file (CSV)
    std::string storagePath = "library_data.json";

    // If an argument is provided, use it (e.g. "library_data.json" or "my_books.csv")
    if (argc > 1) {
        storagePath = argv[1];
    }

    LibraryApp app{storagePath};
    app.start();

    return 0;
}