#pragma once

#include <optional>
#include <string>
#include <string_view>
#include "domain/book.h"

/**
 * @brief Factory class responsible for creating and validating Book instances.
 * 
 * Supports creating books from discrete arguments, CSV strings,
 * and handles automatic ID generation.
 */
class BookFactory {
private:
    int nextId{1}; ///< Counter for auto-incrementing book IDs

public:
    BookFactory() = default;
    explicit BookFactory(int startingId) noexcept : nextId(startingId) {}

    /**
     * @brief Creates a Book with a specific ID after validating all inputs.
     * @return An std::optional containing the Book if valid, or std::nullopt otherwise.
     */
    [[nodiscard]] static std::optional<Book> createBook(int id, 
                                                        Book::IsbnType isbn, 
                                                        std::string_view title, 
                                                        std::string_view author, 
                                                        int year, 
                                                        BookStatus status = BookStatus::Available);

    /**
     * @brief Creates a Book using an auto-incremented ID.
     * @return An std::optional containing the Book if valid, or std::nullopt otherwise.
     */
    [[nodiscard]] std::optional<Book> createBookWithAutoId(Book::IsbnType isbn, 
                                                           std::string_view title, 
                                                           std::string_view author, 
                                                           int year);

    /**
     * @brief Parses a single CSV line and constructs a Book object.
     * @param csvLine A CSV formatted string: "id,isbn,title,author,year,status"
     * @return An std::optional containing the parsed Book, or std::nullopt on failure.
     */
    [[nodiscard]] static std::optional<Book> createFromCsv(std::string_view csvLine);

    /**
     * @brief Serializes a Book object into a CSV formatted string line.
     * @param book The Book instance to serialize.
     * @return A comma-separated string representation.
     */
    [[nodiscard]] static std::string toCsv(const Book& book);

    /**
     * @brief Updates the next available ID if the loaded ID is higher.
     * @param currentMaxId The highest existing ID.
     */
    void updateNextId(int currentMaxId) noexcept;

    /**
     * @brief Gets the current next ID value.
     */
    [[nodiscard]] int getNextId() const noexcept { return nextId; }
};
