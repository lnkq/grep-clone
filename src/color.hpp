#pragma once

#include <string>

namespace color {

inline bool enabled = true;

inline const char* reset = "\033[0m";
inline const char* bold_red = "\033[1;31m";
inline const char* magenta = "\033[35m";
inline const char* green = "\033[32m";
inline const char* cyan = "\033[36m";

inline std::string paint(const char* code, const std::string& s) {
    if (!enabled) return s;
    return std::string(code) + s + reset;
}

} // namespace color
