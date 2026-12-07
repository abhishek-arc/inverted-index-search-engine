@echo off
REM Builds search_engine.exe, unit_tests.exe, and benchmark.exe with g++ (MinGW / MSYS2).
cd /d "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
    echo g++ was not found on PATH.
    echo Install MinGW-w64 ^(e.g. via MSYS2^) or open this folder in VS Code / CLion and use CMakeLists.txt.
    exit /b 1
)

set CORE_SRCS=src\AVLTree.cpp src\InvertedPageIndex.cpp src\MyHashTable.cpp src\PageEntry.cpp src\PageIndex.cpp src\SearchEngine.cpp src\SearchResult.cpp src\TextUtils.cpp src\WordEntry.cpp
set CXXFLAGS=-std=c++17 -Wall -Wextra -Werror -O2 -Iinclude

g++ %CXXFLAGS% %CORE_SRCS% src\main.cpp -o search_engine.exe
if errorlevel 1 (
    echo Build FAILED: search_engine.exe
    exit /b 1
)

g++ %CXXFLAGS% %CORE_SRCS% tests\unit_tests.cpp -o unit_tests.exe
if errorlevel 1 (
    echo Build FAILED: unit_tests.exe
    exit /b 1
)

g++ %CXXFLAGS% %CORE_SRCS% tests\benchmark.cpp -o benchmark.exe
if errorlevel 1 (
    echo Build FAILED: benchmark.exe
    exit /b 1
)

echo Build OK: search_engine.exe, unit_tests.exe, benchmark.exe
