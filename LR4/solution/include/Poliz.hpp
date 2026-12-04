#pragma once

#include "Automaton.hpp"
#include "Lexema.hpp"
#include "Variables.hpp"

#include <cstdint>
#include <vector>

std::vector<Lexema> BuildPoliz(const std::vector<Lexema>& infix, Automaton& automaton);
std::int32_t EvaluatePoliz(const std::vector<Lexema>& poliz, Automaton& automaton,
                           const Variables& variables);
