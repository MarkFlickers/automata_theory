#include "Variables.hpp"

#include <stdexcept>

Lexema Variables::Intern(const std::string& name) {
    if (const auto found = indices_.find(name); found != indices_.end()) {
        return Lexema::Identifier(found->second);
    }

    if (byIndex_.size() > Lexema::MaxIdentifier) {
        throw std::runtime_error("Слишком много идентификаторов");
    }
    const auto index = static_cast<std::uint32_t>(byIndex_.size());
    // Номер в map совпадает с индексом записи в массиве.
    byIndex_.push_back({name, std::nullopt});
    try {
        indices_.emplace(name, index);
    } catch (...) {
        byIndex_.pop_back();
        throw;
    }
    return Lexema::Identifier(index);
}

const std::string& Variables::Name(Lexema identifier) const {
    return byIndex_.at(identifier.IdentifierIndex()).name;
}

std::int32_t Variables::Value(Lexema identifier) const {
    const auto& variable = byIndex_.at(identifier.IdentifierIndex());
    if (!variable.value) {
        throw std::runtime_error("Переменной «" + variable.name + "» ещё не присвоено значение");
    }
    return *variable.value;
}

void Variables::Assign(Lexema identifier, std::int32_t value) {
    byIndex_.at(identifier.IdentifierIndex()).value = value;
}
