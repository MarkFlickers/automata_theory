#include "Lexer.hpp"

#include <cctype>
#include <stdexcept>
#include <utility>

namespace {

// Таблицы fs и fy из фазы 1. -1 обозначает запрещённый переход.
//                      S0  S1  S2  S3  S4  S5
const Table kTransitions({
    /* буква */       {  1,  1,  3,  3, -1, -1 },
    /* цифра */       { -1,  1,  4,  3,  4, -1 },
    /* = */           { -1,  2, -1, -1, -1, -1 },
    /* ( */           { -1, -1,  2, -1, -1, -1 },
    /* + - * / */     { -1, -1, -1,  2,  2,  2 },
    /* ) */           { -1, -1, -1,  5,  5,  5 },
    /* ; */           { -1, -1, -1,  0,  0,  0 },
});

const Table kOutputs({
    /* буква */       {  1,  1,  1,  1,  0,  0 },
    /* цифра */       {  0,  1,  4,  1,  4,  0 },
    /* = */           {  0,  2,  0,  0,  0,  0 },
    /* ( */           {  0,  0,  3,  0,  0,  0 },
    /* + - * / */     {  0,  0,  0,  5,  7,  3 },
    /* ) */           {  0,  0,  0,  5,  7,  3 },
    /* ; */           {  0,  0,  0,  6,  8,  9 },
});

int InputFor(char symbol) {
    if ((symbol >= 'a' && symbol <= 'z') || (symbol >= 'A' && symbol <= 'Z')) {
        return 0;
    }
    if (symbol >= '0' && symbol <= '9') {
        return 1;
    }
    switch (symbol) {
        case '=': return 2;
        case '(': return 3;
        case '+': case '-': case '*': case '/': return 4;
        case ')': return 5;
        case ';': return 6;
        default: return -1;
    }
}

}

std::string SourceLocation(std::string_view source, std::size_t offset) {
    std::size_t line = 1;
    std::size_t column = 1;
    for (std::size_t i = 0; i < offset; ++i) {
        if (source[i] == '\n') {
            ++line;
            column = 1;
        } else {
            ++column;
        }
    }
    return "Строка " + std::to_string(line) + ", столбец " + std::to_string(column);
}

Lexer::Lexer(std::string_view source, Automaton& automaton, Variables& variables)
    : source_(source), automaton_(automaton), variables_(variables) {}

void Lexer::SkipWhitespace() {
    while (offset_ < source_.size() &&
           std::isspace(static_cast<unsigned char>(source_[offset_]))) {
        ++offset_;
    }
}

std::optional<Assignment> Lexer::ReadNext() {
    SkipWhitespace();
    if (offset_ == source_.size()) {
        return std::nullopt;
    }

    const std::size_t start = offset_;
    automaton_.Reset(kTransitions, kOutputs);

    std::optional<Lexema> target;
    std::vector<Lexema> infix;
    std::string name;
    std::int64_t number = 0;
    int previousAction = 0;

    while (offset_ < source_.size()) {
        const std::size_t beforeWhitespace = offset_;
        SkipWhitespace();
        if (offset_ == source_.size()) {
            break;
        }

        const char symbol = source_[offset_];
        const int input = InputFor(symbol);
        if (input < 0) {
            throw std::runtime_error(SourceLocation(source_, offset_) + ": неизвестный символ");
        }
        const int action = automaton_.Step(input);
        if (action == 0) {
            throw std::runtime_error(SourceLocation(source_, offset_) +
                                     ": неожиданный символ '" + symbol + "'");
        }

        // Пробел между лексемами допустим. Имя и число читаются слитно.
        if (offset_ != beforeWhitespace && action == previousAction &&
            (action == 1 || action == 4)) {
            throw std::runtime_error(SourceLocation(source_, offset_) +
                                     ": пробел внутри имени или числа");
        }

        switch (action) {
            case 1:
                name += symbol;
                break;
            case 2:
                target = variables_.Intern(name);
                name.clear();
                break;
            case 4:
                number = number * 10 + (symbol - '0');
                if (number > Lexema::MaxNumber) {
                    throw std::runtime_error(SourceLocation(source_, offset_) +
                                             ": слишком большое число (максимум " +
                                             std::to_string(Lexema::MaxNumber) + ")");
                }
                break;
            case 5:
            case 6:
                infix.push_back(variables_.Intern(name));
                name.clear();
                break;
            case 7:
            case 8:
                infix.push_back(Lexema::Number(number));
                number = 0;
                break;
        }

        // y3 и y9 записывают только символ, а y5...y8 ещё и готовый операнд.
        if (action == 3 || action >= 5) {
            infix.push_back(Lexema::Symbol(symbol));
        }
        previousAction = action;
        ++offset_;

        if (symbol == ';') {
            return Assignment{*target, std::move(infix), start};
        }
    }

    throw std::runtime_error(SourceLocation(source_, offset_) +
                             ": незавершённое присваивание, ожидается ';'");
}
