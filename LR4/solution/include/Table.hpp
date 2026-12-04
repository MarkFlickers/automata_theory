#pragma once

#include <vector>

// Строка задаёт вход, столбец задаёт текущее состояние. Индексы идут с нуля.
class Table {
public:
    using Row = std::vector<int>;

    explicit Table(std::vector<Row> rows);

    int Value(int input, int state) const;
    int InputCount() const;
    int StateCount() const;

private:
    std::vector<Row> rows_;
};
