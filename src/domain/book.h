#pragma once

#include <string>
#include <string_view>
#include <type_traits>
#include <cstdint>
#include "book_status.h"

/**
 * @brief Represents a Book entity within the Library Management System.
 * 
 * Encapsulates book attributes such as unique library ID, ISBN,
 * title, author, year of publication, and availability status.
 */
class Book {
public:
    using IsbnType = int; ///< Type alias for the ISBN number

    /// @brief Fixed required digit length for ISBN values
    static constexpr int ISBN_LENGTH = 5;

private:
    int id{0};
    IsbnType isbn{0};
    std::string title;
    std::string author;
    int year{0};
    BookStatus status{BookStatus::Available};

public:
    /**
     * @brief Constructs a new Book instance.
     * @param id Unique internal library identifier.
     * @param isbn International Standard Book Number (fixed 5-digit number).
     * @param title Title of the book.
     * @param author Author of the book.
     * @param year Publication year.
     * @param status Initial availability status (defaults to Available).
     */
    Book(int id, 
         IsbnType isbn, 
         std::string_view title, 
         std::string_view author, 
         int year, 
         BookStatus status = BookStatus::Available);

    // Getters
    [[nodiscard]] int getId() const noexcept { return id; }
    [[nodiscard]] IsbnType getIsbn() const noexcept { return isbn; }
    [[nodiscard]] std::string_view getTitle() const noexcept { return title; }
    [[nodiscard]] std::string_view getAuthor() const noexcept { return author; }
    [[nodiscard]] int getYear() const noexcept { return year; }
    [[nodiscard]] BookStatus getStatus() const noexcept { return status; }

    // Setters
    void setId(int newId);
    void setIsbn(IsbnType newIsbn);
    void setTitle(std::string_view newTitle);
    void setAuthor(std::string_view newAuthor);
    void setYear(int newYear);
    void setStatus(BookStatus newStatus) noexcept { status = newStatus; }

    /**
     * @brief Checks if the book is currently available for borrowing.
     * @return true if status is Available, false otherwise.
     */
    [[nodiscard]] bool isAvailable() const noexcept { return status == BookStatus::Available; }

    /**
     * @brief Borrows the book if it is currently available.
     * @return true if borrowing was successful, false if already borrowed.
     */
    bool borrowBook() noexcept;

    /**
     * @brief Returns a borrowed book back to the library.
     * @return true if return was successful, false if book was not borrowed.
     */
    bool returnBook() noexcept;

    // Compile-time assertion ensuring ISBN_LENGTH fits within the integer type
    static_assert(
        !(
            (std::is_same_v<IsbnType, std::int8_t> && ISBN_LENGTH >= 3) ||
            (std::is_same_v<IsbnType, std::uint8_t> && ISBN_LENGTH >= 3) ||
            (std::is_same_v<IsbnType, std::int16_t> && ISBN_LENGTH >= 5) ||
            (std::is_same_v<IsbnType, std::uint16_t> && ISBN_LENGTH >= 5) ||
            (std::is_same_v<IsbnType, std::int32_t> && ISBN_LENGTH >= 10) ||
            (std::is_same_v<IsbnType, int> && ISBN_LENGTH >= 10)
        ),
        "BUILD ERROR: ISBN length does not fit into 'IsbnType' data type."
    );
};