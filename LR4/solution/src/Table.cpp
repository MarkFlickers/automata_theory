#include "Table.hpp"

#include <stdexcept>
#include <utility>

Table::Table(std::vector<Row> rows)
    : rows_(std::move(rows)) {
    if (rows_.empty() || rows_.front().empty()) {
        throw std::invalid_argument("Таблица автомата пуста");
    }

    for (const Row& row : rows_) {
        if (row.size() != rows_.front().size()) {
            throw std::invalid_argument("Строки таблицы автомата разной длины");
        }
    }
}

int Table::Value(int input, int state) const {
    return rows_.at(input).at(state);
}

int Table::InputCount() const {
    return static_cast<int>(rows_.size());
}

int Table::StateCount() const {
    return static_cast<int>(rows_.front().size());
}
