#pragma once

#include <vector>
#include <string>
#include <string_view>
#include <functional>
#include "domain/book.h"

/**
 * @brief Utility class providing formatted console rendering and validated input helpers.
 */
class ConsoleUI {
public:
    /**
     * @brief Prompts user for text with continuous validation.
     */
    [[nodiscard]] static std::string promptText(std::string_view prompt, 
                                                std::function<bool(std::string_view)> validator, 
                                                std::string_view errorMsg);

    /**
     * @brief Prompts user for an integer with continuous validation.
     */
    [[nodiscard]] static int promptInt(std::string_view prompt, 
                                       std::function<bool(int)> validator, 
                                       std::string_view errorMsg);

    /**
     * @brief Renders a formatted tabular view of a list of books.
     */
    static void displayBooksTable(const std::vector<Book>& books);

    /**
     * @brief Displays details of a single book.
     */
    static void displaySingleBook(const Book& book);

    /**
     * @brief Pauses execution and prompts the user to press Enter to continue.
     */
    static void promptEnterToContinue();

    /**
     * @brief Prints a stylized section header.
     */
    static void printHeader(std::string_view title);
};
