#include "executor.hpp"

#include "redirection.hpp"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

int Executor::execute(const CommandLine& commandLine) const
{
    if (commandLine.background || commandLine.pipeline.size() != 1)
    {
        std::fprintf(stderr,
                     "Pipelines and background execution are not supported yet\n");
        return 2;
    }

    const Command& command = commandLine.pipeline.front();
    std::vector<std::string> argumentStorage;
    argumentStorage.reserve(command.arguments.size() + 1);
    argumentStorage.push_back(command.program);
    for (const std::string& argument : command.arguments)
    {
        argumentStorage.push_back(argument);
    }

    std::vector<char*> arguments;
    arguments.reserve(argumentStorage.size() + 1);
    for (std::string& argument : argumentStorage)
    {
        arguments.push_back(argument.data());
    }
    arguments.push_back(nullptr);

    const pid_t child = fork();
    if (child < 0)
    {
        perror("fork");
        return 1;
    }

    if (child == 0)
    {
        const Redirection redirection;
        if (!redirection.apply(command))
        {
            _exit(EXIT_FAILURE);
        }

        execvp(arguments.front(), arguments.data());
        perror(command.program.c_str());
        _exit(127);
    }

    int status = 0;
    while (waitpid(child, &status, 0) < 0)
    {
        if (errno != EINTR)
        {
            perror("waitpid");
            return 1;
        }
    }

    if (WIFEXITED(status))
    {
        return WEXITSTATUS(status);
    }
    if (WIFSIGNALED(status))
    {
        return 128 + WTERMSIG(status);
    }
    return 1;
}
