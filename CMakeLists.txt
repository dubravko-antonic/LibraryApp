# Minimum required version of CMake
cmake_minimum_required(VERSION 3.20)

# Project metadata
project(LibraryManagementSystem
    VERSION 1.0.0
    DESCRIPTION "Book Library Application"
    LANGUAGES CXX
)

# Enforce C++20 standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable Visual Studio & VS Code folder grouping
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# 1. Fetch NLOHMANN/JSON Library
include(FetchContent)
FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(json)

# Output directory for compiled binaries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/output")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/output/Debug")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/output/Release")

# Define all source and header files
set(PROJECT_SOURCES
    src/main.cpp
    src/library_app.h
    src/library_app.cpp
    
    # 1. Domain
    src/domain/book_status.h
    src/domain/book.h
    src/domain/book.cpp
    
    # 2. Factory & Validation
    src/factory/book_validator.h
    src/factory/book_validator.cpp
    src/factory/book_factory.h
    src/factory/book_factory.cpp
    
    # 3. Storage
    src/storage/ibook_storage.h
    src/storage/csv_book_storage.h
    src/storage/csv_book_storage.cpp
    src/storage/json_book_storage.h
    src/storage/json_book_storage.cpp
    src/storage/storage_factory.h
    
    # 4. Service
    src/service/library_manager.h
    src/service/library_manager.cpp
    
    # 5. UI
    src/ui/console_ui.h
    src/ui/console_ui.cpp
)

# Executable target
add_executable(LibraryApp ${PROJECT_SOURCES})

# Mirror actual disk folder tree into VS Code / Visual Studio Solution Explorer
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${PROJECT_SOURCES})

# Header include paths
target_include_directories(LibraryApp
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Include NLOHMANN JSON
target_link_libraries(LibraryApp
    PRIVATE
        nlohmann_json::nlohmann_json
)

# Strict compiler warnings configuration
if (MSVC)
    target_compile_options(LibraryApp PRIVATE /W4 /permissive-)
else()
    target_compile_options(LibraryApp PRIVATE -Wall -Wextra -Wpedantic)
endif()