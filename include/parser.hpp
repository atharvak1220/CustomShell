#ifndef CUSTOM_SHELL_PARSER_HPP
#define CUSTOM_SHELL_PARSER_HPP

#include <optional>
#include <string>
#include <vector>

struct Command
{
    std::string program;
    std::vector<std::string> arguments;
    std::string inputFile;
    std::string outputFile;
    bool append = false;
};

struct CommandLine
{
    std::vector<Command> pipeline;
    bool background = false;
};

class Parser
{
public:
    std::optional<CommandLine> parse(const std::string& input,
                                     std::string& error) const;
};

#endif
