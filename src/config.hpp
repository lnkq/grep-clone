#pragma once

#include <string>
#include <vector>

struct Config {
    std::string pattern;
    std::vector<std::string> targets;

    bool ignore_case = false;
    bool invert_match = false;
    bool print_line_numbers = false;
    bool word_match = false;
    bool recursive = false;
    bool count_only = false;
    bool list_files = false;
    bool no_color = false;
};
