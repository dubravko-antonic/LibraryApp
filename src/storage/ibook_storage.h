#pragma once

#include <vector>
#include <string_view>
#include "domain/book.h"

/**
 * @brief Abstract interface for persistent book storage.
 * 
 * Follows the Dependency Inversion Principle (DIP) to decouple 
 * the library business logic from the specific file storage format (CSV, JSON, SQLite, etc.).
 */
class IBookStorage {
public:
    virtual ~IBookStorage() = default;

    /**
     * @brief Saves a collection of books to a persistent destination.
     * @param books The vector of books to save.
     * @param destination The file path or connection string.
     * @return true if save operation succeeded, false otherwise.
     */
    virtual bool save(const std::vector<Book>& books, std::string_view destination) const = 0;

    /**
     * @brief Loads books from a persistent source.
     * @param source The file path or connection string.
     * @return A vector of loaded Book entities.
     */
    virtual std::vector<Book> load(std::string_view source) = 0;
};
