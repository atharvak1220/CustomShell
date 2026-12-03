#ifndef CUSTOM_SHELL_UTILS_HPP
#define CUSTOM_SHELL_UTILS_HPP

#include <string>
#include <vector>

namespace utils
{
std::string trim(const std::string& value);
std::vector<std::string> splitWhitespace(const std::string& value);
}

#endif
