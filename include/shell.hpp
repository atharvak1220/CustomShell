#ifndef CUSTOM_SHELL_SHELL_HPP
#define CUSTOM_SHELL_SHELL_HPP

#include "builtins.hpp"
#include "executor.hpp"
#include "parser.hpp"

class Shell
{
public:
    int run();

private:
    void displayPrompt() const;

    Parser parser_;
    Builtins builtins_;
    Executor executor_;
};

#endif
