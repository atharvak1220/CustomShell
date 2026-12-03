#ifndef CUSTOM_SHELL_BUILTINS_HPP
#define CUSTOM_SHELL_BUILTINS_HPP

#include "parser.hpp"

enum class BuiltinResult
{
    NotHandled,
    Handled,
    Exit
};

class Builtins
{
public:
    BuiltinResult execute(const Command& command) const;
};

#endif
