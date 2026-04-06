#pragma once
#include <string>

// needed file handling for a mini project
std::string readFile(const std::string& path);
bool writeFile(const std::string& path, const std::string& content);
int countLines(const std::string& path);
bool searchInFile(const std::string& path, const std::string& keyword);
bool copyFile(const std::string& src, const std::string& dest);
