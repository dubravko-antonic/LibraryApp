#include "storage/json_book_storage.h"
#include "domain/book.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>

using json = nlohmann::json;

bool JsonBookStorage::save(const std::vector<Book>& books, std::string_view destination) const {
    std::ofstream outFile{std::string(destination)};
    if (!outFile.is_open()) {
        std::cerr << "[JSON Storage Error] Unable to open file for writing: " << destination << "\n";
        return false;
    }

    json jsonArray = json::array();

    for (const auto& b : books) {
        json j;
        j["id"] = b.getId();
        j["isbn"] = b.getIsbn();
        j["title"] = std::string(b.getTitle());
        j["author"] = std::string(b.getAuthor());
        j["year"] = b.getYear();
        j["status"] = static_cast<int>(b.getStatus());

        jsonArray.push_back(j);
    }

    // Lijepo formatiran JSON s uvučenim razmacima (indent = 4)
    outFile << jsonArray.dump(4);
    return true;
}

std::vector<Book> JsonBookStorage::load(std::string_view source) {
    std::vector<Book> loadedBooks;
    std::ifstream inFile{std::string(source)};
    if (!inFile.is_open()) {
        return loadedBooks; // Datoteka još ne postoji
    }

    try {
        json jsonArray;
        inFile >> jsonArray;

        for (const auto& item : jsonArray) {
            int id = item.at("id").get<int>();
            int isbn = item.at("isbn").get<int>();
            std::string title = item.at("title").get<std::string>();
            std::string author = item.at("author").get<std::string>();
            int year = item.at("year").get<int>();
            auto status = static_cast<BookStatus>(item.at("status").get<int>());

            loadedBooks.emplace_back(id, isbn, title, author, year, status);
        }
    } catch (const std::exception& e) {
        std::cerr << "[JSON Load Error] Failed to parse JSON: " << e.what() << "\n";
    }

    return loadedBooks;
}