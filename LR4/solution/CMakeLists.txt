cmake_minimum_required(VERSION 3.20)

project(automata_lab4 LANGUAGES CXX)

add_executable(lab4
    src/Automaton.cpp
    src/FileIO.cpp
    src/Lexema.cpp
    src/Lexer.cpp
    src/Poliz.cpp
    src/Table.cpp
    src/Variables.cpp
    src/main.cpp
)

target_include_directories(lab4 PRIVATE include)
set_target_properties(lab4 PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

if(MSVC)
    target_compile_options(lab4 PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(lab4 PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(MINGW)
    # Статическая линковка исключает конфликт DLL разных версий GCC в PATH.
    target_link_options(lab4 PRIVATE -municode -static)
endif()

configure_file(expressions.txt expressions.txt COPYONLY)
