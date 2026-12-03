#include "executor.hpp"
#include "parser.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <unistd.h>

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

CommandLine commandLine(const std::string& input)
{
    Parser parser;
    std::string error;
    std::optional<CommandLine> parsed = parser.parse(input, error);
    require(parsed.has_value(), "test command parses: " + input);
    return *parsed;
}

std::string temporaryPath()
{
    char path[] = "/tmp/custom-shell-test-file-XXXXXX";
    const int descriptor = mkstemp(path);
    require(descriptor >= 0, "create temporary file");
    close(descriptor);
    return path;
}

std::string readFile(const std::string& path)
{
    std::ifstream input(path.c_str());
    return std::string(std::istreambuf_iterator<char>(input),
                       std::istreambuf_iterator<char>());
}
}

int main()
{
    Executor executor;
    require(executor.execute(commandLine("/bin/true")) == 0,
            "external command executes successfully");
    require(executor.execute(commandLine("custom-shell-command-that-does-not-exist")) ==
                127,
            "invalid external command returns failure");

    const std::string output = temporaryPath();
    require(executor.execute(commandLine(std::string("/bin/echo first > ") +
                                         output)) == 0,
            "external command output redirection succeeds");
    require(readFile(output) == "first\n", "output file contains command output");

    require(executor.execute(commandLine(std::string("/bin/echo second >> ") +
                                         output)) == 0,
            "append redirection succeeds");
    require(readFile(output) == "first\nsecond\n",
            "append redirection preserves existing content");

    const std::string input = temporaryPath();
    {
        std::ofstream file(input.c_str());
        file << "input data\n";
    }
    const std::string copied = temporaryPath();
    require(executor.execute(commandLine(std::string("/bin/cat < ") + input +
                                         " > " + copied)) == 0,
            "input and output redirection succeed together");
    require(readFile(copied) == "input data\n",
            "input redirection feeds external command");

    require(std::remove(output.c_str()) == 0, "remove output test file");
    require(std::remove(input.c_str()) == 0, "remove input test file");
    require(std::remove(copied.c_str()) == 0, "remove copied test file");

    std::cout << "Execution tests passed\n";
    return EXIT_SUCCESS;
}
