#pragma once

#include "ibook_storage.h"
#include <optional>

/**
 * @brief Concrete storage implementation that saves and loads books using CSV format.
 */
class CsvBookStorage : public IBookStorage {
public:
    CsvBookStorage() = default;

    /**
     * @brief Saves the collection of books into a CSV file.
     */
    bool save(const std::vector<Book>& books, std::string_view destination) const override;

    /**
     * @brief Loads books from a CSV file.
     */
    std::vector<Book> load(std::string_view source) override;

    /**
     * @brief Parses a single CSV line and constructs a Book object.
     * @param csvLine A CSV formatted string: "id,isbn,title,author,year,status"
     * @return An std::optional containing the parsed Book, or std::nullopt on failure.
     */
    [[nodiscard]] static std::optional<Book> createFromCsv(std::string_view csvLine);

    /**
     * @brief Serializes a Book object into a CSV formatted string line.
     * @param book The Book instance to serialize.
     * @return A comma-separated string representation.
     */
    [[nodiscard]] static std::string toCsv(const Book& book);
};
