#include "service/library_manager.h"
#include "storage/csv_book_storage.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <filesystem>

LibraryManager::LibraryManager(IBookStorage& storageProvider)
: storage(storageProvider)
{

}

bool LibraryManager::containsIgnoreCase(std::string_view source, std::string_view query) noexcept {
    if (query.empty()) {
        return true;
    }
    if (source.length() < query.length()) {
        return false;
    }

    auto it = std::ranges::search(source, query, [](char a, char b) {
        return std::tolower(static_cast<unsigned char>(a)) == 
               std::tolower(static_cast<unsigned char>(b));
    });

    return !it.empty();
}

bool LibraryManager::addBook(const Book& book) {
    // Check for duplicate ID
    if (findById(book.getId()) != nullptr) {
        return false;
    }
    books.push_back(book);
    return true;
}

bool LibraryManager::removeBook(int id) {
    // iterate until book id matches
    auto it = std::ranges::find_if(books, [id](const Book& b){
        return b.getId() == id;
    });
    
    if(it != books.end())
    {
        books.erase(it);
        return true;
    }

    return false;
}

Book* LibraryManager::findById(int id) noexcept {
    // iterate until book id matches
    auto it = std::ranges::find_if(books, [id](const Book& b){
        return b.getId() == id;
    });

    if(it != books.end())
    {
        return &(*it);
    }

    return nullptr;
}

const Book* LibraryManager::findById(int id) const noexcept {
    auto it = std::ranges::find_if(books, [id](const Book& b) {
        return b.getId() == id;
    });
    return (it != books.end()) ? &(*it) : nullptr;
}

std::vector<Book> LibraryManager::findByTitle(std::string_view titleQuery) const {
    std::vector<Book> results;
    for (const auto& book : books) {
        if (containsIgnoreCase(book.getTitle(), titleQuery)) {
            results.push_back(book);
        }
    }
    return results;
}

std::vector<Book> LibraryManager::findByAuthor(std::string_view authorQuery) const {
    std::vector<Book> results;
    for (const auto& book : books) {
        if (containsIgnoreCase(book.getAuthor(), authorQuery)) {
            results.push_back(book);
        }
    }
    return results;
}

std::vector<Book> LibraryManager::findByIsbn(Book::IsbnType isbn) const {
    std::vector<Book> results;
    for (const auto& book : books) {
        if (book.getIsbn() == isbn) {
            results.push_back(book);
        }
    }
    return results;
}

std::vector<Book> LibraryManager::findByYear(int year) const {
    std::vector<Book> results;
    for (const auto& book : books) {
        if (book.getYear() == year) {
            results.push_back(book);
        }
    }
    return results;
}

bool LibraryManager::borrowBook(int id) {
    Book* book = findById(id);
    if (book == nullptr) {
        return false;
    }
    return book->borrowBook();
}

bool LibraryManager::returnBook(int id) {
    Book* book = findById(id);
    if (book == nullptr) {
        return false;
    }
    return book->returnBook();
}

int LibraryManager::getMaxId() const noexcept {
    int maxId = 0;
    for (const auto& book : books) {
        if (book.getId() > maxId) {
            maxId = book.getId();
        }
    }
    return maxId;
}

bool LibraryManager::saveToFile(std::string_view destination) const {
    return storage.save(books, destination);
}

bool LibraryManager::loadFromFile(std::string_view source) {
    if (!std::filesystem::exists(source)) {
        // TODO: error log: "no file " + source + " available"
        return false;
    }
    books = storage.load(source);
    return true;
}
