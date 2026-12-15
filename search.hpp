#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "parallel_search.h"

std::vector<std::size_t> sequential_search(
    const std::vector<std::string> &data,
    const std::string &pattern);