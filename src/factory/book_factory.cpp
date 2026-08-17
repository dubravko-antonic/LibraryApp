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

std::optional<Book> BookFactory::createFromCsv(std::string_view csvLine) {
    if (csvLine.empty()) {
        return std::nullopt;
    }

    std::stringstream ss{std::string(csvLine)};
    std::string idStr, isbnStr, title, author, yearStr, statusStr;

    if (std::getline(ss, idStr, ',') &&
        std::getline(ss, isbnStr, ',') &&
        std::getline(ss, title, ',') &&
        std::getline(ss, author, ',') &&
        std::getline(ss, yearStr, ',') &&
        std::getline(ss, statusStr, ',')) 
    {
        try {
            int id = std::stoi(idStr);
            Book::IsbnType isbn = std::stoi(isbnStr);
            int year = std::stoi(yearStr);
            int statusInt = std::stoi(statusStr);
            auto status = (statusInt == 1) ? BookStatus::Borrowed : BookStatus::Available;

            return createBook(id, isbn, title, author, year, status);
        } catch (...) {
            return std::nullopt;
        }
    }

    return std::nullopt;
}

std::string BookFactory::toCsv(const Book& book) {
    std::ostringstream oss;
    oss << book.getId() << ","
        << book.getIsbn() << ","
        << book.getTitle() << ","
        << book.getAuthor() << ","
        << book.getYear() << ","
        << static_cast<int>(book.getStatus());
    return oss.str();
}

void BookFactory::updateNextId(int currentMaxId) noexcept {
    if (currentMaxId >= nextId) {
        nextId = currentMaxId + 1;
    }
}
