#include "ui/console_ui.h"
#include <iostream>
#include <iomanip>
#include <limits>

std::string ConsoleUI::promptText(std::string_view prompt, 
                                  std::function<bool(std::string_view)> validator, 
                                  std::string_view errorMsg) 
{
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);

        // Trim leading and trailing whitespaces
        const auto first = input.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            input.clear();
        } else {
            const auto last = input.find_last_not_of(" \t\r\n");
            input = input.substr(first, (last - first + 1));
        }

        if (validator(input)) {
            return input;
        }
        std::cout << " [Error] " << errorMsg << "\n";
    }
}

int ConsoleUI::promptInt(std::string_view prompt, 
                         std::function<bool(int)> validator, 
                         std::string_view errorMsg) 
{
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);

        try {
            std::size_t pos = 0;
            int value = std::stoi(input, &pos);
            // Ensure whole string was consumed as integer
            if (pos == input.length() && validator(value)) {
                return value;
            }
        } catch (...) {
            // Failed conversion
        }

        std::cout << " [Error] " << errorMsg << "\n";
    }
}

void ConsoleUI::displayBooksTable(const std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "\n (No books found in the collection)\n";
        return;
    }

    std::cout << "\n"
              << std::left
              << std::setw(6)  << "ID"
              << std::setw(8)  << "ISBN"
              << std::setw(28) << "Title"
              << std::setw(22) << "Author"
              << std::setw(8)  << "Year"
              << std::setw(12) << "Status"
              << "\n";

    std::cout << std::string(84, '-') << "\n";

    for (const auto& book : books) {
        // Truncate strings if too long for clean table rendering
        std::string title = std::string(book.getTitle());
        if (title.length() > 25) {
            title = title.substr(0, 22) + "...";
        }

        std::string author = std::string(book.getAuthor());
        if (author.length() > 19) {
            author = author.substr(0, 16) + "...";
        }

        std::cout << std::left
                  << std::setw(6)  << book.getId()
                  << std::setw(8)  << book.getIsbn()
                  << std::setw(28) << title
                  << std::setw(22) << author
                  << std::setw(8)  << book.getYear()
                  << std::setw(12) << bookStatusToString(book.getStatus())
                  << "\n";
    }
    std::cout << std::string(84, '-') << "\n";
    std::cout << " Total: " << books.size() << " book(s)\n";
}

void ConsoleUI::displaySingleBook(const Book& book) {
    std::cout << "\n----------------------------------------\n";
    std::cout << " Book Details:\n";
    std::cout << "  ID:     " << book.getId() << "\n";
    std::cout << "  ISBN:   " << book.getIsbn() << "\n";
    std::cout << "  Title:  " << book.getTitle() << "\n";
    std::cout << "  Author: " << book.getAuthor() << "\n";
    std::cout << "  Year:   " << book.getYear() << "\n";
    std::cout << "  Status: " << bookStatusToString(book.getStatus()) << "\n";
    std::cout << "----------------------------------------\n";
}

void ConsoleUI::promptEnterToContinue() {
    std::cout << "\nPress Enter to continue...";
    std::string line;
    std::getline(std::cin, line);
}

void ConsoleUI::printHeader(std::string_view title) {
    std::cout << "\n=== " << title << " ===\n";
}
