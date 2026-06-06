#include "grep.hpp"
#include "color.hpp"

#include <fstream>
#include <iostream>
#include <regex>
#include <string>

std::string highlight(const std::string& line, const std::regex& pattern) {
    if (!color::enabled) return line;

    std::string result;
    result.reserve(line.size() * 2);

    auto it = std::sregex_iterator(line.cbegin(), line.cend(), pattern);
    auto end = std::sregex_iterator{};

    std::size_t last = 0;
    for (; it != end; ++it) {
        const auto& m = *it;

        result += line.substr(last, m.position() - last);
        result += color::bold_red;
        result += m.str();
        result += color::reset;

        last = m.position() + m.length();
    }
    result += line.substr(last);
    return result;
}

void search_stream(std::istream& in,
                    const std::string& source,
                    const std::regex& pattern,
                    const Config& config,
                    bool print_filename) {
    std::string line;
    int line_num = 0;
    int match_count = 0;

    while (std::getline(in, line)) {
        ++line_num;

        const bool matched = std::regex_search(line, pattern);
        const bool show = config.invert_match ? !matched : matched;
        if (!show) continue;

        ++match_count;

        if (config.list_files) {
            std::cout << color::paint(color::magenta, source) << '\n';
            return;
        }

        if (config.count_only) continue;

        if (print_filename)
            std::cout << color::paint(color::magenta, source) << color::paint(color::cyan, ":");

        if (config.print_line_numbers)
            std::cout << color::paint(color::green, std::to_string(line_num)) << color::paint(color::cyan, ":");

        std::cout << (matched ? highlight(line, pattern) : line) << '\n';
    }

    if (config.count_only) {
        if (print_filename)
            std::cout << color::paint(color::magenta, source) << color::paint(color::cyan, ":");
        std::cout << match_count << '\n';
    }
}

void search_file(const std::filesystem::path& path,
                 const std::regex& pattern,
                 const Config& config,
                 bool print_filename) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "grep-clone: " << path << ": cannot open file\n";
        return;
    }
    search_stream(file, path.string(), pattern, config, print_filename);
}

void search_stdin(const std::regex& pattern, const Config& config) {
    search_stream(std::cin, "(standard input)", pattern, config, false);
}
