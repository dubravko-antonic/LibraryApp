#pragma once

#include <vector>
#include <memory>
#include <string_view>
#include "domain/book.h"
#include "storage/ibook_storage.h"

/**
 * @brief Manages the in-memory collection of books and library business logic.
 * 
 * Provides CRUD operations, multi-attribute searches (title, author, ISBN, year),
 * borrowing/returning workflows, and delegates persistence to an IBookStorage implementation.
 */
class LibraryManager {
private:
    std::vector<Book> books;
    std::unique_ptr<IBookStorage> storage;

    [[nodiscard]] static bool containsIgnoreCase(std::string_view source, std::string_view query) noexcept;

public:
    /**
     * @brief Constructs LibraryManager with an optional custom storage provider.
     * @param storageProvider Unique pointer to an IBookStorage instance (defaults to CsvBookStorage).
     */
    explicit LibraryManager(std::unique_ptr<IBookStorage> storageProvider = nullptr);

    /**
     * @brief Adds a new book to the library.
     * @param book The book instance to add.
     * @return true if added successfully, false if a book with the same ID already exists.
     */
    bool addBook(const Book& book);

    /**
     * @brief Removes a book by its unique ID.
     * @param id Unique library ID of the book.
     * @return true if a book was found and removed, false otherwise.
     */
    bool removeBook(int id);

    /**
     * @brief Finds a book by its unique ID.
     * @param id Unique library ID.
     * @return Pointer to the Book entity if found, nullptr otherwise.
     */
    [[nodiscard]] Book* findById(int id) noexcept;

    /**
     * @brief Finds a book by its unique ID (const overload).
     */
    [[nodiscard]] const Book* findById(int id) const noexcept;

    /**
     * @brief Searches for books by title (case-insensitive substring match).
     */
    [[nodiscard]] std::vector<Book> findByTitle(std::string_view titleQuery) const;

    /**
     * @brief Searches for books by author (case-insensitive substring match).
     */
    [[nodiscard]] std::vector<Book> findByAuthor(std::string_view authorQuery) const;

    /**
     * @brief Searches for books by ISBN.
     */
    [[nodiscard]] std::vector<Book> findByIsbn(Book::IsbnType isbn) const;

    /**
     * @brief Searches for books by publication year.
     */
    [[nodiscard]] std::vector<Book> findByYear(int year) const;

    /**
     * @brief Borrows a book by its ID.
     * @return true if successfully borrowed, false if book not found or already borrowed.
     */
    bool borrowBook(int id);

    /**
     * @brief Returns a borrowed book by its ID.
     * @return true if successfully returned, false if book not found or already available.
     */
    bool returnBook(int id);

    /**
     * @brief Returns a read-only reference to all books.
     */
    [[nodiscard]] const std::vector<Book>& getAllBooks() const noexcept { return books; }

    /**
     * @brief Gets total number of books in library.
     */
    [[nodiscard]] std::size_t getBookCount() const noexcept { return books.size(); }

    /**
     * @brief Finds the highest existing book ID (useful for synchronizing ID counters).
     */
    [[nodiscard]] int getMaxId() const noexcept;

    /**
     * @brief Saves current library state to a file.
     */
    bool saveToFile(std::string_view destination) const;

    /**
     * @brief Loads library state from a file.
     */
    bool loadFromFile(std::string_view source);
};
