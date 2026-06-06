#include "args.hpp"
#include "color.hpp"
#include "grep.hpp"

#include <filesystem>
#include <iostream>
#include <regex>
#include <vector>

namespace fs = std::filesystem;

static void collect_files(const fs::path& root, std::vector<fs::path>& out) {
    std::error_code ec;

    if (fs::is_regular_file(root, ec)) {
        out.push_back(root);
        return;
    }

    for (const auto& entry : fs::recursive_directory_iterator(root, ec)) {
        if (entry.is_regular_file())
            out.push_back(entry.path());
    }
}

int main(int argc, char* argv[]) {
    auto maybe_config = parse_args(argc, argv);
    if (!maybe_config) return 2;
    const Config& config = *maybe_config;

    color::enabled = !config.no_color;

    std::regex pattern;
    try {
        auto flags = std::regex::ECMAScript | std::regex::optimize;
        if (config.ignore_case) flags |= std::regex::icase;

        const std::string pat = config.word_match
            ? ("\\b(?:" + config.pattern + ")\\b")
            : config.pattern;

        pattern = std::regex(pat, flags);
    } catch (const std::regex_error& e) {
        std::cerr << "grep-clone: invalid pattern: " << e.what() << '\n';
        return 2;
    }

    if (config.targets.empty()) {
        search_stdin(pattern, config);
        return 0;
    }

    std::vector<fs::path> files;

    for (const auto& target : config.targets) {
        const fs::path p(target);

        if (!fs::exists(p)) {
            std::cerr << "grep-clone: " << target << ": no such file or directory\n";
            continue;
        }

        if (fs::is_directory(p)) {
            if (!config.recursive) {
                std::cerr << "grep-clone: " << target
                          << ": is a directory\n";
                continue;
            }
            collect_files(p, files);
        } else {
            files.push_back(p);
        }
    }

    const bool print_filename = files.size() > 1;

    for (const auto& f : files)
        search_file(f, pattern, config, print_filename);

    return 0;
}
