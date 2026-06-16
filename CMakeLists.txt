cmake_minimum_required(VERSION 3.14)
project(SmartSearch VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)

include(FetchContent)
FetchContent_Declare(
  nlohmann_json
  URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp
  DOWNLOAD_NO_EXTRACT TRUE
  SOURCE_DIR ${CMAKE_BINARY_DIR}/include/nlohmann
)
FetchContent_MakeAvailable(nlohmann_json)

set(SOURCES
    src/main.cpp
    src/Trie.cpp
    src/AISuggester.cpp
)

add_executable(smart-search ${SOURCES})

target_include_directories(smart-search PRIVATE
    include
    ${CMAKE_BINARY_DIR}/include
    ${CURL_INCLUDE_DIRS}
)

target_link_libraries(smart-search PRIVATE ${CURL_LIBRARIES})
target_compile_options(smart-search PRIVATE -Wall -Wextra -O2)
