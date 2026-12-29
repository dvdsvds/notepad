#pragma once

#include <string>
#include <vector>

std::vector<std::string> recentFiles();
void pushRecent(const std::string& path);
void clearRecent();