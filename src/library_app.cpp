#include "library_app.h"
#include "ui/console_ui.h"
#include "factory/book_validator.h"
#include <iostream>
#include <limits>
#include <filesystem> 
#include "storage/storage_factory.h"

LibraryApp::LibraryApp(std::string_view storagePath) 
    : manager(StorageFactory::createFromFileName(storagePath)),
      dataFilePath(storagePath) 
{
    // auto bookFromFile = StorageFactory::createFromFileName(storagePath);
    // manager = LibraryManager(bookFromFile);
}

void LibraryApp::start() {
    std::cout << "===================================================\n";
    std::cout << "         BOOK LIBRARY MANAGEMENT SYSTEM       v1.1 \n";
    std::cout << "===================================================\n";

    // 1. Load existing data from file
    if(std::filesystem::exists(dataFilePath)){
        manager.loadFromFile(dataFilePath);        
    }

    if (manager.getBookCount() > 0) {
        std::cout << " Loaded " << manager.getBookCount() << " book(s) from '" << dataFilePath << "'.\n";
        factory.updateNextId(manager.getMaxId());
    } else {
        std::cout << " Starting with a clean library collection.\n";
        generateSampleBooksOnEmptyLibrary();
    }

    isRunning = true;

    // 2. Main REPL loop
    while (isRunning) {
        showMainMenu();

        int choice = 0;
        std::cout << "Select an option [0-8]: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << " [Error] Please enter a valid number.\n";
            continue;
        }

        // Consume remaining newline
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        processCommand(choice);
    }

    // 3. Auto-save upon exit
    if (manager.saveToFile(dataFilePath)) {
        std::cout << "\n All library records have been auto-saved to '" << dataFilePath << "'.\n";
    }
    std::cout << " Thank you for using the Library Management System. Goodbye!\n";
}

void LibraryApp::showMainMenu() const {
    std::cout << "\n================ MAIN MENU ================\n";
    std::cout << " 1. Display all books\n";
    std::cout << " 2. Add a new book\n";
    std::cout << " 3. Search books (Title / Author / ISBN / Year)\n";
    std::cout << " 4. Borrow a book\n";
    std::cout << " 5. Return a book\n";
    std::cout << " 6. Delete a book\n";
    std::cout << " 7. Save data to file\n";
    std::cout << " 8. Reload data from file\n";
    std::cout << " 0. Exit application\n";
    std::cout << "===========================================\n";
}

void LibraryApp::processCommand(int choice) {
    switch (choice) {
        case 1:
            handleDisplayAll();
            break;
        case 2:
            handleAddBook();
            break;
        case 3:
            handleSearch();
            break;
        case 4:
            handleBorrowBook();
            break;
        case 5:
            handleReturnBook();
            break;
        case 6:
            handleDeleteBook();
            break;
        case 7:
            handleSave();
            break;
        case 8:
            handleLoad();
            break;
        case 0:
            isRunning = false;
            break;
        default:
            std::cout << " [!] Invalid option. Please select between 0 and 8.\n";
            break;
    }
}

void LibraryApp::handleDisplayAll() const {
    ConsoleUI::printHeader("ALL BOOKS IN LIBRARY");
    ConsoleUI::displayBooksTable(manager.getAllBooks());
    ConsoleUI::promptEnterToContinue();
}

