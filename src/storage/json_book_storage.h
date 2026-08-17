#include "ibook_storage.h"


#ifndef JSON_BOOK_STORAGE
#define JSON_BOOK_STORAGE


/**
 * @brief Concrete storage implementation that saves and loads books using CSV format.
 */
class JsonBookStorage : public IBookStorage {
public:
    JsonBookStorage() = default;

    /**
     * @brief Saves the collection of books into a Json file.
     */
    bool save(const std::vector<Book>& books, std::string_view destination) const override;

    /**
     * @brief Loads books from a Json file.
     */
    std::vector<Book> load(std::string_view source) override;
};

#endif