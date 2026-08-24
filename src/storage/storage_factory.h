#pragma once

#include <memory>
#include <string_view>
#include "ibook_storage.h"
#include "csv_book_storage.h"
#include "json_book_storage.h"

/**
 * @brief Factory class for creating the appropriate storage provider based on file extension.
 */
class StorageFactory {
public:
    /**
     * @brief Instantiates a storage implementation (JSON or CSV) matching the file extension.
     * @param fileName The path or name of the storage file (e.g. "books.json" or "books.csv").
     * @return A unique_ptr to the instantiated IBookStorage.
     */
    [[nodiscard]] static IBookStorage& createFromFileName(std::string_view fileName) {
        if (fileName.ends_with(".json") || fileName.ends_with(".JSON")) {
            static JsonBookStorage jsonStorage;
            return jsonStorage;
        }

        // If not json then allback to CSV for .csv and all other formats
        static CsvBookStorage csvBookStorage;
        return csvBookStorage;
    }
};
