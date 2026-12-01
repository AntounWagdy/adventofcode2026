#pragma once

#include <string>

namespace utils
{
inline std::string trimRight(std::string value,
                             const std::string& whitespace = " \t\r\n")
{
    size_t end = value.find_last_not_of(whitespace);
    if (end == std::string::npos)
        return "";
    value.erase(end + 1);
    return value;
}

inline std::string trim(const std::string& value,
                        const std::string& whitespace = " \t\r\n")
{
    size_t begin = value.find_first_not_of(whitespace);
    if (begin == std::string::npos)
        return "";
    size_t end = value.find_last_not_of(whitespace);
    return value.substr(begin, end - begin + 1);
}
}
