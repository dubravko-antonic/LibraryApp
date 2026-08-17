#pragma once

#include "service/library_manager.h"
#include "factory/book_factory.h"
#include <string>

/**
 * @brief Application Controller managing the overall CLI lifecycle and interactive session.
 */
class LibraryApp {
private:
    LibraryManager manager;
    BookFactory factory;
    std::string dataFilePath{"library_data.json"};// json / csv
    bool isRunning{false};

    void showMainMenu() const;
    void processCommand(int choice);

    void handleDisplayAll() const;
    void handleAddBook();
    void handleSearch() const;
    void handleBorrowBook();
    void handleReturnBook();
    void handleDeleteBook();
    void handleSave() const;
    void handleLoad();

    void generateSampleBooksOnEmptyLibrary();

public:
    explicit LibraryApp(std::string_view storagePath = "library_data.csv");

    /**
     * @brief Starts the application lifecycle.
     */
    void start();
};
