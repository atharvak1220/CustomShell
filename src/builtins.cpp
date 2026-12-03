#include "builtins.hpp"

#include <cstdlib>
#include <iostream>
#include <unistd.h>

extern char** environ;

BuiltinResult Builtins::execute(const Command& command) const
{
    if (command.program == "pwd")
    {
        char cwd[4096];
        if (getcwd(cwd, sizeof(cwd)) == nullptr)
        {
            perror("getcwd");
        }
        else
        {
            std::cout << cwd << '\n';
        }
        return BuiltinResult::Handled;
    }

    if (command.program == "exit")
    {
        return BuiltinResult::Exit;
    }

    if (command.program == "env")
    {
        for (char** entry = environ; *entry != nullptr; ++entry)
        {
            std::cout << *entry << '\n';
        }
        return BuiltinResult::Handled;
    }

    if (command.program == "cd")
    {
        if (command.arguments.size() != 1)
        {
            std::cerr << "Usage: cd <directory>\n";
        }
        else if (chdir(command.arguments.front().c_str()) != 0)
        {
            perror("cd");
        }
        return BuiltinResult::Handled;
    }

    if (command.program == "export")
    {
        if (command.arguments.size() != 1)
        {
            std::cerr << "Usage: export <variable>=<value>\n";
            return BuiltinResult::Handled;
        }

        const std::string& assignment = command.arguments.front();
        const std::string::size_type separator = assignment.find('=');
        if (separator == std::string::npos || separator == 0)
        {
            std::cerr << "Usage: export <variable>=<value>\n";
            return BuiltinResult::Handled;
        }

        const std::string key = assignment.substr(0, separator);
        const std::string value = assignment.substr(separator + 1);
        if (setenv(key.c_str(), value.c_str(), 1) != 0)
        {
            perror("export");
        }
        return BuiltinResult::Handled;
    }

    return BuiltinResult::NotHandled;
}