void LibraryApp::handleAddBook() {
    ConsoleUI::printHeader("ADD NEW BOOK");

    std::string title = ConsoleUI::promptText(
        "Enter title: ",
        BookValidator::isValidTitle,
        "Title cannot be empty."
    );

    std::string author = ConsoleUI::promptText(
        "Enter author: ",
        BookValidator::isValidAuthor,
        "Author name cannot be empty."
    );

    int isbn = ConsoleUI::promptInt(
        "Enter ISBN (5-digit number): ",
        BookValidator::isValidIsbn,
        "ISBN must be a positive 5-digit number."
    );

    int year = ConsoleUI::promptInt(
        "Enter publication year (e.g. 1965): ",
        BookValidator::isValidYear,
        "Year must be between 0 and 2100."
    );

    auto newBook = factory.createBookWithAutoId(isbn, title, author, year);
    if (newBook.has_value()) {
        if (manager.addBook(newBook.value())) {
            std::cout << "\n Book successfully added to library with ID #" << newBook->getId() << "!\n";
            ConsoleUI::displaySingleBook(newBook.value());
        } else {
            std::cout << "\n [Error] Could not add book (duplicate ID encountered).\n";
        }
    } else {
        std::cout << "\n [Error] Factory failed to create the book.\n";
    }

    ConsoleUI::promptEnterToContinue();
}

void LibraryApp::handleSearch() const {
    ConsoleUI::printHeader("SEARCH BOOKS");
    std::cout << " 1. Search by Title\n";
    std::cout << " 2. Search by Author\n";
    std::cout << " 3. Search by ISBN\n";
    std::cout << " 4. Search by Publication Year\n";
    std::cout << " 5. Find by ID\n";
    std::cout << " 0. Cancel\n";

    int searchChoice = ConsoleUI::promptInt(
        "Select search criterion [0-5]: ",
        [](int c) { return c >= 0 && c <= 5; },
        "Please enter a number between 0 and 5."
    );

    if (searchChoice == 0) {
        return;
    }

    std::vector<Book> results;

    switch (searchChoice) {
        case 1: {
            std::string query = ConsoleUI::promptText(
                "Enter title search keyword: ",
                [](std::string_view s) { return !s.empty(); },
                "Keyword cannot be empty."
            );
            results = manager.findByTitle(query);
            break;
        }
        case 2: {
            std::string query = ConsoleUI::promptText(
                "Enter author search keyword: ",
                [](std::string_view s) { return !s.empty(); },
                "Keyword cannot be empty."
            );
            results = manager.findByAuthor(query);
            break;
        }
        case 3: {
            int isbn = ConsoleUI::promptInt(
                "Enter 5-digit ISBN: ",
                BookValidator::isValidIsbn,
                "Must be a 5-digit number."
            );
            results = manager.findByIsbn(isbn);
            break;
        }
        case 4: {
            int year = ConsoleUI::promptInt(
                "Enter year: ",
                BookValidator::isValidYear,
                "Invalid year."
            );
            results = manager.findByYear(year);
            break;
        }
        case 5: {
            int id = ConsoleUI::promptInt(
                "Enter Book ID: ",
                BookValidator::isValidId,
                "ID must be positive."
            );
            const Book* found = manager.findById(id);
            if (found != nullptr) {
                results.push_back(*found);
            }
            break;
        }
    }

    std::cout << "\n--- Search Results ---";
    ConsoleUI::displayBooksTable(results);
    ConsoleUI::promptEnterToContinue();
}

void LibraryApp::handleBorrowBook() {
    ConsoleUI::printHeader("BORROW A BOOK");

    int id = ConsoleUI::promptInt(
        "Enter ID of the book to borrow: ",
        BookValidator::isValidId,
        "ID must be positive."
    );

    Book* book = manager.findById(id);
    if (book == nullptr) {
        std::cout << " [Error] Book with ID #" << id << " was not found.\n";
    } else if (!book->isAvailable()) {
        std::cout << " [!] Book '" << book->getTitle() << "' is already borrowed.\n";
    } else {
        book->borrowBook();
        std::cout << " Success! Book '" << book->getTitle() << "' is now marked as BORROWED.\n";
    }

    ConsoleUI::promptEnterToContinue();
}

