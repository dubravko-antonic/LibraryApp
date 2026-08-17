#pragma once

#include <string_view>
#include "domain/book.h"

/**
 * @brief Utility class providing static validation methods for book attributes.
 */
class BookValidator {
public:
    /**
     * @brief Validates if the given ID is positive.
     */
    [[nodiscard]] static bool isValidId(int id) noexcept;

    /**
     * @brief Validates if the ISBN has the required digit length.
     */
    [[nodiscard]] static bool isValidIsbn(Book::IsbnType isbn) noexcept;

    /**
     * @brief Validates if the title is non-empty.
     */
    [[nodiscard]] static bool isValidTitle(std::string_view title) noexcept;

    /**
     * @brief Validates if the author name is non-empty.
     */
    [[nodiscard]] static bool isValidAuthor(std::string_view author) noexcept;

    /**
     * @brief Validates if the publication year is within a valid historical range (e.g., 0 to 2100).
     */
    [[nodiscard]] static bool isValidYear(int year) noexcept;
};
