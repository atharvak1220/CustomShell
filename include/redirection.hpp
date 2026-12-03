#ifndef CUSTOM_SHELL_REDIRECTION_HPP
#define CUSTOM_SHELL_REDIRECTION_HPP

#include "parser.hpp"

class Redirection
{
public:
    bool apply(const Command& command) const;
};

#endif
