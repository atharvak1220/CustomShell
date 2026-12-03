#include "builtins.hpp"
#include "parser.hpp"

#include <cstdlib>
#include <iostream>
#include <sstream>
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

Command command(const std::string& input)
{
    Parser parser;
    std::string error;
    const std::optional<CommandLine> parsed = parser.parse(input, error);
    require(parsed.has_value(), "test command parses: " + input);
    return parsed->pipeline.front();
}
}

int main()
{
    Builtins builtins;
    char originalDirectory[4096];
    require(getcwd(originalDirectory, sizeof(originalDirectory)) != nullptr,
            "capture original working directory");

    std::ostringstream output;
    std::streambuf* oldOutput = std::cout.rdbuf(output.rdbuf());
    require(builtins.execute(command("pwd")) == BuiltinResult::Handled,
            "pwd is handled");
    std::cout.rdbuf(oldOutput);
    require(output.str().find(originalDirectory) != std::string::npos,
            "pwd prints current working directory");

    char directory[] = "/tmp/custom-shell-test-XXXXXX";
    require(mkdtemp(directory) != nullptr, "create temporary directory");
    require(builtins.execute(command(std::string("cd ") + directory)) ==
                BuiltinResult::Handled,
            "cd is handled");
    char changedDirectory[4096];
    require(getcwd(changedDirectory, sizeof(changedDirectory)) != nullptr &&
                std::string(changedDirectory) == directory,
            "cd changes working directory");
    require(chdir(originalDirectory) == 0, "restore working directory");
    require(rmdir(directory) == 0, "remove temporary directory");

    require(builtins.execute(command("export CUSTOM_SHELL_TEST=value")) ==
                BuiltinResult::Handled,
            "export is handled");
    const char* value = std::getenv("CUSTOM_SHELL_TEST");
    require(value != nullptr && std::string(value) == "value",
            "export updates environment");

    std::ostringstream errors;
    std::streambuf* oldError = std::cerr.rdbuf(errors.rdbuf());
    require(builtins.execute(command("export INVALID_EXPORT")) ==
                BuiltinResult::Handled,
            "invalid export is handled");
    std::cerr.rdbuf(oldError);
    require(errors.str().find("Usage: export") != std::string::npos,
            "invalid export reports usage to stderr");

    output.str("");
    oldOutput = std::cout.rdbuf(output.rdbuf());
    require(builtins.execute(command("env")) == BuiltinResult::Handled,
            "env is handled");
    std::cout.rdbuf(oldOutput);
    require(output.str().find("CUSTOM_SHELL_TEST=value") != std::string::npos,
            "env includes exported variable");

    require(builtins.execute(command("exit")) == BuiltinResult::Exit,
            "exit requests shell termination");
    require(builtins.execute(command("not-a-builtin")) ==
                BuiltinResult::NotHandled,
            "unknown command is left for executor");

    std::cout << "Builtin tests passed\n";
    return EXIT_SUCCESS;
}
