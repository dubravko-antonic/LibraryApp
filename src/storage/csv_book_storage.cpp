#include "csv_book_storage.h"
#include "factory/book_factory.h"
#include <fstream>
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
            outFile << BookFactory::toCsv(book) << "\n";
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

        auto bookOpt = BookFactory::createFromCsv(line);
        if (bookOpt.has_value()) {
            loadedBooks.push_back(std::move(bookOpt.value()));
        }
    }

    return loadedBooks;
}
