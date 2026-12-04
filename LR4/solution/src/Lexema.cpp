#include "Lexema.hpp"

#include <stdexcept>

namespace {

constexpr std::uint32_t kPayloadMask = (1u << 30) - 1;
constexpr std::uint32_t kSignBit = 1u << 29;

}

Lexema::Lexema(Type type, std::uint32_t payload)
    : word_((static_cast<std::uint32_t>(type) << 30) | payload) {}

Lexema Lexema::Number(std::int64_t value) {
    if (value < MinNumber || value > MaxNumber) {
        throw std::runtime_error("Число выходит за диапазон знаковой 30-битной лексемы");
    }
    return Lexema(Type::Number, static_cast<std::uint32_t>(value) & kPayloadMask);
}

Lexema Lexema::Identifier(std::uint32_t index) {
    if (index > MaxIdentifier) {
        throw std::runtime_error("Слишком много идентификаторов");
    }
    return Lexema(Type::Identifier, index);
}

Lexema Lexema::Symbol(char symbol) {
    return Lexema(Type::Symbol, static_cast<unsigned char>(symbol));
}

Lexema::Type Lexema::GetType() const {
    return static_cast<Type>(word_ >> 30);
}

std::int32_t Lexema::NumberValue() const {
    const std::uint32_t payload = word_ & kPayloadMask;
    // У отрицательного числа бит 29 установлен. Вычитаем 2^30, чтобы вернуть знак.
    if ((payload & kSignBit) != 0) {
        return static_cast<std::int32_t>(payload) - (1 << 30);
    }
    return static_cast<std::int32_t>(payload);
}

std::uint32_t Lexema::IdentifierIndex() const {
    return word_ & kPayloadMask;
}

char Lexema::SymbolCode() const {
    return static_cast<char>(word_ & 0xff);
}