void LibraryApp::handleReturnBook() {
    ConsoleUI::printHeader("RETURN A BOOK");

    int id = ConsoleUI::promptInt(
        "Enter ID of the book to return: ",
        BookValidator::isValidId,
        "ID must be positive."
    );

    Book* book = manager.findById(id);
    if (book == nullptr) {
        std::cout << " [Error] Book with ID #" << id << " was not found.\n";
    } else if (book->isAvailable()) {
        std::cout << " [!] Book '" << book->getTitle() << "' was not borrowed (it is already available).\n";
    } else {
        book->returnBook();
        std::cout << " Success! Book '" << book->getTitle() << "' is now marked as AVAILABLE.\n";
    }

    ConsoleUI::promptEnterToContinue();
}

void LibraryApp::handleDeleteBook() {
    ConsoleUI::printHeader("DELETE A BOOK");

    int id = ConsoleUI::promptInt(
        "Enter ID of the book to delete: ",
        BookValidator::isValidId,
        "ID must be positive."
    );

    const Book* book = manager.findById(id);
    if (book == nullptr) {
        std::cout << " [Error] Book with ID #" << id << " was not found.\n";
    } else {
        ConsoleUI::displaySingleBook(*book);
        std::string confirm = ConsoleUI::promptText(
            "Are you sure you want to delete this book? (yes/no): ",
            [](std::string_view s) { return s == "yes" || s == "no" || s == "y" || s == "n"; },
            "Please enter 'yes' or 'no'."
        );

        if (confirm == "yes" || confirm == "y") {
            if (manager.removeBook(id)) {
                std::cout << " Book #" << id << " has been deleted.\n";
            }
        } else {
            std::cout << " Deletion canceled.\n";
        }
    }

    ConsoleUI::promptEnterToContinue();
}

void LibraryApp::handleSave() const {
    ConsoleUI::printHeader("SAVE DATA TO FILE");
    if (manager.saveToFile(dataFilePath)) {
        std::cout << " Successfully saved " << manager.getBookCount() << " book(s) to '" << dataFilePath << "'.\n";
    } else {
        std::cout << " [Error] Failed to save data.\n";
    }
    ConsoleUI::promptEnterToContinue();
}

void LibraryApp::handleLoad() {
    ConsoleUI::printHeader("RELOAD DATA FROM FILE");
    if (manager.loadFromFile(dataFilePath)) {
        factory.updateNextId(manager.getMaxId());
        std::cout << " Successfully loaded " << manager.getBookCount() << " book(s) from '" << dataFilePath << "'.\n";
    } else {
        std::cout << " [Error] Failed to load data.\n";
    }
    ConsoleUI::promptEnterToContinue();
}

void LibraryApp::generateSampleBooksOnEmptyLibrary() {
    if (manager.getBookCount() == 0) {
        auto b1 = factory.createBookWithAutoId(10101, "Programming Windows","Charles Petzold",2002);
        auto b2 = factory.createBookWithAutoId(20202, "ATmega8515", "Atmel", 2002);
        auto b3 = factory.createBookWithAutoId(30303, "Ender's Game", "Orson Scott Card", 1985);
        auto b4 = factory.createBookWithAutoId(40404, "Battlefield Earth","L. Ron Hubbard",1982);
        auto b5 = factory.createBookWithAutoId(50505, "Dune I", "Frank Herbert", 1965);

        if (b1) manager.addBook(*b1);
        if (b2) manager.addBook(*b2);
        if (b3) manager.addBook(*b3);
        if (b4) manager.addBook(*b4);
        if (b5) manager.addBook(*b5);

        // Add more Dune
        auto b = factory.createBookWithAutoId(50506, "Dune II", "Frank Herbert", 1966);
        if (b) manager.addBook(*b);
        b = factory.createBookWithAutoId(50507, "Dune III", "Frank Herbert", 1967);
        if (b) manager.addBook(*b);
        b = factory.createBookWithAutoId(50508, "Dune IV", "Frank Herbert", 1968);
        if (b) manager.addBook(*b);

        std::cout << " Random books added " << manager.getBookCount() << " books.\n";
    }
}
