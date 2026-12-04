#pragma once

#include "Lexema.hpp"

#include <map>
#include <optional>
#include <string>
#include <vector>

class Variables {
public:
    Lexema Intern(const std::string& name);
    const std::string& Name(Lexema identifier) const;
    std::int32_t Value(Lexema identifier) const;
    void Assign(Lexema identifier, std::int32_t value);

private:
    struct Variable {
        std::string name;
        std::optional<std::int32_t> value;
    };

    std::map<std::string, std::uint32_t> indices_;
    std::vector<Variable> byIndex_;
};
