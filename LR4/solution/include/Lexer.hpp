#pragma once

#include "Automaton.hpp"
#include "Lexema.hpp"
#include "Variables.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

struct Assignment {
    Lexema target;
    std::vector<Lexema> infix;
    std::size_t offset;
};

std::string SourceLocation(std::string_view source, std::size_t offset);

class Lexer {
public:
    Lexer(std::string_view source, Automaton& automaton, Variables& variables);

    // Читает одно присваивание, включая ';'. Вызови снова для следующего.
    std::optional<Assignment> ReadNext();

private:
    void SkipWhitespace();

    std::string_view source_;
    Automaton& automaton_;
    Variables& variables_;
    std::size_t offset_ = 0;
};
