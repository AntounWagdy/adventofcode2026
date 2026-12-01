#pragma once

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace utils
{
inline std::string inputPath(int argc, char** argv,
                             const std::string& defaultPath = "input.txt")
{
    return argc > 1 ? argv[1] : defaultPath;
}

inline std::ifstream openInput(const std::string& path)
{
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("Cannot open " + path);
    return in;
}

inline std::vector<std::string> readLines(std::istream& in)
{
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line))
        lines.push_back(line);
    return lines;
}

inline std::vector<std::string> readLines(const std::string& path)
{
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("Cannot open " + path);
    return readLines(in);
}

inline std::vector<std::string> readNonEmptyLines(std::istream& in)
{
    std::vector<std::string> lines = readLines(in);
    std::vector<std::string> result;
    result.reserve(lines.size());
    for (const auto& line : lines)
        if (!line.empty())
            result.push_back(line);
    return result;
}

inline std::vector<std::string> readNonEmptyLines(const std::string& path)
{
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("Cannot open " + path);
    return readNonEmptyLines(in);
}

inline std::vector<std::string> readTokens(std::istream& in)
{
    std::vector<std::string> tokens;
    std::string token;
    while (in >> token)
        tokens.push_back(token);
    return tokens;
}

inline std::vector<std::string> readTokens(const std::string& path)
{
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("Cannot open " + path);
    return readTokens(in);
}

inline std::string readToken(const std::string& path)
{
    std::ifstream in(path);
    std::string token;
    if (!in || !(in >> token))
        throw std::runtime_error("Failed to read " + path);
    return token;
}

template <typename T>
inline std::vector<T> readNumbers(const std::string& path)
{
    std::vector<T> numbers;
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("Cannot open " + path);
    for (T value; in >> value;)
        numbers.push_back(value);
    return numbers;
}

inline std::vector<std::vector<std::string>> readSections(
    std::istream& input
)
{
    std::vector<std::vector<std::string>> sections;
    std::vector<std::string> current;
    std::string line;

    while (std::getline(input, line))
    {
        if (line.empty())
        {
            if (!current.empty())
            {
                sections.push_back(current);
                current.clear();
            }
        }
        else
        {
            current.push_back(line);
        }
    }

    if (!current.empty())
        sections.push_back(current);

    return sections;
}

inline std::vector<std::vector<std::string>> readSections(
    const std::string& path
)
{
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("Cannot open " + path);
    return readSections(in);
}
}
