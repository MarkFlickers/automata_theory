#pragma once

#include "Table.hpp"

class Automaton {
public:
    void Reset(const Table& transitions, const Table& outputs);

    // Возвращает номер действия y. Ноль означает, что переход не определён.
    int Step(int input);

private:
    const Table* transitions_ = nullptr;
    const Table* outputs_ = nullptr;
    int state_ = 0;
};
