#include "args.hpp"

#include <iostream>

void print_usage(const char* prog) {
    std::cerr <<
        "Usage: " << prog << " [options] pattern [file...]\n"
        "\n"
        "options:\n"
        "  -i, --ignore-case          Case-insensitive matching\n"
        "  -v, --invert-match         Print non-matching lines\n"
        "  -n, --line-number          Prefix each line with its number\n"
        "  -w, --word-regexp          Match whole words only\n"
        "  -r, --recursive            Recursively search directories\n"
        "  -c, --count                Print match count per file\n"
        "  -l, --files-with-matches   Print only filenames with matches\n"
        "      --no-color             Disable ANSI color output\n"
        "  -h, --help                 Show this help\n";
}

bool apply_flag(char flag, Config& config) {
    switch (flag) {
        case 'i':
            config.ignore_case = true;
            return true;
        case 'v':
            config.invert_match = true;
            return true;
        case 'n':
            config.print_line_numbers = true;
            return true;
        case 'w':
            config.word_match = true;
            return true;
        case 'r':
            config.recursive = true;
            return true;
        case 'c':
            config.count_only = true;
            return true;
        case 'l':
            config.list_files = true;
            return true;
        default:
            return false;
    }
}

std::optional<Config> parse_args(int argc, char* argv[]) {
    Config config;
    bool pattern_set = false;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            print_usage(argv[0]);
            return std::nullopt;
        }
        
        // parse long flags
        if (arg == "--no-color") { config.no_color = true; continue; }
        if (arg == "--ignore-case") { config.ignore_case = true; continue; }
        if (arg == "--invert-match") { config.invert_match = true; continue; }
        if (arg == "--line-number") { config.print_line_numbers = true; continue; }
        if (arg == "--word-regexp") { config.word_match = true; continue; }
        if (arg == "--recursive") { config.recursive = true; continue; }
        if (arg == "--count") { config.count_only = true; continue; }
        if (arg == "--files-with-matches") { config.list_files = true; continue; }

        // parse short flags
        if (arg.size() >= 2 && arg[0] == '-' && arg[1] != '-') {
            bool all_known = true;
            for (std::size_t k = 1; k < arg.size(); ++k) {
                if (!apply_flag(arg[k], config)) {
                    all_known = false;
                    break;
                }
            }
            if (all_known) continue;

            std::cerr << "grep-clone: unknown option: " << arg << '\n';
            return std::nullopt;
        }

        if (!pattern_set) {
            config.pattern = arg;
            pattern_set = true;
        } else {
            config.targets.push_back(arg);
        }
    }

    if (!pattern_set) {
        print_usage(argv[0]);
        return std::nullopt;
    }

    return config;
}
