cmake_minimum_required(VERSION 3.10)
project(SmallSearchEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CORE_SOURCES
    src/AVLTree.cpp
    src/InvertedPageIndex.cpp
    src/MyHashTable.cpp
    src/PageEntry.cpp
    src/PageIndex.cpp
    src/SearchEngine.cpp
    src/SearchResult.cpp
    src/TextUtils.cpp
    src/WordEntry.cpp
)

add_library(search_engine_core STATIC ${CORE_SOURCES})
target_include_directories(search_engine_core PUBLIC ${CMAKE_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(search_engine_core PRIVATE /W4 /WX)
else()
    target_compile_options(search_engine_core PRIVATE -Wall -Wextra -Werror)
endif()

add_executable(search_engine src/main.cpp)
target_link_libraries(search_engine PRIVATE search_engine_core)

add_executable(unit_tests tests/unit_tests.cpp)
target_link_libraries(unit_tests PRIVATE search_engine_core)

add_executable(benchmark tests/benchmark.cpp)
target_link_libraries(benchmark PRIVATE search_engine_core)

enable_testing()
add_test(NAME UnitTests COMMAND unit_tests)
