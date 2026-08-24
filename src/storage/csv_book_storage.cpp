#include "csv_book_storage.h"
#include "factory/book_factory.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool CsvBookStorage::save(const std::vector<Book>& books, std::string_view destination) const {
    
    try
    {
        std::ofstream outFile{std::string(destination)};
        if (!outFile.is_open()) {
            std::cerr << "[Storage Error] Unable to open file for writing: " << destination << "\n";
            return false;
        }

        // Write header line
        outFile << "id,isbn,title,author,year,status\n";

        // Write each book as a CSV line
        for (const auto& book : books) {
            outFile << CsvBookStorage::toCsv(book) << "\n";
        }

        return true;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    return false;
}


std::vector<Book> CsvBookStorage::load(std::string_view source) {
    std::vector<Book> loadedBooks;
    std::ifstream inFile{std::string(source)};
    if (!inFile.is_open()) {
        // File does not exist yet (first run) - return empty vector gracefully
        return loadedBooks;
    }

    std::string line;
    bool isFirstLine = true;

    while (std::getline(inFile, line)) {
        if (line.empty()) {
            continue;
        }

        // Skip CSV header if present
        if (isFirstLine) {
            isFirstLine = false;
            if (line.rfind("id,isbn", 0) == 0) {
                continue;
            }
        }

        auto bookOpt = CsvBookStorage::createFromCsv(line);
        if (bookOpt.has_value()) {
            loadedBooks.push_back(std::move(bookOpt.value()));
        }
    }

    return loadedBooks;
}

std::optional<Book> CsvBookStorage::createFromCsv(std::string_view csvLine) {
    if (csvLine.empty()) {
        return std::nullopt;
    }

    std::stringstream ss{std::string(csvLine)};
    std::string idStr, isbnStr, title, author, yearStr, statusStr;
    char SEPAR = ';';

    if (std::getline(ss, idStr, SEPAR) &&
        std::getline(ss, isbnStr, SEPAR) &&
        std::getline(ss, title, SEPAR) &&
        std::getline(ss, author, SEPAR) &&
        std::getline(ss, yearStr, SEPAR) &&
        std::getline(ss, statusStr, SEPAR)) 
    {
        try {
            int id = std::stoi(idStr);
            Book::IsbnType isbn = std::stoi(isbnStr);
            int year = std::stoi(yearStr);
            int statusInt = std::stoi(statusStr);
            auto status = (statusInt == 1) ? BookStatus::Borrowed : BookStatus::Available;

            return BookFactory::createBook(id, isbn, title, author, year, status);
        } catch (...) {
            return std::nullopt;
        }
    }

    return std::nullopt;
}

std::string CsvBookStorage::toCsv(const Book& book) {
    std::ostringstream oss;
    const std::string SEPAR = ";";
    oss << book.getId() << SEPAR
        << book.getIsbn() << SEPAR
        << book.getTitle() << SEPAR
        << book.getAuthor() << SEPAR
        << book.getYear() << SEPAR
        << static_cast<int>(book.getStatus());
    return oss.str();
}
