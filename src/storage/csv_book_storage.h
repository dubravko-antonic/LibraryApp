#pragma once

#include "ibook_storage.h"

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
};
