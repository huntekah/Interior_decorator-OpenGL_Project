#include "PathUtils.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

namespace {

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

bool matchCaseInsensitive(const fs::path& dir, const std::string& target, fs::path& outMatch) {
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) {
        return false;
    }

    // Exact match first
    fs::path exact = dir / target;
    if (fs::exists(exact, ec)) {
        outMatch = exact;
        return true;
    }

    const std::string lowerTarget = toLower(target);
    const bool hasExtension = target.find('.') != std::string::npos;

    for (const auto& entry : fs::directory_iterator(dir, ec)) {
        const std::string name = entry.path().filename().string();
        if (toLower(name) == lowerTarget) {
            outMatch = entry.path();
            return true;
        }
        // Fallback for MTL texture entries missing an extension (e.g. "kitchen_wood_DH")
        if (!hasExtension && toLower(entry.path().stem().string()) == lowerTarget) {
            outMatch = entry.path();
            return true;
        }
    }
    return false;
}

} // namespace

namespace PathUtils {

std::string normalizePath(const std::string& raw) {
    std::string out;
    out.reserve(raw.size());
    bool prevSlash = false;
    for (char c : raw) {
        if (c == '\\' || c == '/') {
            if (!prevSlash) {
                out.push_back('/');
                prevSlash = true;
            }
        } else {
            out.push_back(c);
            prevSlash = false;
        }
    }
    return out;
}

std::string resolveCaseInsensitive(const std::string& rawPath) {
    const std::string normalized = normalizePath(rawPath);
    fs::path input(normalized);
    std::error_code ec;
    if (fs::exists(input, ec)) {
        return input.string();
    }

    fs::path current;
    bool first = true;
    for (const auto& part : input) {
        const std::string s = part.string();
        if (s.empty() || s == ".") {
            if (first) {
                current = ".";
                first = false;
            }
            continue;
        }
        if (first && (part.is_absolute() || s == "/" || s.find(':') != std::string::npos)) {
            current = part;
            first = false;
            continue;
        }
        if (first) {
            current = ".";
            first = false;
        }
        if (s == "..") {
            current /= part;
            continue;
        }

        fs::path matched;
        if (matchCaseInsensitive(current, s, matched)) {
            current = matched;
        } else {
            return normalized;
        }
    }

    if (!current.empty() && fs::exists(current, ec)) {
        return current.string();
    }
    return normalized;
}

std::string findProjectRoot() {
    std::error_code ec;
    if (fs::is_directory("assets", ec) && fs::is_directory("shaders", ec)) {
        return ".";
    }
    if (fs::is_directory("../assets", ec) && fs::is_directory("../shaders", ec)) {
        return "..";
    }
#ifdef PROJECT_ROOT_DIR
    fs::path configured(PROJECT_ROOT_DIR);
    if (fs::is_directory(configured / "assets", ec)) {
        return configured.string();
    }
#endif
    return ".";
}

std::string resolveResourcePath(const std::string& raw, const std::string& subDir) {
    const std::string normalized = normalizePath(raw);
    const fs::path root(findProjectRoot());
    std::error_code ec;

    std::vector<fs::path> candidates;
    candidates.emplace_back(normalized);
    if (!subDir.empty()) {
        candidates.push_back(root / subDir / normalized);
        // Also try basename inside subDir (handles legacy embedded shader paths)
        fs::path filename = fs::path(normalized).filename();
        if (!filename.empty() && filename != normalized) {
            candidates.push_back(root / subDir / filename);
        }
    }
    candidates.push_back(root / normalized);
    candidates.push_back(root / "assets" / normalized);
    candidates.push_back(root / "shaders" / normalized);
    candidates.push_back(root / "assets" / "scenes" / normalized);

    for (const auto& candidate : candidates) {
        std::string resolved = resolveCaseInsensitive(candidate.string());
        if (fs::exists(resolved, ec)) {
            return resolved;
        }
    }
    return normalized;
}

} // namespace PathUtils
