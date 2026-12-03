#ifndef CUSTOM_SHELL_EXECUTOR_HPP
#define CUSTOM_SHELL_EXECUTOR_HPP

#include "parser.hpp"

class Executor
{
public:
    int execute(const CommandLine& commandLine) const;
};

#endif
