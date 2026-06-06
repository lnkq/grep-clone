#pragma once

#include "config.hpp"
#include <optional>

std::optional<Config> parse_args(int argc, char* argv[]);
