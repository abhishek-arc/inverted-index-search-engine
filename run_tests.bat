@echo off
REM Builds the project, runs unit tests and integration test suites.
cd /d "%~dp0"

call build.bat
if errorlevel 1 exit /b 1

unit_tests.exe
if errorlevel 1 (
    echo FAIL  unit_tests
    exit /b 1
)
echo PASS  unit_tests

for %%T in (assignment4 assignment5 full) do (
    search_engine.exe tests\%%T\actions.txt webpages > tests\%%T\actual_output.txt
    fc /W tests\%%T\expected_output.txt tests\%%T\actual_output.txt >nul
    if errorlevel 1 (
        echo FAIL  %%T
        fc /W tests\%%T\expected_output.txt tests\%%T\actual_output.txt
        exit /b 1
    ) else (
        echo PASS  %%T
    )
)
