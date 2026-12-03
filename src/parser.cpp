#include "parser.hpp"

#include "utils.hpp"

#include <cctype>

namespace
{
bool isOperator(char character)
{
    return character == '<' || character == '>' ||
           character == '|' || character == '&';
}

void skipWhitespace(const std::string& input, std::string::size_type& position)
{
    while (position < input.size() &&
           std::isspace(static_cast<unsigned char>(input[position])))
    {
        ++position;
    }
}

std::string readWord(const std::string& input,
                     std::string::size_type& position)
{
    const std::string::size_type start = position;
    while (position < input.size() &&
           !std::isspace(static_cast<unsigned char>(input[position])) &&
           !isOperator(input[position]))
    {
        ++position;
    }
    return input.substr(start, position - start);
}
}

std::optional<CommandLine> Parser::parse(const std::string& input,
                                         std::string& error) const
{
    error.clear();

    Command command;
    std::string::size_type position = 0;
    while (position < input.size())
    {
        skipWhitespace(input, position);
        if (position == input.size())
        {
            break;
        }

        const char current = input[position];
        if (current == '|' || current == '&')
        {
            error = "Pipes and background execution are not supported yet";
            return std::nullopt;
        }

        if (current == '<' || current == '>')
        {
            ++position;
            bool append = false;
            if (current == '>' && position < input.size() &&
                input[position] == '>')
            {
                append = true;
                ++position;
            }

            skipWhitespace(input, position);
            if (position == input.size() || isOperator(input[position]))
            {
                error = "Missing file name for redirection";
                return std::nullopt;
            }

            const std::string file = readWord(input, position);
            if (current == '<')
            {
                if (!command.inputFile.empty())
                {
                    error = "Input redirection specified more than once";
                    return std::nullopt;
                }
                command.inputFile = file;
            }
            else
            {
                if (!command.outputFile.empty())
                {
                    error = "Output redirection specified more than once";
                    return std::nullopt;
                }
                command.outputFile = file;
                command.append = append;
            }
            continue;
        }

        const std::string word = readWord(input, position);
        if (word.empty())
        {
            error = "Unexpected character in command";
            return std::nullopt;
        }

        if (command.program.empty())
        {
            command.program = word;
        }
        else
        {
            command.arguments.push_back(word);
        }
    }

    if (command.program.empty())
    {
        if (utils::trim(input).empty())
        {
            return std::nullopt;
        }
        error = "Redirection requires a command";
        return std::nullopt;
    }

    CommandLine commandLine;
    commandLine.pipeline.push_back(command);
    return commandLine;
}
