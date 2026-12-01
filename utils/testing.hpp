#include <filesystem>
#include <string>

inline std::string testInputPath(const char* sourceFile)
{
    std::filesystem::path source(sourceFile);
    std::filesystem::path candidate =
        source.parent_path() / "input.txt";

    if (!std::filesystem::exists(candidate))
        candidate = std::filesystem::path("input.txt");

    return candidate.string();
}
