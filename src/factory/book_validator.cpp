#include "book_validator.h"
#include <string>

bool BookValidator::isValidId(int id) noexcept {
    return id > 0;
}

bool BookValidator::isValidIsbn(Book::IsbnType isbn) noexcept {
    if (isbn <= 0) {
        return false;
    }
    return std::to_string(isbn).length() == static_cast<std::size_t>(Book::ISBN_LENGTH);
}

bool BookValidator::isValidTitle(std::string_view title) noexcept {
    return !title.empty();
}

bool BookValidator::isValidAuthor(std::string_view author) noexcept {
    return !author.empty();
}

bool BookValidator::isValidYear(int year) noexcept {
    return year >= 0 && year <= 2100;
}
