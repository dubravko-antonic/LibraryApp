/**
 * @file main.cpp
 * @brief Application entry point for the Library Management System.
 * 
 * Demonstrates clean architecture in Modern C++ (C++20) following
 * SOLID principles, RAII, and modular separation of concerns.
 */

#include "library_app.h"
#include <string>
#include <iostream>

std::string get_data_path(int argc, char* argv[]);


int main(int argc, char* argv[]) {  

    auto dataPath = get_data_path(argc, argv);
    LibraryApp app(dataPath);
    app.start();

    return 0;
}

bool contains_string(std::string* array, std::string search_string){
    for(int i=0; i< array->size(); i++)
    {
        if(array[i] == search_string)
        {
            return true;
        }
    }

    return false;
}



std::string get_data_path(int argc, char* argv[])
{
    std::string dataPath = "library_data.json";

    std::cout << std::endl << std::endl;
    if(argc > 1){
        dataPath = argv[1];
    }
    
    std::cout << std::endl;
    return dataPath;
}