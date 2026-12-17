#pragma once

#include <cstddef>
#include <string>
#include <vector>

// Возвращает байтовые индексы с нуля. Пустая подстрока даёт пустой результат.
// При thread_count == 0 число потоков выбирается автоматически.
std::vector<std::size_t> parallel_search_text(
    const std::string &text,
    const std::string &needle,
    std::size_t thread_count = 0);
