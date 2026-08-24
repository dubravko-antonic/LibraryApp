#include "book_factory.h"
#include "book_validator.h"
#include <sstream>
#include <vector>

std::optional<Book> BookFactory::createBook(int id, 
                                            Book::IsbnType isbn, 
                                            std::string_view title, 
                                            std::string_view author, 
                                            int year, 
                                            BookStatus status) 
{
    if (!BookValidator::isValidId(id) ||
        !BookValidator::isValidIsbn(isbn) ||
        !BookValidator::isValidTitle(title) ||
        !BookValidator::isValidAuthor(author) ||
        !BookValidator::isValidYear(year)) 
    {
        return std::nullopt;
    }

    try {
        return Book(id, isbn, title, author, year, status);
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<Book> BookFactory::createBookWithAutoId(Book::IsbnType isbn, 
                                                     std::string_view title, 
                                                     std::string_view author, 
                                                     int year) 
{
    auto book = createBook(nextId, isbn, title, author, year, BookStatus::Available);
    if (book.has_value()) {
        ++nextId;
    }
    return book;
}


void BookFactory::updateNextId(int currentMaxId) noexcept {
    if (currentMaxId >= nextId) {
        nextId = currentMaxId + 1;
    }
}
