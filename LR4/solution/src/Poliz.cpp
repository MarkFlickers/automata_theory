#include "Poliz.hpp"

#include <stack>
#include <stdexcept>

namespace {

// Строки x1...x5, столбцы S0 и S1. S1 означает, что оператор уже сняли,
// но входная лексема осталась на месте. x4/x5 нужны и в S0, если снимать нечего.
const Table kBuildTransitions({
    { 0, -1 }, // x1: операнд
    { 0,  0 }, // x2: положить символ в стек
    { 1,  1 }, // x3: снять оператор, сохранив позицию на входе
    { 0,  0 }, // x4: закрыть скобку
    { 0,  0 }, // x5: закончить преобразование
});

const Table kBuildOutputs({
    { 1, 0 },
    { 2, 2 },
    { 3, 3 },
    { 4, 4 },
    { 5, 5 },
});

// В фазе 3 состояние всегда S0. Выход зависит только от текущей лексемы.
const Table kEvalTransitions({{0}, {0}, {0}});
const Table kEvalOutputs({{1}, {2}, {3}});

int OperationRank(char symbol) {
    switch (symbol) {
        case '+': case '-': return 1;
        case '*': case '/': return 2;
        default: throw std::logic_error("Неизвестный арифметический оператор");
    }
}

int TapeRank(char symbol) {
    switch (symbol) {
        case '(': return 3;
        case ')': return 0;
        case ';': return -1;
        default: return OperationRank(symbol);
    }
}

int StackRank(char symbol) {
    switch (symbol) {
        case '(': return -1;
        case '@': return -2;
        default: return OperationRank(symbol);
    }
}

int BuildInput(Lexema current, Lexema top) {
    if (current.GetType() != Lexema::Type::Symbol) {
        return 0; // x1
    }

    const char incoming = current.SymbolCode();
    const char stacked = top.SymbolCode();
    if (incoming == ';' && stacked == '(') {
        throw std::runtime_error("Пропущена закрывающая скобка ')'");
    }
    if (incoming == ')' && stacked == '@') {
        throw std::runtime_error("Лишняя закрывающая скобка ')'");
    }
    if (TapeRank(incoming) <= StackRank(stacked)) {
        return 2; // x3
    }
    if (incoming == ')') {
        return 3; // x4
    }
    if (incoming == ';') {
        return 4; // x5
    }
    return 1; // x2
}

std::int64_t TakeValue(std::stack<Lexema>& operands, const Variables& variables) {
    const Lexema operand = operands.top();
    operands.pop();
    if (operand.GetType() == Lexema::Type::Identifier) {
        return variables.Value(operand);
    }
    return operand.NumberValue();
}

std::int64_t Calculate(char operation, std::int64_t left, std::int64_t right) {
    switch (operation) {
        case '+': return left + right;
        case '-': return left - right;
        case '*': return left * right;
        case '/':
            if (right == 0) {
                throw std::runtime_error("Деление на ноль");
            }
            return left / right;
        default: throw std::logic_error("Неизвестный арифметический оператор");
    }
}

}

std::vector<Lexema> BuildPoliz(const std::vector<Lexema>& infix, Automaton& automaton) {
    automaton.Reset(kBuildTransitions, kBuildOutputs);
    std::stack<Lexema> operators;
    operators.push(Lexema::Symbol('@'));
    std::vector<Lexema> poliz;

    std::size_t position = 0;
    while (position < infix.size()) {
        const Lexema current = infix[position];
        switch (automaton.Step(BuildInput(current, operators.top()))) {
            case 1:
                poliz.push_back(current);
                ++position;
                break;
            case 2:
                operators.push(current);
                ++position;
                break;
            case 3:
                // Сравним ту же лексему с новой вершиной на следующем шаге.
                poliz.push_back(operators.top());
                operators.pop();
                break;
            case 4:
                operators.pop();
                ++position;
                break;
            case 5:
                if (position + 1 != infix.size()) {
                    throw std::runtime_error("Лишние лексемы после ';'");
                }
                poliz.push_back(current);
                return poliz;
            default:
                throw std::logic_error("Недопустимый вход при построении ПОЛИЗ");
        }
    }
    throw std::runtime_error("В массиве лексем отсутствует ';'");
}

std::int32_t EvaluatePoliz(const std::vector<Lexema>& poliz, Automaton& automaton,
                           const Variables& variables) {
    automaton.Reset(kEvalTransitions, kEvalOutputs);
    std::stack<Lexema> operands;
    operands.push(Lexema::Symbol('@'));

    for (std::size_t position = 0; position < poliz.size(); ++position) {
        const Lexema current = poliz[position];
        int input = 0; // операнд
        if (current.GetType() == Lexema::Type::Symbol) {
            input = current.SymbolCode() == ';' ? 2 : 1;
        }
        switch (automaton.Step(input)) {
            case 1:
                operands.push(current);
                break;
            case 2: {
                if (operands.size() < 3) {
                    throw std::runtime_error("В ПОЛИЗ не хватает операндов");
                }
                // Правый операнд попал в стек последним и снимается первым.
                const auto right = TakeValue(operands, variables);
                const auto left = TakeValue(operands, variables);
                operands.push(Lexema::Number(Calculate(current.SymbolCode(), left, right)));
                break;
            }
            case 3:
                if (position + 1 != poliz.size() || operands.size() != 2) {
                    throw std::runtime_error("В конце ПОЛИЗ должен остаться один результат");
                }
                return static_cast<std::int32_t>(TakeValue(operands, variables));
        }
    }
    throw std::runtime_error("В ПОЛИЗ отсутствует ';'");
}
