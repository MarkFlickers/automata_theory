#include "Automaton.hpp"
#include "FileIO.hpp"
#include "Lexer.hpp"
#include "Poliz.hpp"
#include "Variables.hpp"

#include <exception>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

void PrintLexemas(const std::vector<Lexema>& lexemas, const Variables& variables) {
    for (const Lexema lexema : lexemas) {
        std::cout << ' ';
        switch (lexema.GetType()) {
            case Lexema::Type::Number:
                std::cout << lexema.NumberValue();
                break;
            case Lexema::Type::Identifier:
                std::cout << variables.Name(lexema);
                break;
            case Lexema::Type::Symbol:
                std::cout << lexema.SymbolCode();
                break;
        }
    }
    std::cout << '\n';
}

void Run(const std::filesystem::path& path) {
    const std::string source = ReadSource(path);
    Automaton automaton;
    Variables variables;
    Lexer lexer(source, automaton, variables);

    auto assignment = lexer.ReadNext();
    if (!assignment) {
        throw std::runtime_error("В файле нет присваиваний");
    }
    for (; assignment; assignment = lexer.ReadNext()) {
        try {
            const auto poliz = BuildPoliz(assignment->infix, automaton);
            const auto value = EvaluatePoliz(poliz, automaton, variables);
            variables.Assign(assignment->target, value);

            std::cout << "Лексемы:";
            PrintLexemas(assignment->infix, variables);
            std::cout << "ПОЛИЗ:";
            PrintLexemas(poliz, variables);
            std::cout << "Результат: " << variables.Name(assignment->target) << " = " << value << "\n\n";
        } catch (const std::runtime_error& error) {
            throw std::runtime_error(SourceLocation(source, assignment->offset) + ": " + error.what());
        }
    }
}

}

#ifdef _WIN32
int wmain(int argc, wchar_t* argv[]) {
    // Широкие аргументы сохраняют кириллицу и другие символы в пути к файлу.
    SetConsoleOutputCP(CP_UTF8);
#else
int main(int argc, char* argv[]) {
#endif
    try {
        if (argc > 2) {
            throw std::runtime_error("Запуск: lab4 [путь к файлу с выражениями]");
        }
        const auto path = argc == 2 ? std::filesystem::path(argv[1]) : "expressions.txt";
        Run(path);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Ошибка. " << error.what() << '\n';
        return 1;
    }
}
