#include "book.h"
#include <stdexcept>
#include <string>

Book::Book(int id, 
           IsbnType isbn, 
           std::string_view title, 
           std::string_view author, 
           int year, 
           BookStatus status) 
{
    setId(id);
    setIsbn(isbn);
    setTitle(title);
    setAuthor(author);
    setYear(year);
    setStatus(status);
}

void Book::setId(int newId) {
    if (newId < 0) {
        throw std::invalid_argument("ID cannot be negative.");
    }
    id = newId;
}

void Book::setIsbn(IsbnType newIsbn) {
    if (newIsbn <= 0 || std::to_string(newIsbn).length() != static_cast<std::size_t>(ISBN_LENGTH)) {
        throw std::invalid_argument("ISBN must have exactly " + std::to_string(ISBN_LENGTH) + " digits.");
    }
    isbn = newIsbn;
}

void Book::setTitle(std::string_view newTitle) {
    if (newTitle.empty()) {
        throw std::invalid_argument("Title cannot be empty.");
    }
    title = std::string(newTitle);
}

void Book::setAuthor(std::string_view newAuthor) {
    if (newAuthor.empty()) {
        throw std::invalid_argument("Author cannot be empty.");
    }
    author = std::string(newAuthor);
}

void Book::setYear(int newYear) {
    if (newYear < 0) {
        throw std::invalid_argument("Year cannot be negative.");
    }
    year = newYear;
}

bool Book::borrowBook() noexcept {
    if (status == BookStatus::Borrowed) {
        return false; // Already borrowed
    }
    status = BookStatus::Borrowed;
    return true;
}

bool Book::returnBook() noexcept {
    if (status == BookStatus::Available) {
        return false; // Already available
    }
    status = BookStatus::Available;
    return true;
}