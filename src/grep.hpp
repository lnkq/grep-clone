#pragma once

#include "config.hpp"

#include <filesystem>
#include <regex>

void search_file(const std::filesystem::path& path,
                 const std::regex& pattern,
                 const Config& config,
                 bool print_filename);

void search_stdin(const std::regex& pattern, const Config& config);
