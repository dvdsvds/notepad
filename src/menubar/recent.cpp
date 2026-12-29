#include "recent.hpp"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>

static std::filesystem::path recentPath() {
    const char* appdata = std::getenv("APPDATA");
    return std::filesystem::path(appdata ? appdata : ".") / "cxnotepad" / "recent.txt";
}

static void saveRecent(const std::vector<std::string>& files) {
    std::filesystem::path path = recentPath();
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path);
    for (const std::string& file : files) out << file << '\n';
}

std::vector<std::string> recentFiles() {
    std::vector<std::string> files;
    std::ifstream in(recentPath());
    for (std::string line; std::getline(in, line);)
        if (!line.empty()) files.push_back(line);
    return files;
}

void pushRecent(const std::string& path) {
    std::vector<std::string> files = recentFiles();
    files.erase(std::remove(files.begin(), files.end(), path), files.end());
    files.insert(files.begin(), path);
    if (files.size() > 10) files.resize(10);
    saveRecent(files);
}

void clearRecent() { saveRecent({}); }