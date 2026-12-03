#include "parser.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace
{
void require(bool condition, const std::string& message)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}
}

int main()
{
    Parser parser;
    std::string error;

    std::optional<CommandLine> parsed = parser.parse("ls", error);
    require(parsed.has_value(), "simple command parses");
    require(parsed->pipeline.front().program == "ls", "program is retained");

    parsed = parser.parse("grep word file.txt", error);
    require(parsed.has_value(), "command with arguments parses");
    require(parsed->pipeline.front().arguments.size() == 2,
            "arguments are separated from program");

    parsed = parser.parse("cat < input.txt", error);
    require(parsed.has_value(), "input redirection parses");
    require(parsed->pipeline.front().inputFile == "input.txt",
            "input filename is retained");

    parsed = parser.parse("ls>output.txt", error);
    require(parsed.has_value(), "adjacent output redirection parses");
    require(parsed->pipeline.front().outputFile == "output.txt",
            "output filename is retained");
    require(!parsed->pipeline.front().append, "single > truncates");

    parsed = parser.parse("echo hello >> output.txt", error);
    require(parsed.has_value(), "append redirection parses");
    require(parsed->pipeline.front().append, "append mode is retained");

    parsed = parser.parse("cat <", error);
    require(!parsed.has_value() && !error.empty(),
            "missing redirection target is rejected");

    parsed = parser.parse("> output.txt", error);
    require(!parsed.has_value(), "redirection without a command is rejected");

    parsed = parser.parse("ls | grep txt", error);
    require(!parsed.has_value(), "unsupported pipe reports an error");

    parsed = parser.parse("ls &", error);
    require(!parsed.has_value(), "unsupported background syntax reports error");

    std::cout << "Parser tests passed\n";
    return EXIT_SUCCESS;
}
