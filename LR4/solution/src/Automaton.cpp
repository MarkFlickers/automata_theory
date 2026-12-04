#include "Automaton.hpp"

#include <stdexcept>

void Automaton::Reset(const Table& transitions, const Table& outputs) {
    if (transitions.InputCount() != outputs.InputCount() ||
        transitions.StateCount() != outputs.StateCount()) {
        throw std::invalid_argument("Размеры таблиц переходов и выходов не совпадают");
    }
    transitions_ = &transitions;
    outputs_ = &outputs;
    state_ = 0;
}

int Automaton::Step(int input) {
    if (transitions_ == nullptr) {
        throw std::logic_error("Таблицы автомата не заданы");
    }

    const int nextState = transitions_->Value(input, state_);
    if (nextState < 0) {
        return 0;
    }

    // Выход автомата Мили зависит от входа и состояния до перехода.
    const int action = outputs_->Value(input, state_);
    state_ = nextState;
    return action;
}
