#include "search.hpp"

#include <algorithm>

std::vector<std::size_t> sequential_search(const std::string &text, const std::string &pattern) {
    std::vector<std::size_t> result;
    if (pattern.empty()) {
        return result;
    }

    auto current = text.cbegin();
    while (current != text.cend()) {
        const auto match = std::search(current, text.cend(), pattern.cbegin(), pattern.cend());
        if (match == text.cend()) {
            break;
        }
        result.push_back(static_cast<std::size_t>(match - text.cbegin()));
        current = match + 1;
    }
    return result;
}
