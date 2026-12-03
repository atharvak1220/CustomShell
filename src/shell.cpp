#include "shell.hpp"

#include <iostream>
#include <unistd.h>

void Shell::displayPrompt() const
{
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) == nullptr)
    {
        perror("getcwd");
        std::cout << "?";
    }
    else
    {
        std::cout << cwd;
    }
    std::cout << "$ " << std::flush;
}

int Shell::run()
{
    while (true)
    {
        displayPrompt();

        std::string input;
        if (!std::getline(std::cin, input))
        {
            break;
        }

        std::string error;
        const std::optional<CommandLine> parsed = parser_.parse(input, error);
        if (!parsed)
        {
            if (!error.empty())
            {
                std::cerr << error << '\n';
            }
            continue;
        }

        if (parsed->pipeline.size() == 1)
        {
            const BuiltinResult result =
                builtins_.execute(parsed->pipeline.front());
            if (result == BuiltinResult::Exit)
            {
                break;
            }
            if (result == BuiltinResult::Handled)
            {
                continue;
            }
        }

        executor_.execute(*parsed);
    }

    return 0;
}
