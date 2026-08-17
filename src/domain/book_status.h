#pragma once

#include <string_view>

/**
 * @brief Represents the availability status of a book in the library.
 */
enum class BookStatus {
    Available = 0, ///< The book is available for borrowing.
    Borrowed = 1   ///< The book is currently borrowed.
};

/**
 * @brief Converts a BookStatus enum to a human-readable string.
 * @param status The BookStatus to convert.
 * @return A string representation ("Available" or "Borrowed").
 */
constexpr std::string_view bookStatusToString(BookStatus status) noexcept {
    switch (status) {
        case BookStatus::Available:
            return "Available";
        case BookStatus::Borrowed:
            return "Borrowed";
        default:
            return "Unknown";
    }
}
