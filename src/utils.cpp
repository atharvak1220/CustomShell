#include "utils.hpp"

#include <cctype>

namespace utils
{
std::string trim(const std::string& value)
{
    std::string::size_type first = 0;
    while (first < value.size() &&
           std::isspace(static_cast<unsigned char>(value[first])))
    {
        ++first;
    }

    std::string::size_type last = value.size();
    while (last > first &&
           std::isspace(static_cast<unsigned char>(value[last - 1])))
    {
        --last;
    }

    return value.substr(first, last - first);
}

std::vector<std::string> splitWhitespace(const std::string& value)
{
    std::vector<std::string> words;
    std::string::size_type position = 0;

    while (position < value.size())
    {
        while (position < value.size() &&
               std::isspace(static_cast<unsigned char>(value[position])))
        {
            ++position;
        }

        const std::string::size_type start = position;
        while (position < value.size() &&
               !std::isspace(static_cast<unsigned char>(value[position])))
        {
            ++position;
        }

        if (start != position)
        {
            words.push_back(value.substr(start, position - start));
        }
    }

    return words;
}
}
