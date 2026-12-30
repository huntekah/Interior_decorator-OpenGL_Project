#pragma once

#include <string>

namespace PathUtils {

std::string normalizePath(const std::string& raw);
std::string resolveCaseInsensitive(const std::string& rawPath);
std::string findProjectRoot();
std::string resolveResourcePath(const std::string& raw, const std::string& subDir = "");

} // namespace PathUtils
