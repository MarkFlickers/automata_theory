#pragma once

#include <cstdint>

class Lexema {
public:
    enum class Type : std::uint32_t { Number = 0, Identifier = 1, Symbol = 2 };

    static constexpr std::int32_t MinNumber = -(1 << 29);
    static constexpr std::int32_t MaxNumber = (1 << 29) - 1;
    static constexpr std::uint32_t MaxIdentifier = (1u << 30) - 1;

    static Lexema Number(std::int64_t value);
    static Lexema Identifier(std::uint32_t index);
    static Lexema Symbol(char symbol);

    Type GetType() const;
    std::int32_t NumberValue() const;
    std::uint32_t IdentifierIndex() const;
    char SymbolCode() const;

private:
    Lexema(Type type, std::uint32_t payload);

    // Биты 31 и 30 задают тип. Остальные биты хранят данные.
    std::uint32_t word_;
};

static_assert(sizeof(Lexema) == sizeof(std::uint32_t));
