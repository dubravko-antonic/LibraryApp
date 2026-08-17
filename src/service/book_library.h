#include <string>
#include <vector>

#include "book.h"

#ifndef BOOK_LIBRARY_H
#define BOOK_LIBRARY_H

class BookLibrary
{        
    private:
    std::vector<Book> Books;

    public:
    BookLibrary();
    
    bool Add(Book&);
    bool Remove(Book&);
    bool Update(Book&);
    Book* FindById(int);
    std::vector<Book> FindByAuthor(std::string);
    std::vector<Book> FindByTitle(std::string);
    std::vector<Book> FindByYear(int);

    
    // IDEAS
    /*
    # Refine search results

    std::vector<Book> RefineSearchByAuthor(std::vector<Book>);
    std::vector<Book> RefineSearchByTitle(std::vector<Book>);
    std::vector<Book> RefineSearchByYear(int);
    
    # Print Result into file
    bool PrintResultIntoFile(std::string, std::vector<Book>);
    
    */
    
};

#endif